/* tek4105a2.c */

/*
 * This file contains part 2 of the routines to perform the desired action,
 * for a Tektronix 4105 terminal emulator, when an Escape sequence has been
 * completely decoded.
 */

/* 1986-06-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	ta_ll()			Set Dialog Area Lines
 *	ta_lm()			Set Dialog Area Writing Mode
 *	ta_lp()			Begin Panel Boundary
 *	ta_lt()			Graphic Text
 *	ta_lv()			Set Dialog Area Visibility
 *	ta_lz()			Clear Dialog Scroll
 *	ta_mb()			Set Background Indices
 *	ta_mc()			Set Graphtext Size
 *	ta_mg()			Set Graphics Area Writing Mode
 *	ta_ml()			Set Line Index
 *	ta_mm()			Set Marker Type
 *	ta_mn()			Set Character Path
 *	ta_mp()			Select Fill Pattern
 *	ta_mr()			Set Graphtext Rotation
 *	ta_mt()			Set Text Index
 *	ta_mv()			Set Line Style
 *	ta_nb()			Set Stop Bits
 *	ta_nc()			Set EOM Characters
 *	ta_nd()			Set Transmit Delay
 *	ta_ne()			Set EOF String
 *	ta_nf()			Set Flagging Mode
 *	ta_nk()			Set Break Time
 *	ta_nl()			Set Transmit Rate Limit
 *	ta_nm()			Prompt Mode
 *	ta_np()			Set Parity
 *	ta_nq()			Set Queue Size
 *	ta_nr()			Set Baud Rates
 *	ta_ns()			Set Prompt String
 *	ta_nt()			Set EOL String
 *	ta_nu()			Set Bypass Cancel Character
 *	ta_qa()			Set Copy Size
 *	ta_qd()			Select Hardcopy Interface
 *	ta_ql()			Set Dialog Hardcopy Attributes
 *	ta_ra()			Set View Attributes
 *	ta_rh()			Set Pixel Beam Position
 *	ta_rl()			Runlength Write
 *	ta_rp()			Raster Write
 *	ta_rr()			Rectangle Fill
 *	ta_rs()			Set Pixel Viewport
 *	ta_ru()			Begin Pixel Operations
 *	ta_rw()			Set Window
 *	ta_rx()			Pixel Copy
 *	ta_sx()			Set Segment Position
 *	ta_tb()			Set Background Color
 *	ta_tc()			Set GIN Cursor Color
 *	ta_td()			Set Alpha Cursor Indices
 *	ta_tf()			Set Dialog Area Color Map
 *	ta_tg()			Set Surface Color Map
 *	ta_tm()			Set Color Mode
 */

#include	"../h/terminal.h"
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#endif PICTINT
#include	<sys/termio.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	"../h/tektronix.h"
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Set Dialog Area Lines.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ll(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 2 || TK.tk_val[0] > TK.tk_darows) {
		teke112(tsp);
	}
	else {
		tekdiasz(tsp, TK.tk_dblin, TK.tk_val[0]);
	}

	return;
}	/* end of ta_ll() */

#undef TK



/*
 * Set Dialog Area Writing Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lm(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:			/* space and underscore replaces */
		TK.tk_flgs &= ~TK_DAWM;
		break;

	case 1:			/* space and underscore overstrikes */
		TK.tk_flgs |= TK_DAWM;
		break;

	default:		/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_lm() */

#undef TK



/*
 * Begin Panel Boundary.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lp(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register union	fpolydt	*fpp1;	/* pointer to panel boundary points */
	Register union	fpolydt	*fpp2;	/* pointer to panel boundary points */
	Register	int	x;	/* save of x coordinate of first point */
	Register	int	y;	/* save of y coordinate of first point */
	Register	word	stat;	/* save of terminal status flags */
	union		fpolydt	*tekapnl();
	union		fpolydt	*teknxtpnl();

	stat = TK.tk_stat;

	switch (TK.tk_val[0]) {

	case 0:			/* do not display panel boundary */
		TK.tk_stat &= ~TS_PBDSP;
		break;

	case 1:			/* display panel boundary */
		TK.tk_stat |= TS_PBDSP;
		break;

	default:		/* error */
		teke212(tsp);
		return;
	}

	if (TK.tk_stat & TS_PANEL) {

		/*
		 * A panel is already being defined. Start a new polygon, but
		 * first close the old panel.
		 */
		fpp1 = (union fpolydt *)m_find(MR_PANEL, tsp->t_wn);
		fpp2 = fpp1 + TK.tk_pend - 1;
		fpp1 += TK.tk_pbeg + 1;
		if (fpp1->fp_pnt.p_x != fpp2->fp_pnt.p_x || fpp1->fp_pnt.p_y != fpp2->fp_pnt.p_y) {

			/*
			 * We must close the old panel.
			 */
			x = fpp1->fp_pnt.p_x;
			y = fpp1->fp_pnt.p_y;
			if ((fpp2 = teknxtpnl(tsp)) != NULL) {
				fpp2->fp_pnt.p_x = x;
				fpp2->fp_pnt.p_y = y;
				if (stat & TS_PBDSP) {

					/*
					 * Always draw the lines from the
					 * smallest y coordinate to the
					 * largest, the polgon fill routines
					 * iterates the line algorithms this
					 * way.
					 */
					if (TK.tk_pxcur.p_y <= (pix_d)y) {
						tekline(tsp, TK.tk_pxcur.p_x, TK.tk_pxcur.p_y, x, y);
					}
					else {
						tekline(tsp, x, y, TK.tk_pxcur.p_x, TK.tk_pxcur.p_y);
					}
				}
			}
		}
		if ((TK.tk_stat & TS_PANEL) == 0) {

			/*
			 * We failed to save the closing point.
			 */
			return;
		}
		if (tekapnl(tsp) == NULL || (fpp1 = tekapnl(tsp)) == NULL) {
			return;		/* memory failure */
		}
		TK.tk_pbeg = TK.tk_pend;
		fpp1->fp_cnt++;
		fpp1 += TK.tk_pbeg;
	}
	else {
		TK.tk_stat |= TS_PANEL;
		TK.tk_pend = 0;
		TK.tk_psiz = 0;
		if ((fpp1 = tekapnl(tsp)) == NULL) {
			return;		/* memory failure */
		}
		TK.tk_pbeg = 1;
		(fpp1++)->fp_cnt = 1;
	}

	/*
	 * Add the first point of the polygon.
	 */
	fpp1->fp_cnt = 1;
	lc_to_pc(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
	(fpp1 + 1)->fp_pnt.p_x = TK.tk_pxcur.p_x;
	(fpp1 + 1)->fp_pnt.p_y = TK.tk_pxcur.p_y;
	TK.tk_pend = TK.tk_pbeg + 2;

	/*
	 * Remove the alpha cursor if the Dialog Area is disabled.
	 */
	if ((TK.tk_flgs & TK_DIALG) == 0) {
		v_scoff();
	}

	return;
}	/* end of ta_lp() */

#undef TK



/*
 * Graphic Text.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lt(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	len;	/* length of character array */
	Register char	*cp;	/* pointer to character array */
	Register char	*cp1;	/* pointer into character array */

	if ((len = TK.tk_alen[0]) < 0 || len > 32767) {
		teke112(tsp);
	}
	else if (TK.tk_stat & TS_PANEL) {
		tekerror(tsp, 0, 3, 1);		/* a panel is being defined */
	}
	else {

		/*
		 * Compute a pointer to the character array.
		 */
		if (len <= MAXCALEN) {
			cp = &TK.tk_p.tk_arr[0].tk_chr[0];
		}
		else if ((cp = m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			cp += sizeof(int);
		}
		else {

			/*
			 * Insufficient memory.
			 */
			tekerror(tsp, 1, 2, 3);
			goto error;
		}

		/*
		 * Check that all the characters in the string are in the
		 * allowed range.
		 */
		if (len > 0) {
			cp1 = cp;
			do {
				if (*cp1 < TK.tk_minc || *cp1 > TK.tk_maxc) {
					teke112(tsp);
					goto error;
				}
				cp1++;
			} while (--len > 0);

			/*
			 * Display the string of Graphtext.
			 */
			v_srot(TK.tk_grval);
			v_sgincr(TK.tk_grinc.s_x, TK.tk_grinc.s_y);
			tektext(tsp, (unsigned char *)cp, TK.tk_alen[0]);
		}
	}

error:
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_lt() */

#undef TK



/*
 * Set Dialog Area Visibility.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lv(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	lu;	/* logical unit number for the window */

	lu = tsp->t_lu;

	switch (TK.tk_val[0]) {

	case 0:		/* make dialog area invisible */
		if (TK.tk_flgs & TK_DVIS) {
			TK.tk_flgs &= ~TK_DVIS;
			tekpalette(lu, tsp, OFF);
			ts_setpal(tsp);
		}
		break;

	case 1:		/* make dialog area visible */
		if ((TK.tk_flgs & TK_DVIS) == 0) {
			TK.tk_flgs |= TK_DVIS;
			tekpalette(lu, tsp, ON);
			ts_setpal(tsp);
		}
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_lv() */

#undef TK



/*
 * Clear Dialog Scroll.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lz(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register col_t	bcol;	/* used to set clear color */

	/*
	 * Clear the Dialog Buffer.
	 */
	tekdbclr(tsp->t_lu, tsp, 0);

	/*
	 * Clear the Dialog Area in the window.
	 */
	if ((bcol = TK.tk_dind.tk_db) != 0) {
		bcol = DIALGC(bcol);
	}
	v_sbcolr(bcol);
	TK.tk_gstat = TG_NOTSU;
	if (TK.tk_bpmod != TG_BPDA) {
		v_bplanes(DAMASK);
		TK.tk_bpmod = TG_BPDA;
	}
	v_clear(0, tsp->t_virt.s_x - 1, 0, TK.tk_dvlin * tsp->t_font.f_bsiz.s_y - 1);

	/*
	 * Home the cursor and start at the beginning of the Dialog buffer.
	 */
	TK.tk_dcur.p_x = 0;
	TK.tk_dcur.p_y = 0;
	TK.tk_d1lin = 0;

	return;
}	/* end of ta_lz() */

#undef TK



/*
 * Set Background Indices.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mb(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	tindex;		/* text background index */
	Register int	dgindex;	/* dash gap index */

	tindex = TK.tk_val[0];
	dgindex = TK.tk_val[1];
	if (tindex < -2 || tindex > 32767) {
		teke112(tsp);
	}
	else if (dgindex < -2 || dgindex > 32767) {
		teke212(tsp);
	}
	else {
		TK.tk_flgs &= ~TK_OSTRIK;

		switch (tindex) {

		case -2:	/* use the current wipe index */
			TK.tk_tbind = TK.tk_wipe;
			break;

		case -1:	/* overstrike mode */
			TK.tk_flgs |= TK_OSTRIK;
			break;

		default:	/* a color index */
			if (tindex > 15) {
				tindex = 15;
			}
			TK.tk_tbind = tindex;
			break;
		}

		TK.tk_gstat = TG_NOTSU;
		TK.tk_flgs &= ~TK_LOSTRK;

		switch (dgindex) {

		case -2:	/* use the current wipe index */
			TK.tk_dgind = TK.tk_wipe;
			break;

		case -1:	/* leave the line-gap pixels unchanged */
			TK.tk_flgs |= TK_LOSTRK;
			break;

		default:	/* it is a color index */
			if (dgindex > 15) {
				dgindex = 15;
			}
			TK.tk_dgind = dgindex;
			break;
		}
	}

	return;
}	/* end of ta_mb() */

#undef TK



/*
 * Set Graphtext Size.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mc(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	height;		/* height of graphtext */

	height = TK.tk_val[1];
	if (height < 1 || height > 4095) {
		teke212(tsp);
	}
	else {
		TK.tk_gsiz = height;
		tekgtinc(tsp);
	}

	return;
}	/* end of ta_mc() */

#undef TK



/*
 * Set Graphics Area Writing Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mg(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* replace mode */
		TK.tk_flgs &= ~TK_OSTRIK;
		break;

	case 1:		/* overstrike mode */
		TK.tk_flgs |= TK_OSTRIK;
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_mg() */

#undef TK



/*
 * Set Line Index.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ml(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	lineindex;	/* line index */

	lineindex = TK.tk_val[0];
	if (lineindex < 0 || lineindex > 32767) {
		teke112(tsp);
	}
	else {
		if (lineindex > 7) {
			lineindex = 7;
		}
		TK.tk_lind = lineindex;
		TK.tk_gstat = TG_NOTSU;
	}

	return;
}	/* end of ta_ml() */

#undef TK



/*
 * Set Marker Type.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mm(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	mtype;	/* marker type */

	mtype = TK.tk_val[0];
	if (mtype < 0 || mtype > 10) {
		teke112(tsp);
	}
	else {
		TK.tk_mtyp = mtype;
	}

	return;
}	/* end of ta_mm() */

#undef TK



/*
 * Set Character Path.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mn(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	cpath;		/* character path */

	cpath = TK.tk_val[0];
	if (cpath < 0 && cpath > 3) {
		teke112(tsp);
	}
	else {
		TK.tk_cpath = cpath;
		tekgtinc(tsp);
	}

	return;
}	/* end of ta_mn() */

#undef TK



/*
 * Select Fill Pattern.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mp(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	fpn;	/* fill pattern number */

	fpn = TK.tk_val[0];
	if ((fpn >= -32767 && fpn <= 16) || (fpn >= 50 && fpn <= 174)) {
		if (fpn < -15) {
			fpn = 0;
		}
		TK.tk_fpn = fpn;
	}
	else {
		teke112(tsp);
	}

	return;
}	/* end of ta_mp() */

#undef TK



/*
 * Set Graphtext Rotation.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mr(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	rot;	/* graphtext rotation */

	rot = TK.tk_val[0];
	if (rot != 0 && rot != 90 && rot != 180 && rot != 270) {
		teke112(tsp);
	}
	else {
		TK.tk_grot.tk_grman = rot;
		TK.tk_grot.tk_grexp = TK.tk_val[1];
		TK.tk_grval = (rot * (1 << (TK.tk_grot.tk_grexp & 1))) % 360;
		tekgtinc(tsp);
	}

	return;
}	/* end of ta_mr() */

#undef TK



/*
 * Set Text Index.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mt(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	textindex;	/* text index */

	textindex = TK.tk_val[0];
	if (textindex < 0 || textindex > 65535) {
		teke112(tsp);
	}
	else {
		if (textindex > 15) {
			textindex = 15;
		}
		TK.tk_tfind = textindex;
	}

	return;
}	/* end of ta_mt() */

#undef TK



/*
 * Set Line Style.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_mv(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	linestyle;	/* line style */

	linestyle = TK.tk_val[0];
	if (linestyle < 0 || linestyle > 7) {
		teke112(tsp);
	}
	else {
		TK.tk_lstyle = linestyle;
		TK.tk_gstat = TG_NOTSU;
	}

	return;
}	/* end of ta_mv() */

#undef TK



/*
 * Set Stop Bits.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nb(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 1:
	case 2:		/* just 1 or 2 are valid */
		TK.tk_stpbits = TK.tk_val[0];
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_nb() */

#undef TK



/*
 * Set EOM Characters.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nc(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 127) {
		teke112(tsp);
	}
	else if (TK.tk_val[1] < 0 || TK.tk_val[1] > 127) {
		teke212(tsp);
	}
	else {
		TK.tk_eom[0] = TK.tk_val[0];
		TK.tk_eom[1] = TK.tk_val[1];
	}

	return;
}	/* end of ta_nc() */

#undef TK



/*
 * Set Transmit Delay.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nd(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 65535) {
		teke112(tsp);
	}
	else {
		TK.tk_trdly = TK.tk_val[0];
	}

	return;
}	/* end of ta_nd() */

#undef TK



/*
 * Set EOF string.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ne(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	len;	/* length of integer array */
	Register int	*ip;	/* pointer to integer array */
	Register int	*ip1;	/* pointer to integer array */
	Register char	*cp;	/* EOF string destination */

	if ((len = TK.tk_alen[0]) < 0 || len > 10) {
		teke112(tsp);
	}
	else {

		/*
		 * Compute a pointer to the integer array.
		 */
#if    MAXIALEN >= 10
		ip = &TK.tk_p.tk_arr[0].tk_int[0];
#else  MAXIALEN < 10
		if (len <= MAXIALEN) {
			ip = &TK.tk_p.tk_arr[0].tk_int[0];
		}
		else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			ip++;
		}
		else {

			/*
			 * Insufficient memory.
			 */
			tekerror(tsp, 1, 2, 3);
			goto error;
		}
#endif MAXIALEN

		/*
		 * Check the characters in the array.
		 */
		ip1 = ip;
		while (--len >= 0) {
			if (*ip1 < 0 || *ip1 > 127) {
				teke112(tsp);
				goto error;
			}
			ip1++;
		}

		/*
		 * The EOF string is OK.
		 */
		TK.tk_leof = len = TK.tk_alen[0];
		cp = &TK.tk_eof[0];
		while (--len >= 0) {
			*cp++ = *ip++;
		}
	}

error:			/* come here if error */
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_ne() */

#undef TK



/*
 * Set Flagging Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nf(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* no flagging */
	case 1:		/* D1/D3 flagging on input */
	case 2:		/* D1/D3 flagging on output */
	case 3:		/* D1/D3 flagging on both input and output */
	case 4:		/* DTR and CTS */
		TK.tk_flmod = TK.tk_val[0];
		break;

	default:
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_nf() */

#undef TK



/*
 * Set Break Time.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nk(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 65535) {
		teke112(tsp);
	}
	else {
		TK.tk_brktim = TK.tk_val[0];
	}

	return;
}	/* end of ta_nk() */

#undef TK



/*
 * Set Transmit Rate Limit.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nl(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 110 || TK.tk_val[0] > 65535) {
		teke112(tsp);
	}
	else {
		TK.tk_trlim = TK.tk_val[0];
	}

	return;
}	/* end of ta_nl() */

#undef TK



/*
 * Prompt Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nm(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* disable prompt mode */
		TK.tk_flgs &= ~TK_PRMPT;
		break;

	case 1:		/* enable prompt mode */
	case 2:
		TK.tk_flgs |= TK_PRMPT;
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_nm() */

#undef TK



/*
 * Set Parity.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_np(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 4) {
		teke112(tsp);
	}
	else {
		TK.tk_parity = TK.tk_val[0];
	}

	return;
}	/* end of ta_np() */

#undef TK



/*
 * Set Queue Size.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nq(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 1 || TK.tk_val[0] > 65535) {
		teke112(tsp);
	}
	else {
		TK.tk_quesz = TK.tk_val[0];
	}

	return;
}	/* end of ta_nq() */

#undef TK



/*
 * Set Baud Rates.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nr(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch	(TK.tk_val[0]) {

	case 1:		/* valid values */
	case 75:
	case 110:
	case 134:
	case 150:
	case 300:
	case 600:
	case 1200:
	case 1800:
	case 2400:
	case 4800:
	case 9600:
	case 19200:
	case 38400:
		switch (TK.tk_val[1]) {

		case 0:		/* valid values */
		case 1:
		case 75:
		case 110:
		case 134:
		case 150:
		case 300:
		case 600:
		case 1200:
		case 1800:
		case 2400:
		case 4800:
		case 9600:
		case 19200:
			break;

		case 38400:
			if (TK.tk_val[0] == 38400) {
				break;
			}

		default:		/* invalid second parameter */
			teke212(tsp);
			return;
		}
		break;

	default:		/* invalid first parameter */
		teke112(tsp);
		return;
	}
	TK.tk_baud.tk_btdr = TK.tk_val[0];
	if ((TK.tk_baud.tk_brdr = TK.tk_val[1]) == 0) {
		TK.tk_baud.tk_brdr = TK.tk_baud.tk_btdr;
	}

	return;
}	/* end of ta_nr() */

#undef TK



/*
 * Set Prompt string.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ns(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	len;	/* length of integer array */
	Register int	*ip;	/* pointer to integer array */
	Register int	*ip1;	/* pointer to integer array */
	Register char	*cp;	/* prompt string destination */

	if ((len = TK.tk_alen[0]) < 0 || len > 10) {
		teke112(tsp);
	}
	else {

		/*
		 * Compute a pointer to the integer array.
		 */
#if    MAXIALEN >= 10
		ip = &TK.tk_p.tk_arr[0].tk_int[0];
#else  MAXIALEN < 10
		if (len <= MAXIALEN) {
			ip = &TK.tk_p.tk_arr[0].tk_int[0];
		}
		else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			ip++;
		}
		else {

			/*
			 * Insufficient memory.
			 */
			tekerror(tsp, 1, 2, 3);
			goto error;
		}
#endif MAXIALEN

		/*
		 * Check the characters in the array.
		 */
		ip1 = ip;
		while (--len >= 0) {
			if (*ip1 < 0 || *ip1 > 127) {
				teke112(tsp);
				goto error;
			}
			ip1++;
		}

		/*
		 * The prompt string is OK.
		 */
		TK.tk_lpstr = len = TK.tk_alen[0];
		cp = &TK.tk_pstr[0];
		while (--len >= 0) {
			*cp++ = *ip++;
		}
	}

error:			/* come here if error */
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_ns() */

#undef TK



/*
 * Set EOL string.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nt(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	len;	/* length of integer array */
	Register int	*ip;	/* pointer to integer array */
	Register int	*ip1;	/* pointer to integer array */
	Register char	*cp;	/* EOL string destination */

	if ((len = TK.tk_alen[0]) < 0 || len > 2) {
		teke112(tsp);
	}
	else {

		/*
		 * Compute a pointer to the integer array.
		 */
#if    MAXIALEN >= 2
		ip = &TK.tk_p.tk_arr[0].tk_int[0];
#else  MAXIALEN < 2
		if (len <= MAXIALEN) {
			ip = &TK.tk_p.tk_arr[0].tk_int[0];
		}
		else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			ip++;
		}
		else {

			/*
			 * Insufficient memory.
			 */
			tekerror(tsp, 1, 2, 3);
			goto error;
		}
#endif MAXIALEN

		/*
		 * Check the characters in the array.
		 */
		ip1 = ip;
		while (--len >= 0) {
			if (*ip1 < 0 || *ip1 > 127) {
				teke112(tsp);
				goto error;
			}
			ip1++;
		}

		/*
		 * The EOL string is OK.
		 */
		TK.tk_leol = len = TK.tk_alen[0];
		cp = &TK.tk_eol[0];
		while (--len >= 0) {
			*cp++ = *ip++;
		}
	}

error:			/* come here if error */
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_nt() */

#undef TK



/*
 * Set Bypass Cancel Character.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_nu(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] >= 0 && TK.tk_val[0] <= 127) {
		TK.tk_bypass = TK.tk_val[0];
	}
	else {
		teke112(tsp);
	}

	return;
}	/* end of ta_nu() */

#undef TK



/*
 * Set Copy Size.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_qa(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* set default copy size */
		TK.tk_uflg &= ~TU_SCPSZ;
		break;

	case 1:		/* set smaller copy size */
		TK.tk_uflg |= TU_SCPSZ;
		break;

	default:
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_qa() */

#undef TK



/*
 * Select Hardcopy Interface.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_qd(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	cptype;		/* copier type */

	if ((cptype = TK.tk_val[0]) < 0 || cptype > 2) {
		teke112(tsp);
	}
	else {
		TK.tk_hcif = cptype;
	}

	return;
}	/* end of ta_qd() */

#undef TK



/*
 * Set Dialog Hardcopy Attributes.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ql(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 32767) {
		teke112(tsp);
	}
	else if (TK.tk_val[1] < 0 || TK.tk_val[1] > 2) {
		teke212(tsp);
	}
	else if (TK.tk_val[2] < 0 || TK.tk_val[2] > 2) {
		teke312(tsp);
	}
	else {
		TK.tk_dhca.tk_dhnop = TK.tk_val[0];
		TK.tk_dhca.tk_dhpo = TK.tk_val[1];
		TK.tk_dhca.tk_dhff = TK.tk_val[2];
	}

	return;
}	/* end of ta_ql() */

#undef TK



/*
 * Set View Attributes.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ra(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	wipeindex;	/* wipe index */

	wipeindex = TK.tk_val[1];
	if (TK.tk_val[0] != -1 && TK.tk_val[0] != 1) {
		teke112(tsp);
	}
	else if (wipeindex < 0 || wipeindex > 65535) {
		teke212(tsp);
	}
	else {
		if (wipeindex > 15) {
			wipeindex = 15;
		}

		/*
		 * We must adjust the alpha cursor invert mask in order to
		 * retain the same cursor color.
		 */
		TK.tk_acmsk ^= TK.tk_wipe ^ wipeindex;
		TK.tk_wipe = wipeindex;
	}

	return;
}	/* end of ta_ra() */

#undef TK



/*
 * Set Pixel Beam Position.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rh(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register pix_d	x;	/* x coordinate of pixel beam position */
	Register pix_d	y;	/* y coordinate of pixel beam position */

	x = TK.tk_xyc[0].p_x;
	y = TK.tk_xyc[0].p_y;

	/*
	 * Limit to the Pixel Viewport.
	 */
	if (x < TK.tk_pvp1.p_x) {
		x = TK.tk_pvp1.p_x;
	}
	else if (x > TK.tk_pvp2.p_x) {
		x = TK.tk_pvp2.p_x;
	}
	if (y < TK.tk_pvp1.p_y) {
		y = TK.tk_pvp1.p_y;
	}
	else if (y > TK.tk_pvp2.p_y) {
		y = TK.tk_pvp2.p_y;
	}
	TK.tk_cpbp.p_x = x;
	TK.tk_cpbp.p_y = y;

	return;
}	/* end of ta_rh() */

#undef TK



/*
 * Runlength Write.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rl(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	*ip;	/* pointer to integer array */
	Register int	*ip1;	/* pointer to integer array */
	Register int	tmp;	/* used for different purposes */
	Register int	n;	/* number of steps to shift right to obtain the length */
	Register int	mask;	/* mask used to extract the color */
	Register int	col;	/* color */
	Register int	nop;	/* number of pixels */

	tmp = TK.tk_alen[0];
	if (tmp < 0 || tmp > 65535) {
		teke112(tsp);
	}
	else {

		/*
		 * Compute a pointer to the integer array.
		 */
		if (tmp <= MAXIALEN) {
			ip = &TK.tk_p.tk_arr[0].tk_int[0];
		}
		else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			ip++;
		}
		else {

			/*
			 * Out of memory.
			 */
			tekerror(tsp, 1, 2, 3);
			goto error;
		}

		/*
		 * Check that the integer array contain valid values.
		 */
		ip1 = ip;
		while (--tmp >= 0) {
			if (*ip1 < 0 || *ip1 > 65535) {
				teke112(tsp);
				goto error;
			}
			ip1++;
		}

		/*
		 * Now we are ready to draw the pixels.
		 */
		n = TK.tk_bpp;
		if (n == 6) {
			n = 4;
		}
		mask = (1 << n) - 1;
		tmp = TK.tk_alen[0];
		v_sopmod(TK.tk_alum);
		TK.tk_gstat = TG_NOTSU;
		if (TK.tk_bpmod != TG_BPGA) {
			v_bplanes(GAMASK);
			TK.tk_bpmod = TG_BPGA;
		}
		while (--tmp >= 0) {
			col = *ip & mask;
			nop = *ip++ >> n;
			tekrunlwr(tsp, nop, col);
		}
	}

error:			/* come here if error */
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_rl() */

#undef TK



/*
 * Raster Write.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rp(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	int	tmp;	/* various uses */
	Register	int	ppc2;	/* number of pixels per character times 2 */
	Register	int	bpp;	/* bits per pixel in packed array */
	Register	int	nop;	/* number of pixels */
	Register	char	*cp;	/* pointer into packed character array */
	Register	char	*cp1;	/* pointer into packed character array */
	static	 const	int	ppctab[] = {	/* number of pixels per character times 2 */
		0,		/* not used */
		2 * 6,
		2 * 3,
		2 * 2,
		3,		/* 2 * 1.5 */
		0,		/* not used */
		2 * 1
	};

	tmp = TK.tk_alen[0];
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 65535) {
		teke112(tsp);
	}
	else if (tmp < 0) {
		teke212(tsp);
	}
	else {

		/*
		 * Compute a pointer to the character array.
		 */
		if (tmp <= MAXCALEN) {
			cp = &TK.tk_p.tk_arr[0].tk_chr[0];
		}
		else if ((cp = m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			cp += sizeof(int);
		}
		else {

			/*
			 * Out of memory.
			 */
			tekerror(tsp, 2, 2, 3);
			goto error;
		}

		/*
		 * Check that the format of the packed array is correct.
		 */
		bpp = TK.tk_bpp;
		nop = 0;
		cp1 = cp;
		ppc2 = ppctab[bpp];
		while (--tmp >= 0) {
			if (*cp1 < ' ' || *cp1 > '`') {
				teke212(tsp);
				goto error;
			}
			else if (*cp1 != '`') {
				nop += ppc2;
			}
			cp1++;
		}
		nop /= 2;
		if (nop != TK.tk_val[0]) {
			teke212(tsp);
			goto error;
		}

		/*
		 * Now we are ready to write the pixels.
		 */
		v_sopmod(TK.tk_alum);
		if (TK.tk_bpmod != TG_BPGA) {
			v_bplanes(GAMASK);
			TK.tk_bpmod = TG_BPGA;
		}
		TK.tk_gstat = TG_NOTSU;

		while (nop > 0) {
			tmp = *cp++;
			if (tmp == '`') {

				/*
				 * Move to the start of the next lower pixel
				 * row in the pixel viewport.
				 */
				TK.tk_cpbp.p_x = TK.tk_pvp1.p_x;
				if (--(TK.tk_cpbp.p_y) < TK.tk_pvp1.p_y) {
					TK.tk_cpbp.p_y = TK.tk_pvp2.p_y;
				}
			}
			else {

				switch (bpp) {

				case 1:		/*  1 bit per pixel */
					tekrastwr(tsp, (tmp >> 5) & 1);
					tekrastwr(tsp, (tmp >> 4) & 1);
					tekrastwr(tsp, (tmp >> 3) & 1);
					tekrastwr(tsp, (tmp >> 2) & 1);
					tekrastwr(tsp, (tmp >> 1) & 1);
					tekrastwr(tsp, tmp & 1);
					nop -= 6;
					break;

				case 2:		/* 2 bits per pixel */
					tekrastwr(tsp, (tmp >> 4) & 0x03);
					tekrastwr(tsp, (tmp >> 2) & 0x03);
					tekrastwr(tsp, tmp & 0x03);
					nop -= 3;
					break;

				case 3:		/* 3 bits per pixel */
					tekrastwr(tsp, (tmp >> 3) & 0x07);
					tekrastwr(tsp, tmp & 0x07);
					nop -= 2;
					break;

				case 4:		/* 4 bits per pixel */
					tekrastwr(tsp, (tmp >> 2) & 0x0f);
					if (--nop > 0) {
						tekrastwr(tsp, ((tmp << 2) & 0x0c) | ((*cp >> 4) & 0x03));
						tekrastwr(tsp, *cp & 0x0f);
						nop -= 2;
						cp++;
					}
					break;

				case 6:		/* 6 bits per pixel */
					tekrastwr(tsp, tmp & 0x0f);
					nop--;
					break;
				}
			}
		}
	}

error:
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_rp() */

#undef TK



/*
 * Rectangle Fill.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rr(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register pix_d	x1;	/* x coordinate of first corner */
	Register pix_d	y1;	/* y coordinate of first corner */
	Register pix_d	x2;	/* x coordinate of second corner */
	Register pix_d	y2;	/* y coordinate of second corner */
	Register int	cindex;	/* color index to fill with */

	x1 = TK.tk_xyc[0].p_x;
	y1 = TK.tk_xyc[0].p_y;
	x2 = TK.tk_xyc[1].p_x;
	y2 = TK.tk_xyc[1].p_y;
	cindex = TK.tk_val[0];
	if (x1 < 0 || x1 >= tsp->t_virt.s_x || y1 < 0 || y1 >= tsp->t_virt.s_y) {
		teke112(tsp);
	}
	else if (x2 < 0 || x2 >= tsp->t_virt.s_x || y2 < 0 || y2 >= tsp->t_virt.s_y) {
		teke212(tsp);
	}
	else if (cindex < 0 || cindex > 65535) {
		teke312(tsp);
	}
	else {
		if (cindex > 15) {
			cindex = 15;
		}
		if (TK.tk_bpmod != TG_BPGA) {
			v_bplanes(GAMASK);
			TK.tk_bpmod = TG_BPGA;
		}
		TK.tk_gstat = TG_NOTSU;
		v_sopmod(TK.tk_alum);
		v_cfill(x1, y1, x2, y2, cindex);
	}

	return;
}	/* end of ta_rr() */

#undef TK



/*
 * Set Pixel Viewport.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rs(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register pix_d	x1;	/* x coordinate of first point */
	Register pix_d	y1;	/* y coordinate of first point */
	Register pix_d	x2;	/* x coordinate of second point */
	Register pix_d	y2;	/* y coordinate of second point */
	Register pix_d	tmp;	/* temporary used for swapping */

	x1 = TK.tk_xyc[0].p_x;
	y1 = TK.tk_xyc[0].p_y;
	x2 = TK.tk_xyc[1].p_x;
	y2 = TK.tk_xyc[1].p_y;
	if (x1 < 0 || x1 >= tsp->t_virt.s_x || y1 < 0 || y1 >= tsp->t_virt.s_y) {
		teke112(tsp);
	}
	else if (x2 < 0 || x2 >= tsp->t_virt.s_x || y2 < 0 || y2 >= tsp->t_virt.s_y) {
		teke212(tsp);
	}
	else {

		/*
		 * Sort the corners.
		 */
		if (x1 > x2) {
			tmp = x1;
			x1 = x2;
			x2 = tmp;
		}
		if (y1 > y2) {
			tmp = y1;
			y1 = y2;
			y2 = tmp;
		}
		TK.tk_pvp1.p_x = x1;
		TK.tk_pvp1.p_y = y1;
		TK.tk_pvp2.p_x = x2;
		TK.tk_pvp2.p_y = y2;
		TK.tk_cpbp.p_x = x1;
		TK.tk_cpbp.p_y = y2;
	}

	return;
}	/* end of ta_rs() */

#undef TK



/*
 * Begin Pixel Operations.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ru(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	alu;	/* ALU mode */
	Register int	bpp;	/* bits per pixel */

	alu = TK.tk_val[1];
	bpp = TK.tk_val[2];
	if (TK.tk_val[0] < -1 || TK.tk_val[0] > 1) {
		teke112(tsp);
	}
	else if (alu != 0 && alu != 7 && alu != 11 && alu != 12 && alu != 15) {
		teke212(tsp);
	}
	else if (bpp < 0 || bpp > 6 || bpp == 5) {
		teke312(tsp);
	}
	else {

		/*
		 * The parameters are valid.
		 */
		switch (alu) {

		case 0:			/* no change */
			break;

		case 7:			/* XOR */
			TK.tk_alum = WD_OEOR;
			break;

		case 11:		/* replace */
			TK.tk_alum = WD_ORPL;
			break;

		case 12:		/* AND */
			TK.tk_alum = WD_OAND;
			break;

		case 15:		/* OR */
			TK.tk_alum = WD_OOR;
			break;
		}

		TK.tk_bpp = bpp;
	}

	return;
}	/* end of ta_ru() */

#undef TK



/*
 * Set Window.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rw(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	x1;	/* x coordinate of lower left corner */
	Register int	y1;	/* y coordinate of lower left corner */
	Register int	x2;	/* x coordinate of upper right corner */
	Register int	y2;	/* y coordinate of upper right corner */
	Register long	cnv;	/* used to compute window width or height */
	Register int	tmp;	/* temporary */

	x1 = TK.tk_xyc[0].p_x;
	y1 = TK.tk_xyc[0].p_y;
	x2 = TK.tk_xyc[1].p_x;
	y2 = TK.tk_xyc[1].p_y;
	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;
	}
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;
	}
	if (x1 == x2) {
		if (y1 == y2) {

			/*
			 * The default window.
			 */
			TK.tk_worg.p_x = 0;
			TK.tk_worg.p_y = 0;
			TK.tk_wsiz.s_x = 4096;

			/*
			 * The pixel size of the 4107 is 640x480. The default
			 * logical size is 4096x3132. Hence the logical height
			 * is 4096 * height / width + 60.
			 */
			cnv = 4096 * tsp->t_virt.s_y + tsp->t_virt.s_x / 2;
			cnv /= tsp->t_virt.s_x;
			cnv += 60;
			if (cnv > 4096) {
				cnv = 4096;
			}
		}
		else {

			/*
			 * The window shall have the same aspect ratio as the
			 * virtual screen.
			 */
			TK.tk_worg.p_x = x1;
			TK.tk_worg.p_y = y1;
			TK.tk_wsiz.s_y = y2 - y1 + 1;
			if (TK.tk_wsiz.s_y < 2) {
				TK.tk_wsiz.s_y = 2;
			}
			cnv = TK.tk_wsiz.s_y * tsp->t_virt.s_x + tsp->t_virt.s_y / 2;
			cnv /= tsp->t_virt.s_y;
			if (cnv < 2) {
				cnv = 2;
			}
			else if (cnv > 4096) {
				cnv = 4096;
			}
			TK.tk_wsiz.s_x = cnv;
		}
	}
	else if (y1 == y2) {

		/*
		 * The window shall have the same aspect ratio as the virtual
		 * screen.
		 */
		TK.tk_worg.p_x = x1;
		TK.tk_worg.p_y = y1;
		TK.tk_wsiz.s_x = x2 - x1 + 1;
		if (TK.tk_wsiz.s_x < 2) {
			TK.tk_wsiz.s_x = 2;
		}
		cnv = TK.tk_wsiz.s_x * tsp->t_virt.s_y + tsp->t_virt.s_x / 2;
		cnv /= tsp->t_virt.s_x;
		if (cnv < 2) {
			cnv = 2;
		}
		else if (cnv > 4096) {
			cnv = 4096;
		}
		TK.tk_wsiz.s_y = cnv;
	}
	else {

		/*
		 * Use the given coordinates as is.
		 */
		TK.tk_worg.p_x = x1;
		TK.tk_worg.p_y = y1;
		if ((TK.tk_wsiz.s_x = x2 - x1 + 1) < 2) {
			TK.tk_wsiz.s_x = 2;
		}
		if ((TK.tk_wsiz.s_y = y2 - y1 + 1) < 2) {
			TK.tk_wsiz.s_y = 2;
		}
	}
	TK.tk_wm1sz.s_x = TK.tk_wsiz.s_x - 1;
	TK.tk_wm1sz.s_y = TK.tk_wsiz.s_y - 1;

	/*
	 * Compute the new logical size of the font box.
	 */
	cnv = tsp->t_font.f_bsiz.s_x * TK.tk_wsiz.s_x + tsp->t_virt.s_x / 2;
	TK.tk_fsz.s_x = cnv / tsp->t_virt.s_x;
	cnv = tsp->t_font.f_bsiz.s_y * TK.tk_wsiz.s_y + tsp->t_virt.s_y / 2;
	TK.tk_fsz.s_y = cnv / tsp->t_virt.s_y;

	/*
	 * Adjust the current position.
	 */
	lc_to_pc(tsp, TK.tk_cur.p_x, TK.tk_cur.p_y);

	return;
}	/* end of ta_rw() */

#undef TK



/*
 * Pixel Copy.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rx(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < -1 || TK.tk_val[0] > 1) {
		teke112(tsp);
	}
	else if (TK.tk_xyc[0].p_x >= tsp->t_virt.s_x || TK.tk_xyc[0].p_y >= tsp->t_virt.s_y) {
		teke212(tsp);
	}
	else if (TK.tk_xyc[1].p_x >= tsp->t_virt.s_x || TK.tk_xyc[1].p_y >= tsp->t_virt.s_y) {
		teke312(tsp);
	}
	else if (TK.tk_xyc[2].p_x >= tsp->t_virt.s_x || TK.tk_xyc[2].p_y >= tsp->t_virt.s_y) {
		tekerror(tsp, 4, 1, 2);
	}
	else {

		/*
		 * Perform the copy.
		 */
	}

	return;
}	/* end of ta_rx() */

#undef TK



/*
 * Set Segment Position.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_sx(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register pix_d	x;	/* x coordinate */
	Register pix_d	y;	/* y coordinate */
	Register pix_d	tmp;	/* temporary */
	Register long	cnv;	/* used to convert from logical to pixel coordinate */

	if (TK.tk_val[0] != 0) {
		teke112(tsp);
	}
	else {

		/*
		 * Limit the new position to the window.
		 */
		x = TK.tk_xyc[0].p_x;
		if (x < TK.tk_worg.p_x) {
			x = TK.tk_worg.p_x;
		}
		else {
			tmp = TK.tk_wsiz.s_x + TK.tk_worg.p_x - 1;
			if (x > tmp) {
				x = tmp;
			}
		}
		y = TK.tk_xyc[0].p_y;
		if (y < TK.tk_worg.p_y) {
			y = TK.tk_worg.p_y;
		}
		else {
			tmp = TK.tk_wsiz.s_y + TK.tk_worg.p_y - 1;
			if (y > tmp) {
				y = tmp;
			}
		}

		/*
		 * Convert the logical coordinate to a pixel coordinate.
		 */
		cnv = (x - TK.tk_worg.p_x) * TK.tk_vm1sz.s_x + (unsigned)TK.tk_wm1sz.s_x / 2;
		x = cnv / TK.tk_wm1sz.s_x;
		cnv = (y - TK.tk_worg.p_y) * TK.tk_vm1sz.s_y + (unsigned)TK.tk_wm1sz.s_y / 2;
		y = cnv / TK.tk_wm1sz.s_y;

		/*
		 * Try to move the hair cross, i.e. the mouse pointer.
		 */
		ts_mvmous(tsp, x, y);
	}

	return;
}	/* end of ta_sx() */

#undef TK



/*
 * Set Background Color.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_tb(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	flag;		/* flag */

	if (tekc1col(tsp) == OK) {

		/*
		 * Modify the graphics area color table.
		 */
		TK.tk_grcol[0] = TK.tk_val[0];
		TK.tk_grcol[1] = TK.tk_val[1];
		TK.tk_grcol[2] = TK.tk_val[2];

		/*
		 * Modify the palette table and if it is the level 0 window
		 * also modify the palette.
		 */
		flag = OFF;
		if (TK.tk_flgs & TK_DVIS) {
			flag = ON;
		}
		tekpalette(tsp->t_lu, tsp, flag);
		ts_1pal(tsp, 0, TK.tk_val[0], TK.tk_val[1], TK.tk_val[2]);
	}

	return;
}	/* end of ta_tb() */

#undef TK



/*
 * Set GIN Cursor Color.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_tc(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (tekc1col(tsp) == OK) {
		TK.tk_gccol[0] = TK.tk_val[0];
		TK.tk_gccol[1] = TK.tk_val[1];
		TK.tk_gccol[2] = TK.tk_val[2];
	}

	return;
}	/* end of ta_tc() */

#undef TK



/*
 * Set Alpha Cursor Indices.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_td(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	firstindex;	/* first alpha cursor index */

	/*
	 * On a Tektronix terminal the alpha cursor blinks between the colors
	 * specified by the first and second index. As long as cursor blink
	 * is not implemented, just use the first index.
	 */
	firstindex = TK.tk_val[0];
	if (firstindex < 0 || firstindex > 65535) {
		teke112(tsp);
	}
	else if (TK.tk_val[1] < 0 || TK.tk_val[1] > 65535) {
		teke212(tsp);
	}
	else {
		if (firstindex > 7) {
			firstindex = 7;
		}

		/*
		 * Compute the invert mask to use for the alpha cursor.
		 * If the Dialog Area is enabled the Dialog Area cursor color
		 * is changed, otherwise the graphics area cursor.
		 */
		if ((TK.tk_flgs & TK_DIALG) == 0) {
			TK.tk_acmsk = TK.tk_wipe ^ firstindex;
		}
		else {
			TK.tk_dind.tk_cmsk = DIALGC(firstindex);
			if (TK.tk_dind.tk_db != 0) {
				TK.tk_dind.tk_cmsk ^= DIALGC(TK.tk_dind.tk_db);
			}
		}
	}

	return;
}	/* end of ta_td() */

#undef TK



/*
 * Set Dialog Area Color Map.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_tf(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	  int	len;	/* length of integer array */
	Register	  int	*ip;	/* pointer into integer array */
	Register	  int	*ip1;	/* pointer into integer array */
	Register unsigned char	*colp;	/* pointer into Dialog Area color table */

	if ((len = TK.tk_alen[0]) < 0 || len % 4 != 0) {
		goto error1;		/* illegal array length */
	}

	/*
	 * Compute a pointer to the integer array.
	 */
	if (len <= MAXIALEN) {
		ip = &TK.tk_p.tk_arr[0].tk_int[0];
	}
	else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
		ip++;
	}
	else {

		/*
		 * Out of memory.
		 */
		tekerror(tsp, 1, 2, 3);
		goto error2;
	}

	/*
	 * Check that the array contains valid values and convert the values
	 * to RGB intensities.
	 */
	ip1 = ip;
	while (len > 0) {
		if (*ip1 < 0 || *ip1 > 7 || *(ip1 + 1) < -32768 || *(ip1 + 1) > 32767 ||
		    *(ip1 + 2) < 0 || *(ip1 + 2) > 100 || *(ip1 + 3) < 0 || *(ip1 + 3) > 100) {
			goto error1;
		}
		hlstorgb(*(ip1 + 1), *(ip1 + 2), *(ip1 + 3), ip1 + 1, ip1 + 2, ip1 + 3);
		ip1 += 4;
		len -= 4;
	}

	/*
	 * All the values in the integer array are valid. Modify the Dialog
	 * Area color table.
	 */
	len = TK.tk_alen[0];
	while (len > 0) {
		colp = &TK.tk_txcol[3*(*ip)];
		*colp = *(ip + 1);
		*(colp + 1) = *(ip + 2);
		*(colp + 2) = *(ip + 3);
		ip += 4;
		len -= 4;
	}

	/*
	 * Update the palette table and if it is the level 0 window, modify
	 * the palette.
	 */
	len = OFF;
	if (TK.tk_flgs & TK_DVIS) {
		len = ON;
	}
	tekpalette(tsp->t_lu, tsp, len);
	ts_setpal(tsp);
	goto skiperr;

error1:
	teke112(tsp);
error2:
skiperr:
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_tf() */

#undef TK



/*
 * Set Surface Color Map.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_tg(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	  int	len;	/* integer array length */
	Register	  int	*ip;	/* pointer to integer array */
	Register	  int	*ip1;	/* pointer into integer array */
	Register unsigned char	*colp;	/* pointer to color table entry */

	len = TK.tk_alen[0];
	if (TK.tk_val[0] != 1) {
		teke112(tsp);
	}
	else if (len < 0 || len % 4 != 0) {
		goto error1;	/* illegal array length */
	}
	else {
		if (len <= MAXIALEN) {
			ip = &TK.tk_p.tk_arr[0].tk_int[0];
		}
		else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
			ip++;	/* skip array number */
		}
		else {

			/*
			 * Out of memory.
			 */
			tekerror(tsp, 2, 2, 3);
			goto error2;
		}

		/*
		 * Check that the array contains valid values and convert the
		 * values to RGB intensities.
		 * At the moment blinking colours are converted to
		 * non-blinking.
		 */
		ip1 = ip;
		switch (TK.tk_csm) {

		case 1:			/* RGB */
			while (len > 0) {
				if (*(ip1 + 3) >= 1000) {
					*(ip1 + 3) -= 1000;
				}
				if (*ip1 < 0 || *ip1 > 15 || *(ip1 + 1) < 0 || *(ip1 + 1) > 100 ||
				    *(ip1 + 2) < 0 || *(ip1 + 2) > 100 ||
				    *(ip1 + 3) < 0 || *(ip1 + 3) > 100) {
					goto error1;
				}
				rgbtorgb(*(ip1 + 1), *(ip1 + 2), *(ip1 + 3), ip1 + 1, ip1 + 2, ip1 + 3);
				ip1 += 4;
				len -= 4;
			}
			break;

		case 2:			/* CMY */
			while (len > 0) {
				if (*(ip1 + 3) >= 1000) {
					*(ip1 + 3) -= 1000;
				}
				if (*ip1 < 0 || *ip1 > 15 || *(ip1 + 1) < 0 || *(ip1 + 1) > 100 ||
				    *(ip1 + 2) < 0 || *(ip1 + 2) > 100 ||
				    *(ip1 + 3) < 0 || *(ip1 + 3) > 100) {
					goto error1;
				}
				cmytorgb(*(ip1 + 1), *(ip1 + 2), *(ip1 + 3), ip1 + 1, ip1 + 2, ip1 + 3);
				ip1 += 4;
				len -= 4;
			}
			break;

		case 3:			/* HLS */
			while (len > 0) {
				if (*(ip1 + 3) >= 1000) {
					*(ip1 + 3) -= 1000;
				}
				if (*ip1 < 0 || *ip1 > 15 || *(ip1 + 1) < -32768 || *(ip1 + 1) > 32767 ||
				    *(ip1 + 2) < 0 || *(ip1 + 2) > 100 ||
				    *(ip1 + 3) < 0 || *(ip1 + 3) > 100) {
					goto error1;
				}
				hlstorgb(*(ip1 + 1), *(ip1 + 2), *(ip1 + 3), ip1 + 1, ip1 + 2, ip1 + 3);
				ip1 += 4;
				len -= 4;
			}
			break;
		}

		/*
		 * All the values in the array are valid. Modify the graphics
		 * area color table.
		 */
		len = TK.tk_alen[0];
		while (len > 0) {
			colp = &TK.tk_grcol[3*(*ip)];
			*colp = *(ip + 1);
			*(colp + 1) = *(ip + 2);
			*(colp + 2) = *(ip + 3);
			ip += 4;
			len -= 4;
		}

		/*
		 * Modify the palette table and if it is the level 0 window,
		 * also modify the palette.
		 */
		len = OFF;
		if (TK.tk_flgs & TK_DVIS) {
			len = ON;
		}
		tekpalette(tsp->t_lu, tsp, len);
		ts_setpal(tsp);
	}
	goto skiperr;
error1:
	teke212(tsp);
error2:
skiperr:
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_tg() */

#undef TK



/*
 * Set Color Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_tm(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{

	/*
	 * At the moment only the color-specifying-mode is supported. However
	 * it is checked that the other two parameters have valid values.
	 */
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 3) {
		teke112(tsp);
	}
	else if (TK.tk_val[1] < 0 || TK.tk_val[1] > 3) {
		teke212(tsp);
	}
	else if (TK.tk_val[2] < 0 || TK.tk_val[2] > 1) {
		teke312(tsp);
	}
	else {
		if (TK.tk_val[0] != 0) {
			TK.tk_csm = TK.tk_val[0];
		}
		if (TK.tk_val[1] != 0) {
			TK.tk_com = TK.tk_val[1];
		}
	}

	return;
}	/* end of ta_tm() */

#undef TK
