/* tek4105s.c */

/*
 * This file contains support routines for the Tektronix 4105 terminal
 * emulator.
 */

/* 1986-06-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	tekinit()
 *	teke112()
 *	teke212()
 *	teke312()
 *	tekerror()
 *	tekginky()
 *	lc_to_pc()
 *	pc_to_lc()
 *	tekintrep()
 *	tekcrdrep()
 *	tekreport()
 *	tekmacro()
 *	tekkyexp()
 *	tekmkexp()
 *	tekline()
 *	tekpolyl()
 *	tekmark()
 *	tekdalloc()
 *	tekdbclr()
 *	tekdiasz()
 *	tekrdia()
 *	tekdatxt()
 *	tekckscroll()
 *	tektext()
 *	tekgtinc()
 *	tekgrclr()
 *	tekrastwr()
 *	tekrunlwr()
 *	tekc1col()
 *	hlstorgb()
 *	cmytorgb()
 *	rgbtorgb()
 *	rgbtocsm()
 *	tekicols()
 *	tekpalette()
 *	teknxtpnl()
 *	tekapnl()
 *	tekpnlpnt()
 *	tekendpnl()
 *	tekpnlerr()
 *	tekonhc()
 *	tekofhc()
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
 * This function initializes the most things for a Tektronix window.
 * It used used when the window is opened and when we receive the Reset
 * command.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekinit(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	Register byte	*bp;		/* to initialize arrays */
	Register int	cnt;		/* counter */
	Register long	cnv;		/* used to convert to logical size */

	TK.tk_worg.p_x = 0;
	TK.tk_worg.p_y = 0;
	TK.tk_wsiz.s_x = 4096;
	TK.tk_wm1sz.s_x = 4096 - 1;

	/*
	 * The pixel size of the 4107 is 640x480. The default logical size is
	 * 4096x3132. Hence the logical height is 4096 * height / width + 60.
	 */
	cnv = 4096 * tsp->t_virt.s_y + tsp->t_virt.s_x / 2;
	cnv /= tsp->t_virt.s_x;
	cnv += 60;
	if (cnv > 4096) {
		cnv = 4096;
	}
	TK.tk_wsiz.s_y = cnv;
	TK.tk_wm1sz.s_y = cnv - 1;
	TK.tk_mtyp = 0;
	TK.tk_lstyle = 0;
	TK.tk_wipe = 0;
	TK.tk_tbind = 0;
	TK.tk_tfind = 1;
	TK.tk_dgind = 0;
	TK.tk_lind = 1;
	TK.tk_acmsk = 0 ^ 1;
	TK.tk_dind.tk_cmsk = 0 ^ DIALGC(1);
	TK.tk_kxch = CC_DL;
	TK.tk_fpn = -1;
	TK.tk_leof = 0;
	TK.tk_leol = 1;
	TK.tk_eol[0] = '\r';
	TK.tk_lpstr = 0;
	TK.tk_eom[0] = '\r';
	TK.tk_eom[1] = '\n';
	TK.tk_bypass = '\n';
	TK.tk_parf = NULL;
	TK.tk_flgs = TK_KYEXP | TK_OSTRIK | TK_LOSTRK | TK_DVIS;
	if (CKDIALG()) {
		TK.tk_flgs |= TK_DIALG;
	}
	TK.tk_stat = 0;
	TK.tk_csm = 3;
	TK.tk_com = 1;
	TK.tk_mnd = 0;
	TK.tk_ecnt = 0;
	TK.tk_etr = 2;	/* error threshold */
	TK.tk_pvp1.p_x = 0;
	TK.tk_pvp1.p_y = 0;
	TK.tk_pvp2.p_x = tsp->t_virt.s_x - 1;
	TK.tk_pvp2.p_y = tsp->t_virt.s_y - 1;
	TK.tk_cpbp.p_x = 0;
	TK.tk_cpbp.p_y = TK.tk_pvp2.p_y;
	TK.tk_alum = WD_ORPL;
	TK.tk_bpp = 6;
	cnv = tsp->t_font.f_bsiz.s_x * 4096 + tsp->t_virt.s_x / 2;
	TK.tk_fsz.s_x = cnv / tsp->t_virt.s_x;
	cnv = tsp->t_font.f_bsiz.s_y * TK.tk_wsiz.s_y + tsp->t_virt.s_y / 2;
	TK.tk_fsz.s_y = cnv / tsp->t_virt.s_y;
	TK.tk_yhome = TK.tk_wsiz.s_y - TK.tk_fsz.s_y;
	lc_to_pc(tsp, 0, TK.tk_yhome);
	TK.tk_wcur.tk_hiy = 0;
	TK.tk_wcur.tk_xtra = 0;
	TK.tk_wcur.tk_loy = 0;
	TK.tk_wcur.tk_hix = 0;

	TK.tk_dacols = tsp->t_virt.s_x / tsp->t_font.f_bsiz.s_x;
	if (TK.tk_dacols <= 0) {
		TK.tk_dacols = 1;
	}
	else if (TK.tk_dacols > DL_COLS) {
		TK.tk_dacols = DL_COLS;
	}
	TK.tk_darows = tsp->t_virt.s_y / tsp->t_font.f_bsiz.s_y;
	if (TK.tk_darows < 2) {
		TK.tk_darows = 2;
	}
	TK.tk_dvlin = TK.tk_darows;
	if (TK.tk_dvlin > TK.tk_dblin) {
		TK.tk_dvlin = TK.tk_dblin;
	}
	TK.tk_d1lin = 0;
	TK.tk_dcur.p_x = 0;
	TK.tk_dcur.p_y = 0;
	TK.tk_gsiz = tsp->t_font.f_bsiz.s_y * 4096 + tsp->t_virt.s_x / 2;
	TK.tk_gsiz /= tsp->t_virt.s_x;
	TK.tk_grot.tk_grman = 0;
	TK.tk_grot.tk_grexp = 0;
	TK.tk_grval = 0;
	TK.tk_cpath = 0;
	TK.tk_grinc.s_x = tsp->t_font.f_bsiz.s_x;
	TK.tk_grinc.s_y = 0;
	if ((TK.tk_minc = tsp->t_font.f_minc) < ' ') {
		TK.tk_minc = ' ';
	}
	if ((TK.tk_maxc = tsp->t_font.f_maxc) > '~') {
		TK.tk_maxc = '~';
	}
	cnt = TEKTSSZ;
	bp = &TK.tk_tstop[0];
	do {
		*bp++ = 1;
	} while (--cnt > 0);
	bp = &TK.tk_kmac[0];
	cnt = KMACMAX - KMACMIN + 1;
	do {
		*bp++ = 0;
	} while (--cnt > 0);
	bp = &TK.tk_mmac[0];
	cnt = 3 * 8;
	do {
		*bp++ = 0;
	} while (--cnt > 0);

	TK.tk_gcnsp = 10;
	TK.tk_gcssp = 1;
	TK.tk_uflg = TU_DIM;
	TK.tk_edchr.tk_cdel = CC_RUB;
	TK.tk_edchr.tk_ldel = CC_CAN;
	TK.tk_edchr.tk_tlit = '~';
	TK.tk_stpbits = 1;
	TK.tk_trdly = 100;
	TK.tk_flmod = 0;
	TK.tk_brktim = 200;
	TK.tk_trlim = 19200;
	TK.tk_parity = 0;
	TK.tk_quesz = 300;
	TK.tk_baud.tk_btdr = 2400;
	TK.tk_baud.tk_brdr = 2400;
	TK.tk_hcif = 2;
	TK.tk_dhca.tk_dhnop = 1;
	TK.tk_dhca.tk_dhpo = 0;
	TK.tk_dhca.tk_dhff = 0;
	TK.tk_gccol[0] = TK.tk_gccol[1] = TK.tk_gccol[2] = 255;
	TK.tk_bpmod = TG_BPALL;
	TK.tk_gstat = TG_NOTSU;

	return;
}	/* end of tekinit() */

#undef TK



/*
 * This function is called when an error in parameter 1 of type 1 and with
 * severity level 2 is encountered.
 * Its only purpose is to save space.
 */

teke112(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	tekerror(tsp, 1, 1, 2);

	return;
}	/* end of teke112() */



/*
 * This function is called when an error in parameter 2 of type 1 and with
 * severity level 2 is encountered.
 * Its only purpose is to save space.
 */

teke212(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	tekerror(tsp, 2, 1, 2);

	return;
}	/* end of teke212() */



/*
 * This function is called when an error in parameter 3 of type 1 and with
 * severity level 2 is encountered.
 * Its only purpose is to save space.
 */

teke312(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	tekerror(tsp, 3, 1, 2);

	return;
}	/* end of teke312() */



/*
 * This function is called when an error is encountered.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekerror(tsp, pno, etype, level)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	pno;	/* parameter number */
Register	int	etype;	/* error type */
Register	int	level;	/* severity level */
{
	Register struct	errque	*eqp;		/* pointer into error queue */
	Register	char	*cp;		/* used to construct error message */
	Register	int	tmp;		/* temporary */
	Register	int	cnt;		/* error count */
	word			statsav;	/* save of terminal status flags */
	word			flgssav;	/* save of terminal flags */
	char			buf[4];		/* used to construct error message */
	static		char	*levmsg[] = {
		"Issues Message ",
		"Issues Warning ",
		"Detects Error ",
		"System Error "
	};
	static		char	*typmsg[] = {
		"Existence Problem",
		"Invalid Value",
		"Out of Memory Problem",
		"Context Problem with"
	};

	/*
	 * Check if there already is an occurence of the error in the queue.
	 */
	cnt = 0;
	tmp = 0;
	eqp = &TK.tk_eque[0];
	while (tmp < TK.tk_ecnt) {
		if (eqp->eq_op[0] == TK.tk_ech[0] && eqp->eq_op[1] == TK.tk_ech[1] &&
		    eqp->eq_pno == pno && eqp->eq_etyp == etype) {
			cnt = eqp->eq_cnt;
			break;
		}
		eqp++;
		tmp++;
	}
	if (tmp > 7) {
		tmp = 7;
		eqp--;
	}
	while (--tmp >= 0) {
		eqp->eq_op[0] = (eqp - 1)->eq_op[0];
		eqp->eq_op[1] = (eqp - 1)->eq_op[1];
		eqp->eq_pno = (eqp - 1)->eq_pno;
		eqp->eq_etyp = (eqp - 1)->eq_etyp;
		eqp->eq_lev = (eqp - 1)->eq_lev;
		eqp->eq_cnt = (eqp - 1)->eq_cnt;
		eqp--;
	}

	/*
	 * Add the new error to the beginning of the queue.
	 */
	eqp->eq_op[0] = TK.tk_ech[0];
	eqp->eq_op[1] = TK.tk_ech[1];
	eqp->eq_pno = pno;
	eqp->eq_etyp = etype;
	eqp->eq_lev = level;
	eqp->eq_cnt = cnt + 1;
	if (cnt == 0 && TK.tk_ecnt < 8) {
		TK.tk_ecnt++;
	}

	/*
	 * If the error severity level is greater than or equal to the error
	 * threshold, display a message.
	 */
	if (level >= TK.tk_etr) {
		statsav = TK.tk_stat;
		flgssav = TK.tk_flgs;
		TK.tk_stat = TS_LOCAL;
		TK.tk_flgs &= ~(TK_CRLF | TK_LFCR);
		tek_out(tsp, "\r\n>> Terminal ", 14);
		cp = levmsg[level];
		tek_out(tsp, cp, strlen(cp));
		buf[0] = TK.tk_ech[0];
		buf[1] = TK.tk_ech[1];
		buf[2] = pno + '0';
		buf[3] = etype + '0';
		tek_out(tsp, &buf[0], 4);
		tek_out(tsp, ":\r\n>>     ", 10);
		if (etype == 4) {
			cp = "(ESC)(?)(?) Command is Not Implemented\n\r";
			*(cp + 6) = TK.tk_ech[0];
			*(cp + 9) = TK.tk_ech[1];
			tek_out(tsp, cp, 40);
		}
		else {
			cp = typmsg[etype];
			tek_out(tsp, cp, strlen(cp));
			if (etype != 3) {
				cp = " in Parameter # of";
				*(cp + 14) = pno + '0';
				tek_out(tsp, cp, 18);
			}
			cp = " (ESC)(?)(?) Command.\r\n";
			*(cp + 7) = TK.tk_ech[0];
			*(cp + 10) = TK.tk_ech[1];
			tek_out(tsp, cp, 23);
		}
		TK.tk_flgs = flgssav;
		TK.tk_stat = statsav;
	}

	return;
}	/* end of tekerror() */

#undef TK



/*
 * This function is called when we are in GIN mode and a key has been pressed
 * on the keyboard.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekginky(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			c;	/* character code for pressed key */
{
	int			x;		/* GIN cursor coordinate - x */
	int			y;		/* GIN cursor coordinate - y */
	Register unsigned char	*repp;		/* pointer into report buffer */
	unsigned	  char	repbuf[8];	/* report buffer */

	repp = &repbuf[0];
	*repp++ = c;
	v_pdraw(tsp->t_wn);
	pc_to_lc(tsp, &x, &y);
	TK.tk_stat &= ~(TS_GINM | TS_VECTM | TS_MARKM);
	v_scon();		/* make sure cursor on */
	tekofhc(tsp);		/* remove hair cross */
	if (TK.tk_stat & TS_PANEL) {

		/*
		 * A panel is being defined.
		 */
		tekpnlpnt(tsp, x, y);
	}
	else {
		lc_to_pc(tsp, x, y);
	}

	/*
	 * Construct the report sequence.
	 */
	x /= 4;
	y /= 4;
	*repp++ = ((x >> 5) & FIVEBITS) + ' ';
	*repp++ = (x & FIVEBITS) + ' ';
	*repp++ = ((y >> 5) & FIVEBITS) + ' ';
	*repp++ = (y & FIVEBITS) + ' ';
	if (TK.tk_leol > 0) {
		*repp++ = TK.tk_eol[0];
		if (TK.tk_leol > 1) {
			*repp++ = TK.tk_eol[1];
		}
	}

	/*
	 * Put the report sequence on the raw input buffer.
	 */
	tekreport(tsp, &repbuf[0], repp - &repbuf[0]);
	v_edraw();

	return;
}	/* end of tekginky() */

#undef TK



/*
 * Convert a logical coordinate to a pixel coordinate, then save both the
 * logical and the pixel coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

lc_to_pc(tsp, x, y)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			x;	/* x logical coordinate */
int			y;	/* y logical coordinate */
{
	Register long	cnv;	/* used to convert to pixel coordinate */

	TK.tk_cur.p_x = x;
	TK.tk_cur.p_y = y;
	cnv = (x - TK.tk_worg.p_x) * TK.tk_vm1sz.s_x + (unsigned)TK.tk_wm1sz.s_x / 2;
	TK.tk_pxcur.p_x = cnv / TK.tk_wm1sz.s_x;
	cnv = (y - TK.tk_worg.p_y) * TK.tk_vm1sz.s_y + (unsigned)TK.tk_wm1sz.s_y / 2;
	TK.tk_pxcur.p_y = cnv / TK.tk_wm1sz.s_y;

	return;
}	/* end of lc_to_pc() */

#undef TK



/*
 * Read the mouse position and then convert it to a logical coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

pc_to_lc(tsp, xp, yp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	*xp;	/* where to put x coordinate */
Register	int	*yp;	/* where to put y coordinate */
{
	Register long	cnv;	/* used to convert to logical coordinate */

	v_gmouse(xp, yp);
	cnv = *xp;
	cnv *= TK.tk_wm1sz.s_x;
	cnv += (unsigned)TK.tk_vm1sz.s_x / 2;
	cnv /= TK.tk_vm1sz.s_x;
	cnv += TK.tk_worg.p_x;
	if (cnv >= 4096) {
		cnv = 4096 - 1;
	}
	*xp = cnv;
	cnv = *yp;
	cnv *= TK.tk_wm1sz.s_y;
	cnv += (unsigned)TK.tk_vm1sz.s_y / 2;
	cnv /= TK.tk_vm1sz.s_y;
	cnv += TK.tk_worg.p_y;
	if (cnv >= 4096) {
		cnv = 4096 - 1;
	}
	*yp = cnv;

	return;
}	/* end of pc_to_lc() */

#undef TK



/*
 * This function converts a binary integer to the format used when sending
 * integer reports to the host. Note that this function is only capable of
 * converting positive values.
 */

char *
tekintrep(val, cp)
Register int	val;	/* value to convert */
Register char	*cp;	/* where to put the result */
{
	*cp = ((val >> 10) & SIXBITS) + ' ';
	*(cp + 1) = ((val >> 4) & SIXBITS) + ' ';
	*(cp + 2) = (val & FOURBITS) + '0';

	return(cp + 3);
}	/* end of tekintrep() */



/*
 * This function converts an XY-coordinate to the format used when sending
 * coordinate reports to the host.
 */

char *
tekcrdrep(x, y, cp)
Register int	x;	/* x coordinate */
Register int	y;	/* y coordinate */
Register char	*cp;	/* where to put the XY-coordinate */
{
	*cp = ((y >> 7) & FIVEBITS) + ' ';
	*(cp + 1) = ((x & TWOBITS) | ((y & TWOBITS) << 2)) + ' ';
	*(cp + 2) = ((y >> 2) & FIVEBITS) + ' ';
	*(cp + 3) = ((x >> 7) & FIVEBITS) + ' ';
	*(cp + 4) = ((x >> 2) & FIVEBITS) + ' ';

	return(cp + 5);
}	/* end of tekcrdrep() */



/*
 * This function is called when a report sequence shall be sent.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekreport(tsp, rp, len)
struct	wtermin	*tsp;	/* pointer to window terminal status */
char		*rp;	/* pointer to report */
int		len;	/* length of report */
{
	word	savstat;	/* to save the terminal status flags */
	int	(*savparf)();	/* save of parameter decoding function address */

	/*
	 * Set bypass mode and then send the report.
	 */
	if (TK.tk_bypass != CC_NUL) {
		TK.tk_stat |= TS_BYPM;
	}
	savstat = TK.tk_stat & ~TS_BYPM;
	savparf = TK.tk_parf;
	TK.tk_stat &= ~(TS_ESCM | TS_2ESCM);
	TK.tk_parf = NULL;
	v_edraw();
	ts_putchrs(tsp, rp, len);
	v_pdraw(tsp->t_wn);
	TK.tk_parf = savparf;
	TK.tk_stat &= TS_BYPM;
	TK.tk_stat |= savstat;

	return;
}	/* end tekreport() */

#undef TK



/*
 * Define or delete one or all volatile or both the volatile and nonvolatile
 * macros.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekmacro(tsp, mtype)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	mtype;	/* macro type (MR_MACRO or MR_NMACRO) */
{
	Register int	mn;	/* macro number */
	Register int	len;	/* length of macro */
	Register int	*ip;	/* pointer to integer array */
	Register int	*ip1;	/* used to check integer array */
	Register char	*p;	/* pointer to macro definitions */
	byte		*mfp;	/* pointer to macro defined flags */
	Register int	cnt;	/* temporary counter */

	/*
	 * Do not allow macro definitions if a macro is being expanded.
	 * How does the Tektronix 4105 handle this?
	 */
	if (TK.tk_mnd == 0) {
		mn = TK.tk_val[0];
		len = TK.tk_alen[0];

		/*
		 * Check that the macro parameters are OK.
		 */
		if (mn < -230 || mn > 32767) {

			/*
			 * Invalid macro number.
			 */
			teke112(tsp);
			goto error;
		}
		if (len < 0 || len > 65535) {

			/*
			 * Invalid array count.
			 */
			teke212(tsp);
			goto error;
		}

		/*
		 * Compute a pointer to the collected integer array.
		 */
		if (len > 0) {
			if (len <= MAXIALEN) {
				ip = &TK.tk_p.tk_arr[0].tk_int[0];
			}
			else if ((ip = (int *)m_find(MR_ARRAY, tsp->t_wn)) != NULL) {
				ip++;
			}
			else {

				/*
				 * Insufficient memory to define macro.
				 */
				tekerror(tsp, 2, 2, 3);
				goto error;
			}

			/*
			 * Check that the array contain legal values.
			 */
			cnt = len;
			ip1 = ip;
			do {
				if (*ip1 < 0 || *ip1 > 127) {
					teke212(tsp);
					goto error;
				}
				ip1++;
			} while (--cnt > 0);
		}

		if (mn == -1) {

			/*
			 * All macros shall be deleted.
			 */
			m_free(mtype, tsp->t_wn);
			if (mtype == MR_NMACRO) {

				/*
				 * Also delete the volatile macros.
				 */
				m_free(MR_MACRO, tsp->t_wn);
			}

			/*
			 * Clear all key macro defined flags.
			 */
			cnt = KMACMAX - KMACMIN + 1;
			mfp = &TK.tk_kmac[0];
			do {
				*mfp++ = 0;
			} while (--cnt > 0);

			/*
			 * Clear all mouse button macro defined flags.
			 */
			cnt = 3 * 8;
			mfp = &TK.tk_mmac[0];
			do {
				*mfp++ = 0;
			} while (--cnt > 0);
		}
		else {
			mfp = NULL;
			if (mn >= KMACMIN && mn <= KMACMAX) {
				mfp = &TK.tk_kmac[mn-KMACMIN];
			}
			else if (mn >= -178 && mn <= -155) {
				mfp = &TK.tk_mmac[mn+178];
			}

			/*
			 * Try to find the old macro with the same number, and
			 * if found delete it.
			 */
			p = m_find(mtype, tsp->t_wn);
			while (p != NULL) {
				if (*((int *)p) == mn) {
					m_free1(p);
					if (mfp != NULL) {
						*mfp &= ~KM_MACRO;
					}
					break;
				}
				p = m_fnext(p);
			}
			if (mtype == MR_NMACRO) {
				p = m_find(MR_MACRO, tsp->t_wn);
				while (p != NULL) {
					if (*((int *)p) == mn) {
						m_free1(p);
						if (mfp != NULL) {
							*mfp = 0;
						}
						break;
					}
					p = m_fnext(p);
				}
			}

			/*
			 * Allocate space to hold the new macro.
			 */
			if (len > 0) {
				if ((p = m_alloc((long)(len + 2 * sizeof(int)), mtype, tsp->t_wn)) == NULL) {

					/*
					 * Insufficient memory to define macro.
					 */
					tekerror(tsp, 2, 2, 3);
				}
				else {
					*((int *)p) = mn;	/* save macro number */
					p += sizeof(int);
					*((int *)p) = len;	/* save macro length */
					p += sizeof(int);
					do {
						*p++ = *ip++;
					} while (--len > 0);
					if (mfp != NULL) {
						if (mtype == MR_MACRO) {
							*mfp |= KM_MACRO;
						}
						else {
							*mfp |= KM_NMACRO;
						}
					}
				}
			}
		}
	}

error:
	m_free(MR_ARRAY, tsp->t_wn);		/* release the collected array */
	return;
}	/* end of tekmacro() */

#undef TK



/*
 * This function is called when key expansion is enabled and we have received
 * something from the keyboard.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekkyexp(tsp, cp, len)
Register struct	  wtermin *tsp;	/* pointer to terminal window status */
Register unsigned char	  *cp;	/* characters received from keyboard */
Register	  int	  len;	/* number of characters received */
{
	Register unsigned char	*cpsav;	/* save of 'cp' */
	Register	  int	tmp;	/* various uses */

	cpsav = cp;
	for ( ; ; ) {
		if (len <= 0 || (*cp >= KMACMIN && *cp <= KMACMAX && (tmp = TK.tk_kmac[*cp-KMACMIN]) != 0)) {

			/*
			 * Write the string collected so far.
			 */
			if (cp > cpsav) {
				if (TK.tk_stat & TS_GINM) {
					tekginky(tsp, *cpsav++);
				}
				if (cp > cpsav) {
					ts_putchrs(tsp, cpsav, cp - cpsav);
				}
			}
			if (len <= 0) {
				break;		/* no more characters */
			}

			/*
			 * Expand the macro.
			 */
			tekmkexp(tsp, (int)*cp, tmp);
			cpsav = cp + 1;
		}
		cp++;
		len--;
	}

	return;
}	/* end of tekkyexp() */

#undef TK



/*
 * This function is called when a key or mouse button macro shall be
 * expanded.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekmkexp(tsp, mn, flags)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			mn;	/* macro number */
int			flags;	/* volatile/non-volatile macro flags */
{
	Register int	tmp;	/* temporary */
	Register int	mlen;	/* macro length */
	Register char	*p;	/* pointer to macro */
	Register char	*p2;	/* save of 'p' */
	Register char	*psav;	/* save of pointer to macro length */

	/*
	 * Find the macro definition.
	 */
	if (flags & KM_MACRO) {
		tmp = MR_MACRO;
	}
	else {
		tmp = MR_NMACRO;
	}
	p = m_find(tmp, tsp->t_wn);
	while (*((int *)p) != mn) {
		p = m_fnext(p);
	}
	p += sizeof(int);
	mlen = *((int *)p);		/* get macro length */
	*((int *)p) = -*((int *)p);	/* mark macro as expanded */
	TK.tk_mnd++;			/* adjust macro nesting depth */
	psav = p;			/* save pointer to macro length */
	p += sizeof(int);
	if (TK.tk_stat & TS_GINM) {
		tekginky(tsp, *((unsigned char *)p));
		p++;
		mlen--;
	}
	p2 = p;
	for ( ; ; ) {
		if (mlen <= 0 || *p == TK.tk_kxch) {

			/*
			 * Write the characters collected so far.
			 */
			if ((tmp = p - p2) > 0) {
				if ((TK.tk_stat & TS_KYEXE) == 0) {
					ts_putchrs(tsp, (unsigned char *)p2, tmp);
				}
				else {

					/*
					 * The characters shall be processed
					 * locally.
					 */
					TK.tk_stat |= TS_LOCAL;
					v_pdraw(tsp->t_wn);
					tek_out(tsp, (unsigned char *)p2, tmp);
					v_edraw();
					TK.tk_stat &= ~TS_LOCAL;
				}
			}
			if (mlen <= 0) {
				break;	/* end of macro */
			}
			p2 = p + 1;
			TK.tk_stat ^= TS_KYEXE;
		}
		p++;
		mlen--;
	}
	TK.tk_mnd--;
	*((int *)psav) = -*((int *)psav);

	return;
}	/* end of tekmkexp() */

#undef TK



/*
 * Different line styles used by the tekline() and tekpolyl() functions.
 */

static	const	word	linstyl[] = {
	0xffff,
	0x3333,
	0x33ff,
	0x3f3f,
	0x0fff,
	0xff55,
	0xff99,
	0x00ff
};



/*
 * Draw a line between the specified (pixel) points using the current line
 * style and line index.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekline(tsp, x1, y1, x2, y2)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			x1;	/* x coordinate of start point */
int			y1;	/* y coordinate of start point */
int			x2;	/* x coordinate of end point */
int			y2;	/* y coordinate of end point */
{
	Register int	tmp;	/* temporary */

	if (TK.tk_gstat != TG_LINE) {
		TK.tk_gstat = TG_LINE;
		tmp = WD_C01;
		if (TK.tk_flgs & TK_LOSTRK) {
			tmp = WD_C1;
		}
		v_pattern(0, 1, &linstyl[TK.tk_lstyle]);
		v_sparea(0, 0, WD_XPSIZ - 1, 0);
		v_scolrs(TK.tk_dgind, TK.tk_lind);
		v_smodes(WD_ORPL, tmp);
		if (TK.tk_bpmod != TG_BPGA) {
			v_bplanes(GAMASK);
			TK.tk_bpmod = TG_BPGA;
		}
	}
	v_line(x1, y1, x2, y2);

	return;
}	/* end of tekline() */

#undef TK



/*
 * Draw a polyline using the current line style and line index.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekpolyl(tsp, pcnt, pntp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			pcnt;	/* number of points in polyline */
pix_d			*pntp;	/* pointer to polyline point coordinates */
{
	Register int	tmp;	/* temporary */

	if (TK.tk_gstat != TG_LINE) {
		TK.tk_gstat = TG_LINE;
		tmp = WD_C01;
		if (TK.tk_flgs & TK_LOSTRK) {
			tmp = WD_C1;
		}
		v_pattern(0, 1, &linstyl[TK.tk_lstyle]);
		v_sparea(0, 0, WD_XPSIZ - 1, 0);
		v_scolrs(TK.tk_dgind, TK.tk_lind);
		v_smodes(WD_ORPL, tmp);
		if (TK.tk_bpmod != TG_BPGA) {
			v_bplanes(GAMASK);
			TK.tk_bpmod = TG_BPGA;
		}
	}
	v_polyl(pcnt, pntp);

	return;
}	/* end of tekpolyl() */

#undef TK



/*
 * Draw a marker at the specified position. Then update the current position.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekmark(tsp, x, y)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			x;	/* x coordinate of new position */
int			y;	/* y coordinate of new position */
{
	Register	int	px;		/* x pixel coordinate */
	Register	int	py;		/* y pixel coordinate */
	static	 const	word	markm = ~0;	/* used to set up pattern RAM */

	lc_to_pc(tsp, x, y);
	px = TK.tk_pxcur.p_x;
	py = TK.tk_pxcur.p_y;

	/*
	 * Set up pattern RAM and color.
	 */
	if (TK.tk_gstat != TG_MARK) {
		TK.tk_gstat = TG_MARK;
		v_pattern(0, 1, &markm);
		v_sparea(0, 0, WD_XPSIZ - 1, 0);
		v_sfcolr(TK.tk_lind);
		v_smodes(WD_ORPL, WD_C01);
		if (TK.tk_bpmod != TG_BPGA) {
			v_bplanes(GAMASK);
			TK.tk_bpmod = TG_BPGA;
		}
	}

	/*
	 * Draw an appropriate mark depending on the current marker type.
	 */
	switch (TK.tk_mtyp) {

	case 0:
		v_dot(px, py);
		break;

	case 1:
		v_line(px - 2, py, px + 2, py);
		v_line(px, py - 2, px, py + 2);
		break;

	case 2:
		v_line(px - 3, py, px + 3, py);
		v_line(px, py - 3, px, py + 3);
		break;

	case 3:
		v_line(px, py - 3, px, py + 3);
		v_line(px - 2, py - 2, px + 2, py + 2);
		v_line(px + 2, py - 2, px - 2, py + 2);
		break;

	case 4:
		v_circ(px, py, 3);
		break;

	case 5:
		v_line(px - 3, py - 3, px + 3, py + 3);
		v_line(px + 3, py - 3, px - 3, py + 3);
		break;

	case 8:
		v_dot(px, py);

	case 6:
		v_rect(px - 2, py - 2, px + 2, py + 2);
		break;

	case 10:
		v_rect(px - 2, py - 2, px + 2, py + 2);

	case 9:
		v_dot(px, py);

	case 7:
		v_line(px - 2, py, px, py + 2);
		v_line(px, py + 2, px + 2, py);
		v_line(px + 2, py, px, py - 2);
		v_line(px, py - 2, px - 2, py);
		break;
	}

	return;
}	/* end of tekmark() */

#undef TK



/*
 * Create a Dialog Area buffer of the default size and clear the contents of
 * it.
 * If there was no buffer previously and we fail to allocate memory, ERROR is
 * returned, otherwise OK.
 * This function also resets the number of lines in the buffer and the color
 * indices for the Dialog Area buffer to the default values.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tekdalloc(lu, tsp)
Register	int	lu;	/* logical unit number of window */
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register char	*oldp;		/* pointer to old buffer */
	Register int	*ip;		/* pointer to index array */
	Register int	cnt;		/* counter */
	Register int	index;		/* used to create the index array */

	oldp = m_find(MR_DIALG, lu);
	if (oldp != NULL && TK.tk_dblin == 49) {

		/*
		 * Keep the old buffer, it is of the default size.
		 */
		ip = (int *)oldp;
	}
	else {
		if ((ip = (int *)m_alloc((long)(49 * (DL_COLS * sizeof(struct dialgst) + sizeof(int))),
		     MR_DIALG, lu)) != NULL) {
			TK.tk_dblin = 49;
			if (oldp != NULL) {
				m_free1(oldp);	/* free the old buffer */
			}
		}
		else if (oldp == NULL) {
			return(ERROR);
		}
		else {
			ip = (int *)oldp;	/* we have to use the old buffer */
		}
	}

	/*
	 * Set up the line index array and clear the Dialog Area buffer.
	 */
	cnt = TK.tk_dblin;
	index = cnt * sizeof(int);
	do {
		*ip++ = index;
		index += DL_COLS * sizeof(struct dialgst);
	} while (--cnt > 0);

	/*
	 * Set up the default color indices and clear the buffer.
	 */
	TK.tk_dind.tk_cf = 1;
	TK.tk_dind.tk_cb = 0;
	TK.tk_dind.tk_db = 0;
	tekdbclr(lu, tsp, 0);

	return(OK);
}	/* end tekdalloc() */

#undef TK



/*
 * This function clears the Dialog Area buffer using the current dialog
 * background color from and including the specified row.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekdbclr(lu, tsp, row)
int		lu;	/* logical unit number for the window */
struct wtermin	*tsp;	/* pointer to terminal window status */
int		row;	/* first row to clear */
{
	Register 	int	*ip;	/* pointer into line index array */
	Register	char	*p;	/* pointer to line index base */
	Register struct	dialgst	*cp;	/* pointer the contents data */
	Register	int	cnt;	/* counter */
	Register	int	cnt1;	/* counter */

	p = m_find(MR_DIALG, lu);
	ip = (int *)p + row;
	cnt = TK.tk_dblin - row;
	do {
		cp = (struct dialgst *)(p + *ip++);
		cnt1 = DL_COLS;
		do {
			cp->dg_code = DL_BG;
			(cp++)->dg_bcol = TK.tk_dind.tk_db;
		} while (--cnt1 > 0);
	} while (--cnt > 0);

	return;
}	/* end of tekdbclr() */

#undef TK



/*
 * This function adjusts the size of the Dialog buffer and the number of lines
 * visible in the Dialog Area.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekdiasz(tsp, bsz, lsz)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register	int	bsz;	/* Dialog buffer size */
Register	int	lsz;	/* number of lines in Dialog Area */
{
	Register	int	tmp;	/* various uses */
	Register	int	cnt1;	/* counter */
	Register	int	cnt2;	/* counter */
	Register	int	d1lin;	/* new first visible row */
	int			ycur;	/* new y alpha cursor position */
	int			*oldp;	/* pointer to old Dialog buffer */
	int			*newp;	/* pointer to new Dialog buffer */
	Register struct	dialgst	*cp1;	/* pointer into old Dialog buffer */
	Register struct	dialgst	*cp2;	/* pointer into new Dialog buffer */
	Register	int	*ip;	/* pointer into line indices array */

	if (lsz > TK.tk_dblin) {
		bsz = lsz;	/* we must increase the Dialog buffer */
	}
	else if (bsz < TK.tk_dvlin) {
		lsz = bsz;	/* we must decrease number of visible lines */
	}

	ycur = TK.tk_dcur.p_y;
	if (TK.tk_dblin != bsz) {

		/*
		 * Adjust the size of the Dialog buffer.
		 */
		tmp = tsp->t_lu;
		oldp = (int *)m_find(MR_DIALG, tmp);
		if ((newp = (int *)m_alloc((long)(DL_COLS * (bsz * sizeof(struct dialgst) + sizeof(int))),
		     MR_DIALG, tmp)) == NULL) {

			/*
			 * Not enough memory.
			 */
			tekerror(tsp, 0, 2, 3);
			return;
		}

		/*
		 * Initialize the line indices array.
		 */
		cnt1 = bsz;
		tmp = cnt1 * sizeof(int);
		ip = newp;
		do {
			*ip++ = tmp;
			tmp += DL_COLS * sizeof(struct dialgst);
		} while (--cnt1 > 0);

		/*
		 * Copy the contents of the old Dialog buffer to the new
		 * buffer.
		 */
		cp2 = (struct dialgst *)ip;
		if ((tmp = bsz - TK.tk_dblin) > 0) {

			/*
			 * The new buffer is bigger.
			 */
			ip = oldp;
			cnt1 = TK.tk_dblin;
		}
		else if ((tmp = bsz - TK.tk_dcur.p_y - 1) >= 0) {

			/*
			 * The text in the old Dialog buffer fits in the new
			 * buffer.
			 */
			ip = oldp;
			cnt1 = bsz;
			tmp = 0;
		}
		else {

			/*
			 * Just copy the last part of the old Dialog buffer.
			 */
			ip = oldp - tmp;
			cnt1 = bsz;
			ycur = bsz - 1;		/* put cursor at last row */
			tmp = 0;
		}
		do {
			cp1 = (struct dialgst *)((char *)oldp + *ip++);
			cnt2 = DL_COLS;
			do {
				cp2->dg_code = cp1->dg_code;
				cp2->dg_attr = cp1->dg_attr;
				cp2->dg_bcol = cp1->dg_bcol;
				(cp2++)->dg_fcol = (cp1++)->dg_fcol;
			} while (--cnt2 > 0);
		} while (--cnt1 > 0);

		/*
		 * If the new buffer is bigger, clear the remaining part.
		 */
		tmp *= DL_COLS;
		while (--tmp >= 0) {
			cp2->dg_code = DL_BG;
			(cp2++)->dg_bcol = TK.tk_dind.tk_db;
		}

		/*
		 * Free the old Dialog buffer.
		 */
		m_free1((char *)oldp);
	}

	/*
	 * Compute the first visible row. If possible let the physical cursor
	 * position remain the same.
	 */
	d1lin = (TK.tk_dvlin - 1 - TK.tk_dcur.p_y + TK.tk_d1lin) - lsz + 1 + ycur;
	if (d1lin > ycur) {
		d1lin = ycur;
	}
	else if (d1lin < (tmp = ycur - lsz + 1)) {
		d1lin = tmp;
	}
	if (d1lin < 0) {
		d1lin = 0;
	}
	else if (d1lin > (tmp = bsz - lsz)) {
		d1lin = tmp;
	}

	/*
	 * Fix the Dialog Area. First scroll the part of the old Dialog Area
	 * which still is visible in the new one to the correct position.
	 */
	cnt1 = TK.tk_dvlin;
	if (cnt1 < lsz) {
		cnt1 = lsz;
	}
	cnt2 = (lsz - ycur + d1lin) - (TK.tk_dvlin - TK.tk_dcur.p_y + TK.tk_d1lin);
	if (TK.tk_bpmod != TG_BPDA) {
		v_bplanes(DAMASK);
		TK.tk_bpmod = TG_BPDA;
	}
	TK.tk_gstat = TG_NOTSU;
	if (cnt2 != 0) {

		/*
		 * We have to scroll.
		 */
		if ((tmp = TK.tk_dind.tk_db) != 0) {
			tmp = DIALGC(tmp);
		}
		v_sbcolr(tmp);
		v_scroll(0, cnt1 * tsp->t_font.f_bsiz.s_y - 1, cnt2 * tsp->t_font.f_bsiz.s_y);
	}

	/*
	 * Clear the part which does not any longer belong to the Dialog Area.
	 */
	tmp = lsz * tsp->t_font.f_bsiz.s_y;
	if (tmp < tsp->t_virt.s_y) {
		v_sbcolr(0);
		v_clear(0, tsp->t_virt.s_x - 1, tmp, tsp->t_virt.s_y - 1);
	}

	/*
	 * If new text has become visible in the Dialog Area, rewrite that
	 * part.
	 */
	if (d1lin < TK.tk_d1lin) {
		tekrdia(tsp, d1lin, TK.tk_d1lin, lsz - 1);
	}

	/*
	 * Finally save the new parameters for the Dialog buffer.
	 */
	TK.tk_dblin = bsz;
	TK.tk_dvlin = lsz;
	TK.tk_d1lin = d1lin;
	TK.tk_dcur.p_y = ycur;

	return;
}	/* end of tekdiasz() */

#undef TK



/*
 * This function is used by tekdiasz() to rewrite a part of the Dialog Area
 * which became visible when the size of the Dialog Area was changed.
 * This function supposes that the WDI has been set up for drawing in the
 * Dialog Area bitplanes.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static
tekrdia(tsp, first, last, up)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			first;	/* first row in Dialog buffer to rewrite */
int			last;	/* last row in Dialog buffer to rewrite */
Register	int	up;	/* number of the row where to start writing */
{
	int			  *ip;		/* pointer to line indices array */
	Register struct	  dialgst *dsp;		/* pointer into dialog buffer */
	Register struct	  dialgst *dsp1;	/* pointer into dialog buffer */
	Register unsigned char	  *cp;		/* used to construct string to rewrite */
	Register	  int	  tmp;		/* temporary */
	Register	  int	  x;		/* x coordinate of text to write */
	Register	  int	  cols;		/* number of columns in one line */
	Register	  col_t	  bcol;		/* background color */
	Register	  col_t	  fcol;		/* foreground color */
	int			  colmod;	/* color mode */
	int			  flag;		/* underscore attribute present flag */
	unsigned	  char	  buf[DL_COLS];	/* to hold string to rewrite */

	ip = (int *)m_find(MR_DIALG, tsp->t_lu);
	up *= tsp->t_font.f_bsiz.s_y;
	v_srot(0);
	v_sgincr(tsp->t_font.f_bsiz.s_x, 0);
	while (first <= last) {

		/*
		 * Rewrite one line.
		 */
		flag = NO;
		cols = TK.tk_dacols;
		dsp = dsp1 = (struct dialgst *)((char *)ip + *(ip + first));
		x = 0;
		while (cols > 0) {
			if (dsp1->dg_code == DL_BG) {

				/*
				 * We mast clear using the Dialog background
				 * color used when this area was cleared.
				 */
				tmp = x;
				bcol = dsp1->dg_bcol;
				while (cols > 0 && dsp1->dg_code == DL_BG && dsp1->dg_bcol == bcol) {
					tmp += tsp->t_font.f_bsiz.s_x;
					cols--;
					dsp1++;
				}
				if (bcol != 0) {
					bcol = DIALGC(bcol);
				}
				v_sbcolr(bcol);
				v_clear(x, tmp - 1, up, up + tsp->t_font.f_bsiz.s_y - 1);
				x = tmp;
			}
			else {

				/*
				 * Rewrite text.
				 */
				bcol = dsp1->dg_bcol;
				fcol = dsp1->dg_fcol;
				cp = &buf[0];
				tmp = x;
				while (cols > 0 && dsp1->dg_code != DL_BG &&
				       dsp1->dg_bcol == bcol && dsp1->dg_fcol == fcol) {
					cols--;
					*cp++ = dsp1->dg_code;
					if (dsp1->dg_attr & DL_USCORE) {
						flag = YES;
					}
					tmp += tsp->t_font.f_bsiz.s_x;
					dsp1++;
				}

				/*
				 * If the Dialog Area character background
				 * index is zero, the character background
				 * shall be transparent. To make this work,
				 * first clear the area which the characters
				 * will occupy and then if the background
				 * index is zero, write only the foreground
				 * color part of the characters.
				 */
				v_sbcolr(0);
				v_clear(x, tmp - 1, up, up + tsp->t_font.f_bsiz.s_y - 1);
				colmod = WD_C01;
				if (bcol == 0) {
					colmod = WD_C1;
				}
				v_mvscur(x, up);
				v_symcol(DIALGC(bcol), DIALGC(fcol));
				v_smodes(WD_OOR, colmod);
				v_swrit(&buf[0], cp - &buf[0]);
				x = tmp;
			}
		}
		if (flag != NO) {

			/*
			 * There were some underscores on this line.
			 */
			x = 0;
			cols = TK.tk_dacols;
			while (cols > 0) {
				while (cols > 0 &&
				       (dsp->dg_code == DL_BG || (dsp->dg_attr & DL_USCORE) == 0)) {
					cols--;
					dsp++;
					x += tsp->t_font.f_bsiz.s_x;
				}
				if (cols > 0) {
					fcol = dsp->dg_fcol;
					cp = &buf[0];
					tmp = x;
					while (cols > 0 && dsp->dg_code != DL_BG && fcol == dsp->dg_fcol &&
					       (dsp->dg_attr & DL_USCORE)) {
						*cp++ = '_';
						cols--;
						tmp += tsp->t_font.f_bsiz.s_x;
					}
					v_mvscur(x, up);
					v_sfcolr(DIALGC(fcol));
					v_smodes(WD_ORPL, WD_C1);
					v_swrit(&buf[0], cp - &buf[0]);
					x = tmp;
				}
			}
		}

		/*
		 * The next line.
		 */
		up -= tsp->t_font.f_bsiz.s_y;
		first++;
	}

	return;
}	/* end of tekrdia() */

#undef TK



/*
 * Write text in the Dialog Area.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekdatxt(tsp, cp, len)
Register struct	  wtermin *tsp;		/* pointer to terminal window status */
Register unsigned char	  *cp;		/* pointer to characters to write */
Register	  int	  len;		/* length of character string */
{
	Register unsigned char	  *cp1;		/* pointer to characters to write */
	Register struct	  dialgst *dsp;		/* pointer into Dialog Area buffer */
	int			  *ip;		/* pointer to start of Dialog buffer index array */
	Register	  int	  len1;		/* length of character string */
	Register	  int	  x;		/* lower left corner of area */
	Register	  int	  y;		/* to write characters to */
	Register	  int	  x1;		/* right side of character area */
	Register	  int	  flag;		/* flag */

	/*
	 * Save the characters in the Dialog buffer.
	 */
	ip = (int *)m_find(MR_DIALG, tsp->t_lu);
	dsp = (struct dialgst *)((char *)ip + *(ip + TK.tk_dcur.p_y)) + TK.tk_dcur.p_x;
	cp1 = cp;
	len1 = len;
	do {
		if ((TK.tk_flgs & TK_DAWM) && dsp->dg_code != DL_BG && (*cp1 == ' ' || *cp1 == '_')) {
			if (*cp1 == '_') {
				dsp->dg_attr = DL_USCORE;
			}
		}
		else {
			dsp->dg_code = *cp1;
			dsp->dg_attr = 0;
			dsp->dg_bcol = TK.tk_dind.tk_cb;
			dsp->dg_fcol = TK.tk_dind.tk_cf;
		}
		cp1++;
		dsp++;
	} while (--len1 > 0);

	/*
	 * Now write the text into the video memory. First compute the lower
	 * left corner of the first character.
	 */
	x = TK.tk_dcur.p_x * tsp->t_font.f_bsiz.s_x;
	y = (TK.tk_dvlin - 1 - (TK.tk_dcur.p_y - TK.tk_d1lin)) * tsp->t_font.f_bsiz.s_y;
	if (TK.tk_bpmod != TG_BPDA) {
		v_bplanes(DAMASK);
		TK.tk_bpmod = TG_BPDA;
	}
	TK.tk_gstat = TG_NOTSU;
	v_srot(0);
	v_sgincr(tsp->t_font.f_bsiz.s_x, 0);
	while (len > 0) {
		if ((TK.tk_flgs & TK_DAWM) == 0) {

			/*
			 * Space and underscore replaces.
			 */
			len1 = len;
			flag = NO;
		}
		else if (*cp != ' ' && *cp != '_') {

			/*
			 * Find out how many non-overstriking characters.
			 */
			cp1 = cp;
			len1 = 0;
			x1 = len;
			while (x1 > 0 && *cp1 != ' ' && *cp1 != '_') {
				len1++;
				cp1++;
				x1--;
			}
			flag = NO;
		}
		else {

			/*
			 * Find out how many overstriking characters.
			 */
			cp1 = cp;
			len1 = 0;
			x1 = len;
			while (x1 > 0 && (*cp1 == ' ' || *cp1 == ' ')) {
				len1++;
				cp1++;
				x1--;
			}
			flag = YES;
		}
		x1 = x + len1 * tsp->t_font.f_bsiz.s_x;
		if (flag == NO) {

			/*
			 * If the Dialog Area background index is zero, the
			 * character background shall be transparent. To make
			 * this work first clear the area which the characters
			 * will occupy and then write the text using OR mode.
			 */
			v_sbcolr(0);
			v_clear(x, x1 - 1, y, y + tsp->t_font.f_bsiz.s_y - 1);
		}
		if (flag != NO || TK.tk_dind.tk_cb == 0) {
			flag = WD_C1;
		}
		else {
			flag = WD_C01;
		}
		v_mvscur(x, y);
		v_symcol(DIALGC(TK.tk_dind.tk_cb), DIALGC(TK.tk_dind.tk_cf));
		v_smodes(WD_OOR, flag);
		v_swrit(cp, len1);
		cp += len1;
		len -= len1;
		x = x1;
	}

	return;
}	/* end of tekdatxt() */

#undef TK



/*
 * This function checks that the alpha cursor is inside the Dialog Area and if
 * not scrolls the contents in the window one character row.
 * It also checks if the alpha cursor has come beyond the end of the Dialog
 * buffer and if so the Dialog buffer is scrolled.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekckscroll(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	int	cnt;	/* counter */
	Register	int	ilr;	/* index to new last row */
	Register struct	dialgst	*dsp;	/* pointer into Dialog buffer */
	Register	int	*ip;	/* pointer to line indices array */
	Register	int	*ip1;	/* pointer to line indices array */

	if (TK.tk_dvlin - (TK.tk_dcur.p_y - TK.tk_d1lin) <= 0) {

		/*
		 * Scroll the contents of the Dialog Area in the window.
		 */
		cnt = 0;
		if (TK.tk_dind.tk_db != 0) {
			cnt = DIALGC(TK.tk_dind.tk_db);
		}
		v_sbcolr(cnt);
		if (TK.tk_bpmod != TG_BPDA) {
			v_bplanes(DAMASK);
			TK.tk_bpmod = TG_BPDA;
		}
		TK.tk_gstat = TG_NOTSU;
		v_scroll(0, TK.tk_dvlin * tsp->t_font.f_bsiz.s_y - 1, tsp->t_font.f_bsiz.s_y);

		/*
		 * Now we have moved one row down in the Dialog buffer.
		 */
		TK.tk_d1lin++;

		if (TK.tk_d1lin + TK.tk_dvlin > TK.tk_dblin) {

			/*
			 * We must scroll the contents of the Dialog buffer
			 * but first compensate for the scrolling.
			 */
			TK.tk_d1lin--;
			TK.tk_dcur.p_y--;
			ip1 = ip = (int *)m_find(MR_DIALG, tsp->t_lu);
			ilr = *ip;
			cnt = TK.tk_dblin - 1;
			while (--cnt >= 0) {
				*ip = *(ip + 1);
				ip++;
			}
			*ip = ilr;

			/*
			 * Clear the new last row.
			 */
			dsp = (struct dialgst *)((char *)ip1 + ilr);
			cnt = TK.tk_dacols;
			do {
				dsp->dg_code = DL_BG;
				(dsp++)->dg_bcol = TK.tk_dind.tk_db;
			} while (--cnt > 0);
		}
	}

	return;
}	/* end of tekckscroll() */

#undef TK



/*
 * This function is called when we want to write (bitmapped) text in the
 * graphics area.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tektext(tsp, cp, len)
Register struct	  wtermin *tsp;	/* pointer to window terminal status */
Register unsigned char	  *cp;	/* pointer to text to write */
int			  len;	/* length of text string */
{
	Register long	cnvx;	/* used to convert to logical coordinate */
	Register long	cnvy;	/* used to convert to logical coordinate */
	int		x;	/* used to fetch new symbol cursor position */
	int		y;	/* used to fetch new symbol cursor position */
	Register int	tmp;	/* temporary */

	v_mvscur(TK.tk_pxcur.p_x, TK.tk_pxcur.p_y);
	tmp = WD_C01;
	if (TK.tk_flgs & TK_OSTRIK) {
		tmp = WD_C1;
	}
	v_symcol(TK.tk_tbind, TK.tk_tfind);
	v_smodes(WD_ORPL, tmp);
	if (TK.tk_bpmod != TG_BPGA) {
		v_bplanes(GAMASK);
		TK.tk_bpmod = TG_BPGA;
	}
	TK.tk_gstat = TG_NOTSU;
	v_swrit(cp, len);

	/*
	 * Get the new symbol cursor position and convert it to a logical
	 * coordinate.
	 */
	v_gscur(&x, &y);
	cnvx = x * TK.tk_wm1sz.s_x + TK.tk_vm1sz.s_x / 2;
	cnvx /= TK.tk_vm1sz.s_x;
	cnvx += TK.tk_worg.p_x;
	if (cnvx >= 4096) {
		cnvx = 4096 - 1;
	}
	cnvy = y * TK.tk_wm1sz.s_y + TK.tk_vm1sz.s_y / 2;
	cnvy /= TK.tk_vm1sz.s_y;
	cnvy += TK.tk_worg.p_y;
	if (cnvy >= 4096) {
		cnvy = 4096 - 1;
	}

	lc_to_pc(tsp, (int)cnvx, (int)cnvy);

	return;
}	/* end of tektext() */

#undef TK



/*
 * This function adjusts the symbol increments for Graphic Text when the
 * Character Path, the Graphtext Rotation, or the Graphtext Size has been
 * changed.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekgtinc(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	xinc;	/* computed x increment */
	Register int	yinc;	/* computed y increment */
	Register int	fxsz;	/* font width */
	Register int	fysz;	/* font height */
	Register int	grot;	/* graphic rotation */

	grot = TK.tk_grval;
	fxsz = tsp->t_font.f_bsiz.s_x;
	fysz = tsp->t_font.f_bsiz.s_y;
	xinc = 0;
	yinc = 0;

	/*
	 * First compute the effect of the Character Path and the Graphtext
	 * Rotation.
	 */
	switch (TK.tk_cpath) {

	case 0:			/* right */
		switch (grot) {

		case 0:
			xinc = fxsz;
			break;

		case 90:
			yinc = fxsz;
			break;

		case 180:
			xinc = -fxsz;
			break;

		case 270:
			yinc = -fxsz;
			break;
		}
		break;

	case 1:			/* left */
		switch (grot) {

		case 0:
			xinc = -fxsz;
			break;

		case 90:
			yinc = -fxsz;
			break;

		case 180:
			xinc = fxsz;
			break;

		case 270:
			yinc = fxsz;
			break;
		}
		break;

	case 2:			/* up */
		switch (grot) {

		case 0:
			yinc = fysz;
			break;

		case 90:
			xinc = -fysz;
			break;

		case 180:
			yinc = -fysz;
			break;

		case 270:
			xinc = fysz;
			break;
		}
		break;

	case 3:			/* down */
		switch (grot) {

		case 0:
			yinc = -fysz;
			break;

		case 90:
			xinc = fysz;
			break;

		case 180:
			yinc = fysz;
			break;

		case 270:
			xinc = -fysz;
			break;
		}
		break;
	}

	/*
	 * Add the effect of the Graphtext Size.
	 */
	fxsz = TK.tk_gsiz * tsp->t_virt.s_x + TK.tk_wsiz.s_y / 2;
	fxsz /= TK.tk_wsiz.s_y;
	fxsz += fysz / 2;
	if ((fxsz /= fysz) <= 0) {
		fxsz = 1;
	}
	TK.tk_grinc.s_x = xinc * fxsz;
	TK.tk_grinc.s_y = yinc * fxsz;

	return;
}	/* end of tekgtinc() */

#undef TK



/*
 * Clear the graphic area.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekgrclr(tsp)
Register struct wtermin	*tsp;	/* pointer to terminal window status */
{
	v_sbcolr(TK.tk_wipe);
	if (TK.tk_bpmod != TG_BPGA) {
		v_bplanes(GAMASK);
		TK.tk_bpmod = TG_BPGA;
	}
	TK.tk_gstat = TG_NOTSU;
	v_clrall();

	return;
}	/* end of tekgrclr() */

#undef TK



/*
 * This function is used by the Raster Write command to set one pixel in
 * the pixel viewport and then advance the current pixel beam position.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekrastwr(tsp, col)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register	col_t	col;	/* colour of the pixel */
{
	v_cdot(TK.tk_cpbp.p_x, TK.tk_cpbp.p_y, col);

	/*
	 * Advance the current pixel beam position.
	 */
	if (++(TK.tk_cpbp.p_x) > TK.tk_pvp2.p_x) {
		TK.tk_cpbp.p_x = TK.tk_pvp1.p_x;
		if (--(TK.tk_cpbp.p_y) < TK.tk_pvp1.p_y) {
			TK.tk_cpbp.p_y = TK.tk_pvp2.p_y;
		}
	}

	return;
}	/* end of tekrastwr() */

#undef TK



/*
 * This function is used by the Runlength Write command to set a number of
 * pixels to the specified color (actually one or more lines are drawn).
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekrunlwr(tsp, nop, col)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register	int	nop;	/* number of pixels to draw using the specified color */
col_t			col;	/* color of the pixels */
{
	Register int	nop1;	/* length of one pixel line */

	while (nop > 0) {
		nop1 = TK.tk_pvp2.p_x - TK.tk_cpbp.p_x + 1;
		if (nop1 > nop) {
			nop1 = nop;
		}
		nop -= nop1;
		v_cline(TK.tk_cpbp.p_x, TK.tk_cpbp.p_y, TK.tk_cpbp.p_x + nop1 - 1, TK.tk_cpbp.p_y, col);

		/*
		 * Advance the current pixel beam position.
		 */
		TK.tk_cpbp.p_x += nop1;
		if (TK.tk_cpbp.p_x > TK.tk_pvp2.p_x) {
			TK.tk_cpbp.p_x = TK.tk_pvp1.p_x;
			if (--(TK.tk_cpbp.p_y) < TK.tk_pvp1.p_y) {
				TK.tk_cpbp.p_y = TK.tk_pvp2.p_y;
			}
		}
	}

	return;
}	/* end of tekrunlwr() */

#undef TK



/*
 * This function converts the color coordinates obtained from a "Set Background
 * Color" or a "Set GIN Cursor Color" command to RGB intensities.
 * OK is returned if all the color coordinates are valid, otherwise ERROR.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tekc1col(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	fcc;	/* first color coordinate */
	Register int	scc;	/* second color coordinate */
	Register int	tcc;	/* third color coordinate */

	fcc = TK.tk_val[0];
	scc = TK.tk_val[1];
	tcc = TK.tk_val[2];

	/*
	 * At the moment blinking colors are converted to non-blinking.
	 */
	if (tcc >= 1000) {
		tcc -= 1000;
	}

	/*
	 * Check for valid values and convert to RGB intensities.
	 */
	switch (TK.tk_csm) {

	case 1:			/* RGB */
		if (fcc < 0 || fcc > 100) {
			goto error1;
		}
		if (scc < 0 || scc > 100) {
			goto error2;
		}
		if (tcc < 0 || tcc > 100) {
			goto error3;
		}
		rgbtorgb(fcc, scc, tcc, &TK.tk_val[0], &TK.tk_val[1], &TK.tk_val[2]);
		break;

	case 2:			/* CMY */
		if (fcc < 0 || fcc > 100) {
			goto error1;
		}
		if (scc < 0 || scc > 100) {
			goto error2;
		}
		if (tcc < 0 || tcc > 100) {
			goto error3;
		}
		cmytorgb(fcc, scc, tcc, &TK.tk_val[0], &TK.tk_val[1], &TK.tk_val[2]);
		break;

	case 3:			/* HLS */
		if (fcc < -32768 || fcc > 32767) {
			goto error1;
		}
		if (scc < 0 || scc > 100) {
			goto error2;
		}
		if (tcc < 0 || tcc > 100) {
			goto error3;
		}
		hlstorgb(fcc, scc, tcc, &TK.tk_val[0], &TK.tk_val[1], &TK.tk_val[2]);
		break;
	}

	return(OK);

error1:
	teke112(tsp);
	return(ERROR);

error2:
	teke212(tsp);
	return(ERROR);

error3:
	teke312(tsp);
	return(ERROR);
}	/* end of tekc1col() */

#undef TK



/*
 * This function converts a color in the HLS system to a color in the RGB
 * system.
 */

hlstorgb(hue, light, sat, redp, grnp, blup)
int	hue;		/* hue - H */
int	light;		/* lightness - L */
int	sat;		/* saturation - S */
int	*redp;		/* where to put the red intensity */
int	*grnp;		/* where to put the green intensity */
int	*blup;		/* where to put the blue intensity */
{
	Register int	red;	/* red intensity */
	Register int	grn;	/* green intensity */
	Register int	blu;	/* blue intensity */
	Register int	tmp;	/* various uses */
	Register int	tmp1;	/* temporary */
	Register int	tmp2;	/* temporary */

	/*
	 * Compute the red, green, and blue intensities from the hue value.
	 */
	tmp = hue;
	tmp %= 360;
	if (tmp < 0) {
		tmp += 360;
	}
	red = 0;
	grn = 0;
	blu = 0;
	if (tmp <= 60) {
		blu = 255;
		red = tmp * 255;
		red /= 60;
	}
	else if (tmp <= 120) {
		red = 255;
		blu = (tmp - 60) * 255;
		blu /= 60;
		blu = 255 - blu;
	}
	else if (tmp <= 180) {
		red = 255;
		grn = (tmp - 120) * 255;
		grn /= 60;
	}
	else if (tmp <= 240) {
		grn = 255;
		red = (tmp - 180) * 255;
		red /= 60;
		red = 255 - red;
	}
	else if (tmp <= 300) {
		grn = 255;
		blu = (tmp - 240) * 255;
		blu /= 60;
	}
	else {
		blu = 255;
		grn = (tmp - 300) * 255;
		grn /= 60;
		grn = 255 - grn;
	}

	/*
	 * Add the lightness. If the lightness is less than 50%, the intensity
	 * of all the colors are decreased proportionally, otherwise the
	 * intensities are increased in a way that makes them equal when the
	 * lightness is 100%.
	 */
	tmp = light;
	if (tmp < 50) {
		red *= tmp;
		red /= 50;
		grn *= tmp;
		grn /= 50;
		blu *= tmp;
		blu /= 50;
	}
	else {
		tmp -= 50;
		tmp1 = (255 - red) * tmp;
		red += tmp1 / 50;
		tmp1 = (255 - grn) * tmp;
		grn += tmp1 / 50;
		tmp1 = (255 - blu) * tmp;
		blu += tmp1 / 50;
	}

	/*
	 * Add the saturation.
	 */
	tmp = 100 - sat;
	tmp1 = (red + grn + blu) / 3;
	tmp2 = (red - tmp1) * tmp;
	red -= tmp2 / 100;
	tmp2 = (grn - tmp1) * tmp;
	grn -= tmp2 / 100;
	tmp2 = (blu - tmp1) * tmp;
	blu -= tmp2 / 100;

	*redp = red;
	*grnp = grn;
	*blup = blu;

	return;
}	/* end of hlstorgb() */



/*
 * This function converts a color in the CMY system to a color in the RGB
 * system.
 */

cmytorgb(cyan, magenta, yellow, redp, grnp, blup)
int	cyan;
int	magenta;
int	yellow;
int	*redp;		/* where to put the red intensity */
int	*grnp;		/* where to put the green intensity */
int	*blup;		/* where to put the blue intensity */
{
	rgbtorgb(100 - cyan, 100 - magenta, 100 - yellow, redp, grnp, blup);

	return;
}	/* end of cmytorgb() */



/*
 * This function converts RGB values given in percent to RGB values containing
 * the color intensity.
 */

rgbtorgb(red, grn, blu, redp, grnp, blup)
int	red;		/* red intensity in percent */
int	grn;		/* green intensity in percent */
int	blu;		/* blue intensity in percent */
int	*redp;		/* where to put the red intensity */
int	*grnp;		/* where to put the green intensity */
int	*blup;		/* where to put the blue intensity */
{
	red *= 255;
	*redp = red / 100;
	grn *= 255;
	*grnp = grn / 100;
	blu *= 255;
	*blup = blu / 100;

	return;
}	/* end of rgbtorgb() */



/*
 * This function converts RGB color intensities to color coordinates according
 * to the current color specifying mode.
 * At the moment the RGB intensities are converted to RGB color coordinates if
 * the current color specifying mode is HLS. This must be changed.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

rgbtocsm(tsp, red, grn, blu, fccp, sccp, tccp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
Register int	red;	/* red intensity */
Register int	grn;	/* green intensity */
Register int	blu;	/* blue intensity */
int		*fccp;	/* where to put the first color coordinate */
int		*sccp;	/* where to put the second color coordinate */
int		*tccp;	/* where to put the third color coordinate */
{
	Register int	fcc;	/* first color coordinate */
	Register int	scc;	/* second color coordinate */
	Register int	tcc;	/* third color coordinate */

	switch (TK.tk_csm) {

	case 1:			/* RGB color specifying mode */
	case 3:			/* HLS specifying mode */
		fcc = red * 100;
		fcc /= 255;
		scc = grn * 100;
		scc /= 255;
		tcc = blu * 100;
		tcc /= 255;
		break;

	case 2:			/* CMY color specifying mode */
		fcc = red * 100;
		fcc /= 255;
		fcc = 100 - fcc;
		scc = grn * 100;
		scc /= 255;
		scc = 100 - scc;
		tcc = blu * 100;
		tcc /= 255;
		tcc = 100 - tcc;
		break;
	}
	*fccp = fcc;
	*sccp = scc;
	*tccp = tcc;

	return;
}	/* end of rgbtocsm() */

#undef TK



/*
 * This function initializes the color intensity tables for a Tektronix
 * window to the default values.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekicols(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	static	const	unsigned  char	grcol[3*GRCOLS] = {
		0, 0, 0,
		255, 255, 255,
		255, 0, 0,
		0, 255, 0,
		0, 0, 255,
		0, 255, 255,
		255, 0, 255,
		255, 255, 0,
		255, 128, 0,
		128, 255, 0,
		0, 255, 128,
		0, 128, 255,
		128, 0, 255,
		255, 0, 128,
		84, 84, 84,
		169, 169, 169
	};
	static	const	unsigned  char	txtcol[3*TXTCOLS] = {
		0, 0, 0,
		255, 255, 255,
		255, 0, 0,
		0, 255, 0,
		0, 0, 255,
		0, 255, 255,
		255, 0, 255,
		255, 255, 0
	};

	v_cpmem((char *)&grcol[0], (char *)&TK.tk_grcol[0], 3 * GRCOLS * sizeof(unsigned char));
	v_cpmem((char *)&txtcol[0], (char *)&TK.tk_txcol[0], 3 * TXTCOLS * sizeof(unsigned char));

	return;
}	/* end of tekicols() */

#undef TK



/*
 * This function creates the palette table for a Tektronix window given the
 * color intensity tables for the window and a flag saying if the Dialog Area
 * is visible or not.
 * The table space is allocated if it has not been done before.
 * OK is returned if the palette table space could be allocated, otherwise
 * ERROR.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tekpalette(lu, tsp, diaflg)
int		lu;	/* logical unit number for the terminal window */
struct	wtermin	*tsp;	/* pointer to terminal window status */
int		diaflg;	/* ON if dialog area enabled otherwise OFF */
{
	Register unsigned char	*p;	/* pointer to palette table */
	Register unsigned char	*sp;	/* source pointer */
	Register	  int	i;	/* loop index */
	Register	  int	j;	/* loop index */

	if ((p = (unsigned char *)m_find(MR_PALTAB, lu)) == NULL) {
		if ((p = (unsigned char *)m_alloc((long)(3 * 256 * sizeof(unsigned char)),
		     MR_PALTAB, lu)) == NULL) {
			return(ERROR);
		}
	}

	/*
	 * The graphics area colours.
	 */
	if (diaflg == OFF) {
		j = TXTCOLS;	/* dialog area shall be disabled */
	}
	else {
		j = 1;		/* dialog area shall be enabled */
	}
	do {
		sp = &TK.tk_grcol[0];
		i = 3 * GRCOLS;
		do {
			*p++ = *sp++;
		} while (--i > 0);
	} while (--j > 0);

	/*
	 * The dialog area colours.
	 */
	if (diaflg != OFF) {

		/*
		 * Dialog area shall be enabled.
		 */
		sp = &TK.tk_txcol[0];
		i = TXTCOLS;
		do {
			j = GRCOLS;
			do {
				*p = *sp;
				*(p + 1) = *(sp + 1);
				*(p + 2) = *(sp + 2);
				p += 3;
			} while (--j > 0);
			sp += 3;
		} while (--i > 0);
	}

	return(OK);
}	/* end of tekpalette() */

#undef TK



/*
 * This function returns a pointer to the next item to hold a panel boundary
 * point (or count). It also increments the index pointing beyond the last used
 * item in the array and the point count for the panel being defined.
 * If we must allocate memory and fails, a NULL pointer is returned.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

union fpolydt *
teknxtpnl(tsp)
Register struct	wtermin *tsp;	/* pointer to terminal window status */
{
	Register union	fpolydt	*fpp;	/* pointer to panel boundary item */
	union		fpolydt	*tekapnl();

	if ((fpp = tekapnl(tsp)) != NULL) {
		(fpp + TK.tk_pbeg)->fp_cnt++;
		fpp += TK.tk_pend++;
	}

	return(fpp);
}	/* end of teknxtpnl() */

#undef TK



/*
 * This function returns a pointer to the start of the array holding panel
 * boundary points (and counts). It also ensures that there is place for
 * one more point in the array.
 * If we must allocate memory and fails, a NULL pointer is returned.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

union fpolydt *
tekapnl(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register union	fpolydt	*fpp1;	/* pointer to panel boundary item */
	Register union	fpolydt	*fpp2;	/* pointer to panel boundary item */

	fpp1 = (union fpolydt *)m_find(MR_PANEL, tsp->t_wn);
	if (TK.tk_pend >= TK.tk_psiz) {

		/*
		 * We must allocate more memory.
		 */
		if ((fpp2 = (union fpolydt *)m_alloc((long)((TK.tk_psiz + PANELBLK) *
		     sizeof(union fpolydt)), MR_PANEL, tsp->t_wn)) == NULL) {
			tekpnlerr(tsp, 2, 3);
			return(NULL);
		}

		if (fpp1 != NULL) {

			/*
			 * Copy the points to the new memory block and free
			 * the old memory block.
			 */
			v_cpmem((char *)fpp1, (char *)fpp2, TK.tk_psiz * sizeof(union fpolydt));
			m_free1((char *)fpp1);
		}
		TK.tk_psiz += PANELBLK;
		fpp1 = fpp2;
	}

	return(fpp1);
}	/* end of tekapnl() */

#undef TK



/*
 * This function adds a new point to a panel boundary being defined.
 * It aslo draws a line from the current position to the specified point if
 * this shall be done. Finally it updates the current position.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekpnlpnt(tsp, x, y)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			x;	/* x logical coordinate of point to add */
int			y;	/* y logical coordinate of point to add */
{
	Register	int	xsav;	/* save of old current position */
	Register	int	ysav;	/* save of old current position */
	Register union	fpolydt	*fpp;	/* pointer to polygon point to add */
	union		fpolydt	*teknxtpnl();

	TK.tk_stat &= ~TS_LSKIP;
	xsav = TK.tk_pxcur.p_x;
	ysav = TK.tk_pxcur.p_y;
	lc_to_pc(tsp, x, y);
	if ((fpp = teknxtpnl(tsp)) != NULL) {

		/*
		 * We got space to save one more point.
		 */
		fpp->fp_pnt.p_x = TK.tk_pxcur.p_x;
		fpp->fp_pnt.p_y = TK.tk_pxcur.p_y;
		if (TK.tk_stat & TS_PBDSP) {

			/*
			 * Always draw the lines from the smallest y coordinate
			 * to the largest, the polgon fill routines iterates
			 * the line algorithms this way.
			 */
			if ((pix_d)ysav <= fpp->fp_pnt.p_x) {
				tekline(tsp, xsav, ysav, fpp->fp_pnt.p_x, fpp->fp_pnt.p_y);
			}
			else {
				tekline(tsp, fpp->fp_pnt.p_x, fpp->fp_pnt.p_y, xsav, ysav);
			}
		}
	}

	return;
}	/* end of tekpnlpnt() */

#undef TK



/*
 * Do an End Panel and then display a Context Problem error message.
 */

tekendpnl(tsp)
struct	wtermin	*tsp;
{
	ta_le(tsp);
	tekpnlerr(tsp, 3, 2);

	return;
}	/* end of tekendpnl() */



/*
 * This function is called when an error occurs during a panel definition.
 * It aborts the panel definition and displays the error.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekpnlerr(tsp, errorcode, level)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int	errorcode;	/* error code */
int	level;		/* severity level */
{
	m_free(MR_PANEL, tsp->t_wn);
	TK.tk_stat &= ~TS_PANEL;
	TK.tk_ech[0] = 'L';
	TK.tk_ech[1] = 'P';
	tekerror(tsp, 0, errorcode, level);

	return;
}	/* end of tekpnlerr() */

#undef TK



/*
 * Enable the haircross cursor.
 */

tekonhc(tsp)
struct	wtermin	*tsp;		/* pointer to terminal window status */
{
	v_hcross(0, 0, tsp->t_virt.s_x, tsp->t_virt.s_y);

	/*
	 * If we are in terminal mode we must enable the mouse pointer.
	 */
	if (G_state == ST_TERM) {
		v_edraw();
		v_mpenble();
		v_pdraw(tsp->t_wn);
	}

	return;
}	/* end of tekonhc() */



/*
 * Disable the haircross cursor.
 */

tekofhc(tsp)
struct	wtermin	*tsp;		/* pointer to terminal window status */
{

	/*
	 * If we are in terminal mode we must disable the mouse pointer.
	 */
	if (G_state == ST_TERM) {
		v_edraw();
		v_mpdisble();
		v_pdraw(tsp->t_wn);
	}
	v_hcross(0, 0, 0, 0);

	return;
}	/* end of tekofhc() */
