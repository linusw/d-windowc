/* tek4105a1.c */

/*
 * This file contains part 1 of the routines to perform the desired action,
 * for a Tektronix 4105 terminal emulator, when an Escape sequence has been
 * completely decoded.
 */

/* 1986-06-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	ta_nimp()		Not implemented
 *	ta_rsm()		Report Syntax Mode
 *	ta_scod()		Select Code
 *	ta_iq()			Report Terminal Settings
 *	ta_iu()			Set GIN Cursor Speed
 *	ta_jc()			Copy
 *	ta_ka()			Enable Dialog Area
 *	ta_kb()			Set Tab Stops
 *	ta_kc()			Cancel
 *	ta_kd()			Define Macro
 *	ta_ke()			Set Echo
 *	ta_kf()			LFCR
 *	ta_kg()			Dim Enable
 *	ta_ki()			Ignore Deletes
 *	ta_kl()			Lock Keyboard
 *	ta_ko()			Define Nonvolatile Macro
 *	ta_kq()			Report Errors
 *	ta_kr()			CRLF
 *	ta_ks()			Set Snoopy Mode
 *	ta_kt()			Set Error Threshold
 *	ta_kv()			Reset
 *	ta_kw()			Enable Key Expansion
 *	ta_kx()			Expand Macro
 *	ta_ky()			Set Key Execute Character
 *	ta_kz()			Set Edit Chars
 *	ta_lb()			Set Dialog Area Buffer Size
 *	ta_le()			End Panel
 *	ta_lf()			Move
 *	ta_lg()			Draw
 *	ta_lh()			Draw Marker
 *	ta_li()			Set Dialog Area Index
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
 * This function is called if an unimplemented escape sequence is received.
 * All 4107 escape sequences are recognized, but only the 4105 and some more
 * are implemented.
 * If an unimplemented escape sequence is received, a level 1 error is issued.
 */

ta_nimp(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	tekerror(tsp, 0, 4, 1);
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_nimp() */



/*
 * Report Syntax Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_rsm(tsp)
Register struct wtermin	*tsp;	/* pointer to terminal window status */
{
	static	char	rep[] = "%!  0__";	/* used to construct report */

	if (TK.tk_val[0] != 0) {
		teke112(tsp);
	}
	else {
		rep[5] = TK.tk_eol[0];
		rep[6] = TK.tk_eol[1];
		tekreport(tsp, &rep[0], 5 + TK.tk_leol);
	}

	return;
}	/* end of ta_rsm() */

#undef TK



/*
 * Select Code.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_scod(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	TK.tk_a.tk_aesc = TKE_NO;

	switch (TK.tk_val[0]) {

	case 0:		/* TEK mode */
		TK.tk_tmod = TKM_TEK;
		break;

	case 1:		/* ANSI mode */
		if (CKDIALG()) {
			TK.tk_tmod = TKM_ANSI;
		}
		break;

	case 2:		/* EDIT mode */
		if (CKDIALG()) {
			TK.tk_tmod = TKM_EDIT;
		}
		break;

	case 3:		/* VT52 mode */
		if (CKDIALG()) {
			TK.tk_tmod = TKM_VT52;
		}
		break;

	default:
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_scod() */

#undef TK



/*
 * Report Terminal Settings.
 */

#define		IQ_1INT		0	/* one integer */
#define		IQ_2INT		1	/* two integers */
#define		IQ_3INT		2	/* three integers */
#define		IQ_NOOPR	3	/* no parameters to report */
#define		IQ_STRIA	4	/* report string as integer array */
#define		IQ_1COORD	5	/* one XY-coordinate */
#define		IQ_2COORD	6	/* two XY-coordinates */
#define		IQ_DACM		7	/* report Dialog Area color map */
#define		IQ_SCM		8	/* report Surface color map */
#define		IQ_ILL		9	/* illegal report request */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_iq(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	  int	type;	/* type of the report */
	Register	  int	val1;	/* parameter value */
	Register	  int	val2;	/* parameter value */
	Register	  int	val3;	/* parameter value */
	Register	  int	val4;	/* parameter value */
	Register	  char	*cp;	/* pointer to string to report as integer array */
	Register	  char	*rp;	/* used to construct the report */
	Register unsigned char	*cip;	/* pointer to RGB intensities */
	int			fcc;	/* used to convert RGB values to color coordinates */
	int			scc;	/* used to convert RGB values to color coordinates */
	int			tcc;	/* used to convert RGB values to color coordinates */
	char			repbuf[2+3+3+1*3*3+3+15*3*3+2];		/* to hold report */
	char			*tekintrep();
	char			*tekcrdrep();

	type = IQ_ILL;
	val1 = 0;		/* saves some code */
	val2 = TK.tk_val[1];

	switch (TK.tk_val[0]) {

	case '#':
		switch (val2) {

		case '!':		/* Report Syntax Mode */
			type = IQ_NOOPR;
			break;
		}
		break;

	case '%':
		switch (val2) {

		case '!':		/* Select Code */
			type = IQ_1INT;
			break;
		}
		break;

	case 'I':
		switch (val2) {

		case 'Q':		/* Report Terminal Settings */
			type = IQ_NOOPR;
			break;

		case 'U':		/* Set GIN Cursor Speed */
			val1 = TK.tk_gcnsp;
			val2 = TK.tk_gcssp;
			type = IQ_2INT;
			break;
		}
		break;

	case 'J':
		switch (val2) {

		case 'C':		/* Copy */
			type = IQ_NOOPR;
			break;
		}
		break;

	case 'K':
		switch (val2) {

		case 'B':		/* Set Tab Stops */
		case 'C':		/* Cancel */
		case 'D':		/* Define Macro */
		case 'H':		/* Hardcopy */
		case 'O':		/* Define Nonvolatile Macro */
		case 'Q':		/* Report Errors */
		case 'U':		/* Save Nonvolatile Parameters */
		case 'V':		/* Reset */
		case 'X':		/* Expand Macro */
			type = IQ_NOOPR;
			break;

		case 'A':		/* Enable Dialog Area */
			if (TK.tk_flgs & TK_DIALG) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'E':		/* Set Echo */
			if (TK.tk_flgs & TK_ECHO) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'F':		/* LFCR */
			if (TK.tk_flgs & TK_LFCR) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'G':		/* Dim Enable */
			if (TK.tk_uflg & TU_DIM) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'I':		/* Ignore Deletes */
			if (TK.tk_flgs & TK_DELIGN) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'L':		/* Lock Keyboard */
			if (TK.tk_flgs & TK_KYLOCK) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'R':		/* CRLF */
			if (TK.tk_flgs & TK_CRLF) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'S':		/* Set Snoopy Mode */
			if (TK.tk_uflg & TU_SNOOP) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'T':		/* Set Error Threshold */
			val1 = TK.tk_etr;
			type = IQ_1INT;
			break;

		case 'W':		/* Enable Key Expansion */
			if (TK.tk_flgs & TK_KYEXP) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'Y':		/* Set Key Execute Character */
			val1 = TK.tk_kxch;
			type = IQ_1INT;
			break;

		case 'Z':		/* Set Edit Chars */
			val1 = TK.tk_edchr.tk_cdel;
			val2 = TK.tk_edchr.tk_ldel;
			val3 = TK.tk_edchr.tk_tlit;
			type = IQ_3INT;
			break;
		}
		break;

	case 'L':
		switch (val2) {

		case 'E':		/* End Panel */
		case 'F':		/* Move */
		case 'G':		/* Draw */
		case 'H':		/* Draw Marker */
		case 'P':		/* Begin Panel Boundary */
		case 'T':		/* Graphic Text */
		case 'Z':		/* Clear Dialog Scroll */
			type = IQ_NOOPR;
			break;

		case 'B':		/* Set Dialog Area Buffer Size */
			val1 = TK.tk_dblin;
			type = IQ_1INT;
			break;

		case 'I':		/* Set Dialog Area Index */
			val1 = TK.tk_dind.tk_cf;
			val2 = TK.tk_dind.tk_cb;
			val3 = TK.tk_dind.tk_db;
			type = IQ_3INT;
			break;

		case 'L':		/* Set Dialog Area Lines */
			val1 = TK.tk_dvlin;
			type = IQ_1INT;
			break;

		case 'M':		/* Set Dialog Area Writing Mode */
			if (TK.tk_flgs & TK_DAWM) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'V':		/* Set Dialog Area Visibility */
			if (TK.tk_flgs & TK_DVIS) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;
		}
		break;

	case 'M':
		switch (val2) {

		case 'B':		/* Set Background Indices */
			if (TK.tk_flgs & TK_OSTRIK) {
				val1 = -1;
			}
			else {
				val1 = TK.tk_tbind;
			}
			if (TK.tk_flgs & TK_LOSTRK) {
				val2 = -1;
			}
			else {
				val2 = TK.tk_dgind;
			}
			type = IQ_2INT;
			break;

		case 'C':		/* Set Graphtext Size */
			val1 = 39;		/* not used by T4105 */
			val2 = TK.tk_gsiz;
			val3 = 12;		/* not used by T4105 */
			type = IQ_3INT;
			break;

		case 'G':		/* Set Graphics Area Writing Mode */
			if (TK.tk_flgs & TK_OSTRIK) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'L':		/* Set Line Index */
			val1 = TK.tk_lind;
			type = IQ_1INT;
			break;

		case 'M':		/* Set Marker Type */
			val1 = TK.tk_mtyp;
			type = IQ_1INT;
			break;

		case 'N':		/* Set Character Path */
			val1 = TK.tk_cpath;
			type = IQ_1INT;
			break;

		case 'P':		/* Select Fill Pattern */
			val1 = TK.tk_fpn;
			type = IQ_1INT;
			break;

		case 'R':		/* Set Graphtext Rotation */
			val1 = TK.tk_grot.tk_grman;
			val2 = TK.tk_grot.tk_grexp;
			type = IQ_2INT;		/* actually one real */
			break;

		case 'T':		/* Set Text Index */
			val1 = TK.tk_tfind;
			type = IQ_1INT;
			break;

		case 'V':		/* Set Line Style */
			val1 = TK.tk_lstyle;
			type = IQ_1INT;
			break;
		}
		break;

	case 'N':
		switch (val2) {

		case 'B':		/* Set Stop Bits */
			val1 = TK.tk_stpbits;
			type = IQ_1INT;
			break;

		case 'C':		/* Set EOM Characters */
			val1 = TK.tk_eom[0];
			val2 = TK.tk_eom[1];
			type = IQ_2INT;
			break;

		case 'D':		/* Set Transmit Delay */
			val1 = TK.tk_trdly;
			type = IQ_1INT;
			break;

		case 'E':		/* Set EOF string */
			val1 = TK.tk_leof;
			cp = &TK.tk_eof[0];
			type = IQ_STRIA;
			break;

		case 'F':		/* Set Flagging Mode */
			val1 = TK.tk_flmod;
			type = IQ_1INT;
			break;

		case 'K':		/* Set Break Time */
			val1 = TK.tk_brktim;
			type = IQ_1INT;
			break;

		case 'L':		/* Set Transmit Rate Limit */
			val1 = TK.tk_trlim;
			type = IQ_1INT;
			break;

		case 'M':		/* Prompt Mode */
			if (TK.tk_flgs & TK_PRMPT) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'P':		/* Set Parity */
			val1 = TK.tk_parity;
			type = IQ_1INT;
			break;

		case 'Q':		/* Set Queue Size */
			val1 = TK.tk_quesz;
			type = IQ_1INT;
			break;

		case 'R':		/* Set Baud Rates */
			val1 = TK.tk_baud.tk_btdr;
			val2 = TK.tk_baud.tk_brdr;
			type = IQ_2INT;
			break;

		case 'S':		/* Set Prompt String */
			val1 = TK.tk_lpstr;
			cp = &TK.tk_pstr[0];
			type = IQ_STRIA;
			break;

		case 'T':		/* Set EOL String */
			val1 = TK.tk_leol;
			cp = &TK.tk_eol[0];
			type = IQ_STRIA;
			break;

		case 'U':		/* Set Bypass Cancel Character */
			val1 = TK.tk_bypass;
			type = IQ_1INT;
			break;
		}
		break;

	case 'Q':
		switch (val2) {

		case 'A':		/* Set Copy Size */
			if (TK.tk_uflg & TU_SCPSZ) {
				val1 = 1;
			}
			type = IQ_1INT;
			break;

		case 'D':		/* Select Hardcopy Interface */
			val1 = TK.tk_hcif;
			type = IQ_1INT;
			break;

		case 'L':		/* Set Dialog Hardcopy Attributes */
			val1 = TK.tk_dhca.tk_dhnop;
			val2 = TK.tk_dhca.tk_dhpo;
			val3 = TK.tk_dhca.tk_dhff;
			type = IQ_3INT;
			break;
		}
		break;

	case 'R':
		switch (val2) {

		case 'L':		/* Runlength Write */
		case 'P':		/* Raster Write */
		case 'R':		/* Rectangle Fill */
		case 'X':		/* Pixel Copy */
			type = IQ_NOOPR;
			break;

		case 'A':		/* Set View Attributes */
			val1 = 1;	/* always this value on a T4105 */
			val2 = TK.tk_wipe;
			val3 = 1;	/* not used on a T4105 */
			type = IQ_3INT;
			break;

		case 'H':		/* Set Pixel Beam Position */
			val1 = TK.tk_cpbp.p_x;
			val2 = TK.tk_cpbp.p_y;
			type = IQ_1COORD;
			break;

		case 'S':		/* Set Pixel Viewport */
			val1 = TK.tk_pvp1.p_x;
			val2 = TK.tk_pvp1.p_y;
			val3 = TK.tk_pvp2.p_x;
			val4 = TK.tk_pvp2.p_y;
			type = IQ_2COORD;
			break;

		case 'U':		/* Begin Pixel Operations */
			val1 = 1;	/* always surface 1 on T4105 */
			switch (TK.tk_alum) {

			case WD_OEOR:
				val2 = 7;
				break;

			case WD_ORPL:
				val2 = 11;
				break;

			case WD_OAND:
				val2 = 12;
				break;

			case WD_OOR:
				val2 = 15;
				break;
			}
			val3 = TK.tk_bpp;
			type = IQ_3INT;
			break;

		case 'W':		/* Set Window */
			val1 = TK.tk_worg.p_x;
			val2 = TK.tk_worg.p_y;
			val3 = val1 + TK.tk_wsiz.s_x - 1;
			val4 = val2 + TK.tk_wsiz.s_y - 1;
			type = IQ_2COORD;
			break;
		}
		break;

	case 'S':
		switch (val2) {

		case 'X':		/* Set Segment Position */
			type = IQ_NOOPR;
			break;
		}
		break;

	case 'T':
		switch (val2) {

		case 'B':		/* Set Background Color */
			rgbtocsm(tsp, TK.tk_grcol[0], TK.tk_grcol[1], TK.tk_grcol[2], &fcc, &scc, &tcc);
			val1 = fcc;
			val2 = scc;
			val3 = tcc;
			type = IQ_3INT;
			break;

		case 'C':		/* Set GIN Cursor Color */
			rgbtocsm(tsp, TK.tk_gccol[0], TK.tk_gccol[1], TK.tk_gccol[2], &fcc, &scc, &tcc);
			val1 = fcc;
			val2 = scc;
			val3 = tcc;
			type = IQ_3INT;
			break;

		case 'D':		/* Set Alpha Cursor Index */
			val1 = val2 = TK.tk_acmsk ^ TK.tk_wipe;
			type = IQ_2INT;
			break;

		case 'F':		/* Set Dialog Area Color Map */
			type = IQ_DACM;
			break;

		case 'G':		/* Set Surface Color Map */
			type = IQ_SCM;
			break;

		case 'M':		/* Set Color Mode */
			val1 = TK.tk_csm;
			val2 = TK.tk_com;
			val3 = 1;		/* is always 1 */
			type = IQ_3INT;
			break;
		}
		break;

	case '?':
		switch (val2) {

		case 'M':		/* available memory report */
			val1 = TEK_AMEM;
			val2 = TEK_LCB;
			type = IQ_2INT;
			break;

		case 'T':		/* model number code */
			val1 = TEK_MOD;
			type = IQ_1INT;
			break;
		}
		break;

	case '0':
		switch (val2) {

		case '0':		/* standard firmware version number */
			val1 = TEK_VER;
			type = IQ_1INT;
			break;
		}
		break;
	}

	/*
	 * Now we are ready to send the report.
	 */
	rp = &repbuf[0];
	if (type == IQ_ILL) {
		*rp = ' ';
		*(rp + 1) = ' ';
		rp += 2;
	}
	else {
		*rp = TK.tk_val[0];
		*(rp + 1) = TK.tk_val[1];
		rp += 2;

		switch (type) {

		case IQ_1INT:
			rp = tekintrep(val1, rp);
			break;

		case IQ_2INT:
			rp = tekintrep(val1, rp);
			rp = tekintrep(val2, rp);
			break;

		case IQ_3INT:
			rp = tekintrep(val1, rp);
			rp = tekintrep(val2, rp);
			rp = tekintrep(val3, rp);
			break;

		case IQ_NOOPR:
			break;

		case IQ_STRIA:
			rp = tekintrep(val1, rp);
			while (--val1 >= 0) {
				rp = tekintrep(*cp++, rp);
			}
			break;

		case IQ_1COORD:
			rp = tekcrdrep(val1, val2, rp);
			break;

		case IQ_2COORD:
			rp = tekcrdrep(val1, val2, rp);
			rp = tekcrdrep(val3, val4, rp);
			break;

		case IQ_DACM:
			rp = tekintrep(3 * 8, rp);
			val1 = 8;
			cip = &TK.tk_txcol[0];
			do {
				rgbtocsm(tsp, *cip, *(cip + 1), *(cip + 2), &fcc, &scc, &tcc);
				rp = tekintrep(fcc, rp);
				rp = tekintrep(scc, rp);
				rp = tekintrep(tcc, rp);
				cip += 3;
			} while (--val1 > 0);
			break;

		case IQ_SCM:
			rp = tekintrep(1, rp);
			rp = tekintrep(3 * 16 + 1, rp);
			rgbtocsm(tsp, TK.tk_grcol[0], TK.tk_grcol[1], TK.tk_grcol[2], &fcc, &scc, &tcc);
			rp = tekintrep(fcc, rp);
			rp = tekintrep(scc, rp);
			rp = tekintrep(tcc, rp);
			rp = tekintrep(-1, rp);		/* negative surface number */
			cip = &TK.tk_grcol[3];
			val1 = 16 - 1;
			do {
				rgbtocsm(tsp, *cip, *(cip + 1), *(cip + 2), &fcc, &scc, &tcc);
				rp = tekintrep(fcc, rp);
				rp = tekintrep(scc, rp);
				rp = tekintrep(tcc, rp);
				cip += 3;
			} while (--val1 > 0);
			break;
		}
	}

	/*
	 * Add the EOL string.
	 */
	val1 = TK.tk_leol;
	cp = &TK.tk_eol[0];
	while (--val1 >= 0) {
		*rp++ = *cp++;
	}
	tekreport(tsp, &repbuf[0], rp - &repbuf[0]);

	return;
}	/* end of ta_iq() */

#undef TK

#undef IQ_1INT
#undef IQ_2INT
#undef IQ_3INT
#undef IQ_NOOPR
#undef IQ_STRIA
#undef IQ_1COORD
#undef IQ_2COORD
#undef IQ_DACM
#undef IQ_SCM
#undef IQ_ILL



/*
 * Set GIN Cursor Speed.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_iu(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 1 || TK.tk_val[0] > 10) {
		teke112(tsp);
	}
	else if (TK.tk_val[1] < 1 || TK.tk_val[1] > 10) {
		teke212(tsp);
	}
	else {
		TK.tk_gcnsp = TK.tk_val[0];
		TK.tk_gcssp = TK.tk_val[1];
	}

	return;
}	/* end of ta_iu() */

#undef TK



/*
 * Copy.
 */

ta_jc(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	m_free(MR_ARRAY, tsp->t_wn);

	return;
}	/* end of ta_jc() */



/*
 * Enable Dialog Area.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ka(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* disable dialog area */
		TK.tk_flgs &= ~TK_DIALG;
		break;

	case 1:		/* enable dialog area */
		if (CKDIALG()) {
			TK.tk_flgs |= TK_DIALG;
		}
		break;

	default:
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_ka() */

#undef TK



/*
 * Set Tab Stops.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kb(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	len;	/* length of integer array */
	Register int	val;	/* value in integer array */
	Register int	cnt;	/* counter */
	Register int	*ip;	/* pointer into integer array */
	Register byte	*tp;	/* pointer into tab stops array */

	if ((len = TK.tk_alen[0]) < 0) {
		teke112(tsp);
	}
	else {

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
			 * Insufficient memory.
			 */
			tekerror(tsp, 1, 2, 3);
			goto error;
		}

		/*
		 * Set the new tab stops.
		 */
		val = 0;	/* we must clear all the old tab stops first */
		do {
			tp = &TK.tk_tstop[0];
			cnt = TEKTSSZ;
			if (val == 0) {

				/*
				 * Clear all tab stops.
				 */
				do {
					*tp++ = 0;
				} while (--cnt > 0);
			}
			else if (val == -1) {

				/*
				 * Set tab stops at all columns.
				 */
				do {
					*tp++ = ~0;
				} while (--cnt > 0);
			}
			else if (val == -2) {

				/*
				 * Set the default tab stops.
				 */
				do {
					*tp++ = 1;
				} while (--cnt > 0);
			}
			else if (val > 0 && val <= DL_COLS) {

				/*
				 * Set a tab stop at the specified position.
				 */
				val--;
				*(tp + (unsigned int)val/TP_PER_EL) |= 1 << ((unsigned int)val % TP_PER_EL);
			}
			if (len > 0) {
				val = *ip++;
			}
		} while (--len >= 0);
	}

error:			/* come here if error */
	m_free(MR_ARRAY, tsp->t_wn);
	return;
}	/* end of ta_kb() */

#undef TK



/*
 * Cancel.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kc(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_stat & TS_GINM) {
		tekofhc(tsp);		/* remove hair cross */
	}
	TK.tk_stat &= ~(TS_VECTM | TS_MARKM | TS_GINM);
	TK.tk_flgs &= ~(TK_PRMPT | TK_KYLOCK);

	/*
	 * Make sure the alpha cursor is enabled.
	 */
	v_scon();

	return;
}	/* end of ta_kc() */

#undef TK



/*
 * Define Macro.
 */

ta_kd(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	tekmacro(tsp, MR_MACRO);

	return;
}	/* end of ta_kd() */



/*
 * Set Echo.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ke(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* echo off */
		TK.tk_flgs &= ~TK_ECHO;
		break;

	case 1:		/* echo on */
		TK.tk_flgs |= TK_ECHO;
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_ke() */

#undef TK



/*
 * LFCR.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kf(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:			/* do not expand LF to LFCR */
		TK.tk_flgs &= ~TK_LFCR;
		break;

	case 1:			/* expand LF to LFCR */
		TK.tk_flgs |= TK_LFCR;
		break;

	default:		/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_kf() */

#undef TK



/*
 * Dim Enable.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kg(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* disable automatic dim feature */
		TK.tk_uflg &= ~TU_DIM;
		break;

	case 1:		/* enable automatic dim feature */
		TK.tk_uflg |= TU_DIM;
		break;

	default:
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_kg() */

#undef TK



/*
 * Ignore Deletes.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ki(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* do not ignore deletes */
		TK.tk_flgs &= ~TK_DELIGN;
		break;

	case 1:		/* ignore deletes */
		TK.tk_flgs |= TK_DELIGN;
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_ki() */

#undef TK



/*
 * Lock Keyboard.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kl(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* unlock keyboard */
		TK.tk_flgs &= ~TK_KYLOCK;
		kb_ulock(tsp);
		break;

	case 1:		/* lock keyboard */
		TK.tk_flgs |= TK_KYLOCK;
		kb_lock(tsp);
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_kl() */

#undef TK



/*
 * Define Nonvolatile Macro.
 */

ta_ko(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	tekmacro(tsp, MR_NMACRO);

	return;
}	/* end of ta_ko() */



/*
 * Report Errors.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kq(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register struct	errque	*eqp;		/* pointer into error queue */
	Register	char	*rp;		/* pointer into report buffer */
	Register	int	cnt;		/* error counter */
	Register	char	bypass;		/* used to save bypass character */
	char			rbuf[4+3+3+2];	/* report buffer */
	char			*tekintrep();

	eqp = &TK.tk_eque[0];
	cnt = TK.tk_ecnt;
	while (--cnt >= 0) {
		rp = &rbuf[0];
		*rp++ = eqp->eq_op[0];
		*rp++ = eqp->eq_op[1];
		*rp++ = eqp->eq_pno + '0';
		*rp++ = eqp->eq_etyp + '0';
		rp = tekintrep(eqp->eq_lev, rp);
		rp = tekintrep(eqp->eq_cnt, rp);
		if (TK.tk_leol > 0) {
			*rp++ = TK.tk_eol[0];
			if (TK.tk_leol > 1) {
				*rp++ = TK.tk_eol[1];
			}
		}

		/*
		 * Send report for one error.
		 */
		tekreport(tsp, &rbuf[0], rp - &rbuf[0]);
		eqp++;
	}

	/*
	 * End with a final EOL string. Note that we shall not enter bypass
	 * mode here.
	 */
	bypass = TK.tk_bypass;
	TK.tk_bypass = CC_NUL;
	tekreport(tsp, &TK.tk_eol[0], TK.tk_leol);
	TK.tk_bypass = bypass;

	/*
	 * Clear the error queue.
	 */
	TK.tk_ecnt = 0;

	return;
}	/* end of ta_kq() */

#undef TK



/*
 * CRLF.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kr(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:			/* do not expand CR to CRLF */
		TK.tk_flgs &= ~TK_CRLF;
		break;

	case 1:			/* expand CR to CRLF */
		TK.tk_flgs |= TK_CRLF;
		break;

	default:		/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_kr() */

#undef TK



/*
 * Set Snoopy Mode.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ks(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* not snoopy mode */
		TK.tk_uflg &= ~TU_SNOOP;
		break;

	case 1:		/* snoopy mode */
		TK.tk_uflg |= TU_SNOOP;
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_ks() */

#undef TK



/*
 * Set Error Threshold.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kt(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] >= 0 && TK.tk_val[0] <= 4) {
		TK.tk_etr = TK.tk_val[0];
	}
	else {
		teke112(tsp);
	}

	return;
}	/* end of ta_kt() */

#undef TK



/*
 * Reset.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kv(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{

	/*
	 * If a macro is being expanded it is difficult to execute reset.
	 * Temporarly ignore reset in this case.
	 */
	if (TK.tk_mnd != 0) {
		return;
	}
	tekdalloc(tsp->t_lu, tsp);
	tekinit(tsp);

	/*
	 * Restore the palette.
	 */
	tekicols(tsp);
	tekpalette(tsp->t_lu, tsp, ON);
	ts_setpal(tsp);

	/*
	 * Set the keyboard to initial state.
	 */
	kb_init(tsp);

	/*
	 * Delete all macros.
	 */
	m_free(MR_MACRO, tsp->t_wn);
	m_free(MR_NMACRO, tsp->t_wn);

	/*
	 * Delete a possible panel boundary array.
	 */
	m_free(MR_PANEL, tsp->t_wn);

	/*
	 * Clear the window.
	 */
	v_sbcolr(0);
	v_bplanes(~0);
	v_clrall();
	v_scon();

	return;
}	/* end of ta_kv() */

#undef TK



/*
 * Enable Key expansion.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kw(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	switch (TK.tk_val[0]) {

	case 0:		/* disable key expansion */
		TK.tk_flgs &= ~TK_KYEXP;
		break;

	case 1:		/* enable key expansion */
		TK.tk_flgs |= TK_KYEXP;
		break;

	default:	/* error */
		teke112(tsp);
		break;
	}

	return;
}	/* end of ta_kw() */

#undef TK



/*
 * Expand Macro.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kx(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window structure */
{
	Register int	mn;	/* macro number */
	Register char	*p;	/* pointer to macros */
	Register word	stat;	/* to save terminal status flags */

	mn = TK.tk_val[0];
	if (mn == -1 || mn < -230 || mn > 32767) {

		/*
		 * Illegal macro number.
		 */
		teke112(tsp);
	}
	else if (TK.tk_mnd >= MAXNDPTH) {

		/*
		 * Maximum nesting depth exceeded.
		 */
		tekerror(tsp, 0, 1, 2);
	}
	else {

		/*
		 * Try to find the macro.
		 */
		p = m_find(MR_MACRO, tsp->t_wn);
		while (p != NULL) {
			if (*((int *)p) == mn) {
				break;		/* found macro */
			}
			p = m_fnext(p);
		}
		if (p == NULL) {
			p = m_find(MR_NMACRO, tsp->t_wn);
			while (p != NULL) {
				if (*((int *)p) == mn) {
					break;		/* found macro */
				}
				p = m_fnext(p);
			}
		}
		if (p != NULL) {
			p += sizeof(int);
			if (*((int *)p) > 0) {

				/*
				 * Not a recursive macro call.
				 */
				*((int *)p) = -*((int *)p);
				TK.tk_mnd++;
				stat = TK.tk_stat;
				TK.tk_stat |= TS_LOCAL;
				tek_out(tsp, p + sizeof(int), -*((int *)p));
				if ((stat & TS_LOCAL) == 0) {
					TK.tk_stat &= ~TS_LOCAL;
				}
				TK.tk_mnd--;
				*((int *)p) = -*((int *)p);
			}
		}
	}

	return;
}	/* end of ta_kx() */

#undef TK



/*
 * Set Key Execute Character.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_ky(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	c;	/* key execute character */

	c = TK.tk_val[0];
	if (c < 0 || c > 127) {
		teke112(tsp);
	}
	else {
		TK.tk_kxch = c;
	}

	return;
}	/* end of ta_ky() */

#undef TK



/*
 * Set Edit Chars.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_kz(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 0 || TK.tk_val[0] > 127) {
		teke112(tsp);
	}
	else if (TK.tk_val[1] < 0 || TK.tk_val[1] > 127) {
		teke212(tsp);
	}
	else if (TK.tk_val[2] < 0 || TK.tk_val[2] > 127) {
		teke312(tsp);
	}
	else {
		TK.tk_edchr.tk_cdel = TK.tk_val[0];
		TK.tk_edchr.tk_ldel = TK.tk_val[1];
		TK.tk_edchr.tk_tlit = TK.tk_val[2];
	}

	return;
}	/* end of ta_kz() */

#undef TK



/*
 * Set Dialog Area Buffer Size.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lb(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_val[0] < 2 || TK.tk_val[0] > 32767) {
		teke112(tsp);
	}
	else {
		tekdiasz(tsp, TK.tk_val[0], TK.tk_dvlin);
	}

	return;
}	/* end of ta_lb() */

#undef TK



/*
 * End Panel.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

struct	dptndt {
	col_t	dp_bg;		/* background colour */
	col_t	dp_fg;		/* foreground colour */
	short	dp_ptn;		/* pattern */
};

ta_le(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	union	fpolydt	*fpp1;	/* pointer into points array */
	Register	union	fpolydt	*fpp2;	/* pointer into points array */
	Register		col_t	bcol;	/* background color in panel */
	Register		col_t	fcol;	/* foreground color in panel */
	Register		int	x;	/* save of x coordinate of first point */
	Register		int	y;	/* save of y coordinate of first point */
	Register const	struct	dptndt	*dp;	/* pointer to dither pattern data */
	union			fpolydt	*teknxtpnl();

	/*
	 * This array contains the patterns for the fill panel numbers 1-15.
	 * Patterns 15 is not correct at the moment.
	 */
	static	const	word	patterns[15][8] = {
		{			/* pattern 1 */
			0x41, 0x22, 0x14, 0x08, 0x14, 0x22, 0x41, 0x80
		},
		{			/* pattern 2 */
			0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02, 0x01
		},
		{			/* pattern 3 */
			0x00, 0x00, 0x00, 0x01, 0x82, 0x44, 0x28, 0x10
		},
		{			/* pattern 4 */
			0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
		},
		{			/* pattern 5 */
			0x04, 0x04, 0x04, 0x04, 0x04, 0xff, 0x04, 0x04
		},
		{			/* pattern 6 */
			0x10, 0x10, 0x10, 0xff, 0x80, 0x80, 0x80, 0xff
		},
		{			/* pattern 7 */
			0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40
		},
		{			/* pattern 8 */
			0x04, 0x02, 0x01, 0x80, 0x40, 0x20, 0x10, 0x08
		},
		{			/* pattern 9 */
			0xaa, 0x00, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00
		},
		{			/* pattern 10 */
			0x00, 0x11, 0x00, 0x44, 0x00, 0x11, 0x00, 0x44
		},
		{			/* pattern 11 */
			0x00, 0x44, 0x22, 0x11, 0x00, 0x44, 0x22, 0x11
		},
		{			/* pattern 12 */
			0x00, 0x22, 0x00, 0x22, 0x00, 0x22, 0x00, 0x22
		},
		{			/* pattern 13 */
			0x11, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00
		},
		{			/* pattern 14 */
			0x00, 0x88, 0x88, 0x88, 0x00, 0x88, 0x88, 0x88
		},
		{			/* pattern 15 */
			0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33
		}
	};

	/*
	 * This array contains an approximation of pattern number 16.
	 */
	static	const	word	ptn16[16] = {
		0xffff, 0x0e01, 0x0801, 0x0c01,
		0x0c01, 0x07f1, 0x047f, 0x0401,
		0x0401, 0x0401, 0x0603, 0xffff,
		0x0021, 0x0021, 0x0021, 0x8061
	};

	/*
	 * This array contains the different patterns needed to produce the
	 * dither fill patterns.
	 */
	static	const	word	dpatt[][2] = {
		{
			0x0, 0x2
		},
		{
			0x2, 0x1
		}
	};

	/*
	 * This array contains the colours and the pattern for each dither
	 * panel fill pattern.
	 */
	static	const	struct	dptndt	dith[174-50+1] = {
		0, 0, 0,		/* pattern 50 */
		0, 4, 0,		/* pattern 51 */
		0, 4, 1,		/* pattern 52 */
		4, 0, 0,		/* pattern 53 */
		4, 4, 0,		/* pattern 54 */
		0, 3, 0,		/* pattern 55 */
		3, 4, 1,		/* pattern 56 */
		4, 3, 0,		/* pattern 57 */
		4, 5, 0,		/* pattern 58 */
		4, 5, 1,		/* pattern 59 */
		0, 3, 1,		/* pattern 60 */
		3, 4, 1,		/* pattern 61 */
		4, 10, 1,		/* pattern 62 */
		4, 5, 1,		/* pattern 63 */
		5, 4, 0,		/* pattern 64 */
		3, 0, 0,		/* pattern 65 */
		3, 5, 1,		/* pattern 66 */
		5, 3, 0,		/* pattern 67 */
		11, 5, 1,		/* pattern 68 */
		5, 11, 0,		/* pattern 69 */
		3, 3, 0,		/* pattern 70 */
		10, 1, 0,		/* pattern 71 */
		10, 1, 1,		/* pattern 72 */
		5, 10, 0,		/* pattern 73 */
		5, 5, 0,		/* pattern 74 */
		0, 2, 0,		/* pattern 75 */
		0, 6, 0,		/* pattern 76 */
		12, 6, 0,		/* pattern 77 */
		4, 6, 0,		/* pattern 78 */
		11, 6, 0,		/* pattern 79 */
		0, 7, 0,		/* pattern 80 */
		0, 1, 0,		/* pattern 81 */
		12, 10, 0,		/* pattern 82 */
		11, 9, 0,		/* pattern 83 */
		11, 10, 0,		/* pattern 84 */
		0, 9, 1,		/* pattern 85 */
		15, 3, 0,		/* pattern 86 */
		15, 5, 0,		/* pattern 87 */
		15, 5, 1,		/* pattern 88 */
		5, 15, 0,		/* pattern 89 */
		3, 7, 0,		/* pattern 90 */
		15, 10, 0,		/* pattern 91 */
		15, 5, 0,		/* pattern 92 */
		15, 5, 1,		/* pattern 93 */
		5, 15, 0,		/* pattern 94 */
		3, 7, 0,		/* pattern 95 */
		15, 3, 1,		/* pattern 96 */
		15, 10, 1,		/* pattern 97 */
		5, 10, 0,		/* pattern 98 */
		1, 5, 1,		/* pattern 99 */
		2, 0, 1,		/* pattern 100 */
		6, 0, 1,		/* pattern 101 */
		6, 4, 0,		/* pattern 102 */
		12, 6, 0,		/* pattern 103 */
		11, 6, 0,		/* pattern 104 */
		0, 7, 0,		/* pattern 105 */
		15, 2, 0,		/* pattern 106 */
		15, 6, 0,		/* pattern 107 */
		15, 12, 0,		/* pattern 108 */
		15, 4, 0,		/* pattern 109 */
		7, 0, 1,		/* pattern 110 */
		15, 7, 0,		/* pattern 111 */
		1, 0, 1,		/* pattern 112 */
		1, 4, 0,		/* pattern 113 */
		1, 11, 0,		/* pattern 114 */
		7, 0, 0,		/* pattern 115 */
		15, 7, 0,		/* pattern 116 */
		1, 0, 0,		/* pattern 117 */
		1, 12, 0,		/* pattern 118 */
		1, 11, 0,		/* pattern 119 */
		3, 7, 1,		/* pattern 120 */
		1, 3, 1,		/* pattern 121 */
		1, 3, 0,		/* pattern 122 */
		1, 5, 0,		/* pattern 123 */
		1, 5, 1,		/* pattern 124 */
		2, 0, 0,		/* pattern 125 */
		6, 0, 0,		/* pattern 126 */
		6, 4, 0,		/* pattern 127 */
		12, 6, 1,		/* pattern 128 */
		12, 6, 0,		/* pattern 129 */
		7, 2, 0,		/* pattern 130 */
		1, 2, 0,		/* pattern 131 */
		15, 6, 0,		/* pattern 132 */
		15, 12, 0,		/* pattern 133 */
		15, 4, 0,		/* pattern 134 */
		7, 0, 1,		/* pattern 135 */
		15, 8, 0,		/* pattern 136 */
		1, 0, 1,		/* pattern 137 */
		1, 6, 0,		/* pattern 138 */
		1, 12, 0,		/* pattern 139 */
		7, 0, 0,		/* pattern 140 */
		15, 8, 0,		/* pattern 141 */
		15, 7, 0,		/* pattern 142 */
		1, 0, 0,		/* pattern 143 */
		1, 11, 0,		/* pattern 144 */
		7, 3, 1,		/* pattern 145 */
		1, 3, 1,		/* pattern 146 */
		1, 3, 0,		/* pattern 147 */
		1, 10, 0,		/* pattern 148 */
		1, 5, 0,		/* pattern 149 */
		2, 2, 0,		/* pattern 150 */
		2, 4, 0,		/* pattern 151 */
		13, 4, 0,		/* pattern 152 */
		13, 4, 1,		/* pattern 153 */
		6, 6, 0,		/* pattern 154 */
		2, 7, 0,		/* pattern 155 */
		2, 1, 0,		/* pattern 156 */
		13, 1, 0,		/* pattern 157 */
		6, 1, 0,		/* pattern 158 */
		6, 1, 0,		/* pattern 159 */
		2, 7, 1,		/* pattern 160 */
		8, 1, 0,		/* pattern 161 */
		1, 2, 0,		/* pattern 162 */
		1, 13, 0,		/* pattern 163 */
		1, 6, 0,		/* pattern 164 */
		7, 0, 0,		/* pattern 165 */
		7, 15, 0,		/* pattern 166 */
		1, 8, 0,		/* pattern 167 */
		1, 2, 0,		/* pattern 168 */
		1, 6, 0,		/* pattern 169 */
		7, 7, 0,		/* pattern 170 */
		7, 1, 0,		/* pattern 171 */
		1, 7, 1,		/* pattern 172 */
		1, 7, 0,		/* pattern 173 */
		1, 1, 0			/* pattern 174 */
	};

	if ((TK.tk_stat & TS_PANEL) == 0) {
		tekerror(tsp, 0, 3, 1);		/* no panel defined */
	}
	else {
		fpp1 = (union fpolydt *)m_find(MR_PANEL, tsp->t_wn);
		fpp2 = fpp1 + TK.tk_pend - 1;
		fpp1 += TK.tk_pbeg + 1;
		if (fpp1->fp_pnt.p_x != fpp2->fp_pnt.p_x || fpp1->fp_pnt.p_y != fpp2->fp_pnt.p_y) {

			/*
			 * We must close the panel.
			 */
			x = fpp1->fp_pnt.p_x;
			y = fpp1->fp_pnt.p_y;
			if ((fpp2 = teknxtpnl(tsp)) != NULL) {
				fpp2->fp_pnt.p_x = x;
				fpp2->fp_pnt.p_y = y;
				if (TK.tk_stat & TS_PBDSP) {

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
		if (TK.tk_stat & TS_PANEL) {

			/*
			 * We could save the last point too.
			 */
			TK.tk_stat &= ~TS_PANEL;
			TK.tk_gstat = TG_NOTSU;
			if (TK.tk_bpmod != TG_BPALL) {
				v_bplanes(GAMASK);
				TK.tk_bpmod = TG_BPGA;
			}
			if (TK.tk_fpn <= 0) {

				/*
				 * The fill pattern number contains the
				 * negative color number.
				 */
				fcol = bcol = -TK.tk_fpn;
			}
			else if (TK.tk_fpn <= 15) {

				/*
				 * Use a predefined pattern.
				 */
				v_pattern(0, 8, &patterns[TK.tk_fpn-1][0]);
				v_sparea(0, 0, 8 - 1, 8 - 1);
				fcol = 1;	/* white foreground */
				bcol = 0;	/* black background */
				if (TK.tk_fpn == 6) {
					bcol = 2;	/* if it is not the brick wall */
				}
				else if (TK.tk_fpn == 15) {
					bcol = 4;
					fcol = 3;
				}
			}
			else if (TK.tk_fpn == 16) {

				/*
				 * Pattern number 16.
				 */
				v_pattern(0, 16, &ptn16[0]);
				v_sparea(0, 0, 16 - 1, 16 - 1);
				fcol = 1;	/* white foreground */
				bcol = 0;	/* black background */
			}
			else {

				/*
				 * Use a dither pattern (mixture between two
				 * colors).
				 */
				dp = &dith[TK.tk_fpn-50];
				v_pattern(0, 2, &dpatt[dp->dp_ptn][0]);
				v_sparea(0, 0, 2 - 1, 2 - 1);
				bcol = dp->dp_bg;
				fcol = dp->dp_fg;
			}
			v_smodes(WD_ORPL, WD_C01);
			v_scolrs(bcol, fcol);
			if (TK.tk_stat & TS_PBDSP) {

				/*
				 * The filled polygon shall not cover the
				 * boundary.
				 */
				x = 1;
			}
			else {

				/*
				 * The filled polygon shall cover the boundary.
				 */
				x = 0;
			}

			/*
			 * Now we are ready for the polygon fill.
			 */
			v_polyfill((union fpolydt *)m_find(MR_PANEL, tsp->t_wn), x);

			/*
			 * Free the boundary coordinates.
			 */
			m_free(MR_PANEL, tsp->t_wn);
		}

		/*
		 * Enable the alpha cursor if the Dialog Area is disabled and
		 * we are not in GIN, VECTOR, or MARKER mode.
		 */
		if ((TK.tk_flgs & TK_DIALG) == 0 && (TK.tk_stat & (TS_GINM | TS_VECTM | TS_MARKM)) == 0) {
			v_scon();
		}
	}

	return;
}	/* end of ta_le() */

#undef TK



/*
 * Move.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lf(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_stat & TS_PANEL) {

		/*
		 * A panel is being defined.
		 */
		tekpnlpnt(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
	}
	else {
		lc_to_pc(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
	}

	return;
}	/* end of ta_lf() */

#undef TK



/*
 * Draw.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lg(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	xsav;	/* save of old current position - x */
	Register int	ysav;	/* save of old current position - y */

	if (TK.tk_stat & TS_PANEL) {

		/*
		 * A panel is being defined.
		 */
		tekpnlpnt(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
	}
	else {
		xsav = TK.tk_pxcur.p_x;
		ysav = TK.tk_pxcur.p_y;
		lc_to_pc(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
		tekline(tsp, xsav, ysav, TK.tk_pxcur.p_x, TK.tk_pxcur.p_y);
	}

	return;
}	/* end of ta_lg() */

#undef TK



/*
 * Draw Marker.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_lh(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	if (TK.tk_stat & TS_PANEL) {

		/*
		 * A panel is being defined.
		 */
		tekpnlpnt(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
	}
	else {
		tekmark(tsp, TK.tk_xyc[0].p_x, TK.tk_xyc[0].p_y);
	}

	return;
}	/* end of ta_lh() */

#undef TK



/*
 * Set Dialog Area Index.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

ta_li(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register int	cind;		/* character index */
	Register int	cbind;		/* character background index */
	Register int	dbind;		/* dialog background index */
	Register int	y2;		/* number of rows to clear */
	Register int	bcol;		/* used to set clear color */

	cind = TK.tk_val[0];
	cbind = TK.tk_val[1];
	dbind = TK.tk_val[2];
	if (cind < 0 || cind > 65535) {
		teke112(tsp);
	}
	else if (cbind < 0 || cbind > 65535) {
		teke212(tsp);
	}
	else if (dbind < 0 || dbind > 65535) {
		teke312(tsp);
	}
	else {
		if (cind > 7) {
			cind = 7;
		}
		if (cbind > 7) {
			cbind = 7;
		}
		if (dbind > 7) {
			dbind = 7;
		}
		if (dbind != TK.tk_dind.tk_db) {

			/*
			 * We must adjust the alpha cursor invert mask in order
			 * to retain the same cursor color.
			 */
			if (TK.tk_dind.tk_db != 0) {
				TK.tk_dind.tk_cmsk ^= DIALGC(TK.tk_dind.tk_db);
			}
			if (dbind != 0) {
				TK.tk_dind.tk_cmsk ^= DIALGC(dbind);
			}

			/*
			 * Change the color of the part of the dialog area
			 * which is below the alpha cursor to the new Dialog
			 * Background Index.
			 */
			if ((y2 = TK.tk_dvlin - 1 -
			    (TK.tk_dcur.p_y - TK.tk_d1lin)) > 0) {
				if ((bcol = dbind) != 0) {
					bcol = DIALGC(bcol);
				}
				v_sbcolr(bcol);
				TK.tk_gstat = TG_NOTSU;
				if (TK.tk_bpmod != TG_BPDA) {
					v_bplanes(DAMASK);
					TK.tk_bpmod = TG_BPDA;
				}
				v_clear(0, tsp->t_virt.s_x - 1, 0, y2 * tsp->t_font.f_bsiz.s_y - 1);
			}
		}
		TK.tk_dind.tk_cf = cind;
		TK.tk_dind.tk_cb = cbind;
		TK.tk_dind.tk_db = dbind;
	}

	return;
}	/* end of ta_li() */

#undef TK
