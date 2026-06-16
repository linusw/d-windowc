/* drwfix.c */

/*
 * This file contains functions to remove the mouse pointer, an inverted icon,
 * and the symbol cursor and then prepare the ACRTC for drawing in the chosen
 * window when we know that we have to do graphical operations in the window.
 */

/* 1986-07-25, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_drwfix()
 *	v_fixcp()
 */

#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Remove (if necessary) the mouse pointer, an inverted icon, and the symbol
 * cursor and then set up the ACRTC for the window currently set up for
 * drawing.
 */

void
v_drwfix()
{
	Register struct	drawstat *dsp;	/* pointer to drawing status */

	dsp = &Gv_draw;

#ifdef BLINK
	/*
	 * Stop symbol cursor blink.
	 */
	v_offblnk();
#endif BLINK

	/*
	 * Remove mouse pointer if necessary.
	 */
	if (dsp->ds_flags & DS_MPON) {
		v_mpoff();
	}

	/*
	 * Remove any inverted icon in this window.
	 */
	if (dsp->ds_flags & DS_INVON) {
		v_invicon();
		Gv_inv.inv_flg = OFF;
	}

	/*
	 * Remove symbol cursor if necessary.
	 */
	if (dsp->ds_flags & DS_CURON) {
		v_curoff();
	}

	/*
	 * Set a flag indicating that we have done the above things.
	 */
	dsp->ds_flags |= DS_DRRDY;

	return;
}	/* end of v_drwfix() */



/*
 * This function loads the colour registers, the pattern registers, and the
 * pattern RAM for the window currently drawn into.
 */

void
v_fixcp()
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  word	  *pp;		/* used to load pattern RAM */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  int	  n;		/* counter */

	Gv_draw.ds_flags |= DS_CPTN;	/* mark registers and pattern RAM to have been loaded */
	wsp = Gv_draw.ds_wsp;
	cmdreg = GCADDR();
	n = PRAMHEIGHT;
	pp = &wsp->iw_pattrn[0];

	ACCWEMPTY();
	AWTCMD(Wpr(RN_CL0), cmdreg);
	AWTCMD(wsp->iw_mcbcol, cmdreg);
	AWTCMD(Wpr(RN_CL1), cmdreg);
	AWTCMD(wsp->iw_mcfcol, cmdreg);
	AWTCMD(Wpr(RN_CCMP), cmdreg);
	AWTCMD(wsp->iw_ccmp, cmdreg);
	AWTCMD(Wpr(RN_PRC1), cmdreg);
	AWTCMD(wsp->iw_prc1, cmdreg);
	ACCWEMPTY();
	AWTCMD(Wpr(RN_PRC2), cmdreg);
	AWTCMD(wsp->iw_prc2, cmdreg);
	AWTCMD(Wptn(0), cmdreg);
	AWTCMD(n, cmdreg);
	do {
		FACWEMPTY();
		AWTCMD(*pp++, cmdreg);
	} while (--n > 0);

	return;
}	/* end of v_fixcp() */
