/* drawsetup.c */

/*
 * This file contains functions to prepare for drawing in a window and to
 * restore when the drawing is completed.
 */

/* 1985-10-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_pdraw()
 *	v_edraw()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Prepare for drawing in a window.
 */

int
v_pdraw(wn)
Register int	wn;		/* window to draw in */
{
	Register	iwindow	 *wsp;	/* pointer to internal window status */
	Register struct	drawstat *dsp;	/* pointer to drawing status */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* window is not open */
	}
	dsp = &Gv_draw;
	dsp->ds_wsp = wsp;
	dsp->ds_sgp = (symbgen *)m_find(MR_SGEN, wsp->iw_symb);
	dsp->ds_flags = 0;

	/*
	 * Remove mouse pointer if necessary.
	 */
	if ((Gv_mpnt.pd_flags & PD_OLAP) == 0) {
		v_mpover();
	}
	if (wsp->iw_stat & MPOVER) {
		dsp->ds_flags |= DS_MPON;
	}

	/*
	 * Remove any inverted icon in this window.
	 */
	if (Gv_inv.inv_wn == wn && Gv_inv.inv_flg != OFF) {
		dsp->ds_flags |= DS_INVON;
	}

	/*
	 * Remove symbol cursor if necessary.
	 */
	if (Gv_wtol[wn] == 0) {
		dsp->ds_flags |= DS_CURON;
	}

	return(wn);
}	/* end of v_pdraw() */



/*
 * End drawing.
 */

void
v_edraw()
{
	Register struct	drawstat *dsp;	/* pointer to drawing status */

	dsp = &Gv_draw;
	if (dsp->ds_flags & DS_DRRDY) {
		if (dsp->ds_flags & DS_CURON) {
			v_curon();
		}
		if (dsp->ds_flags & DS_INVON) {
			v_invicon();
			Gv_inv.inv_flg = ON;
		}
		if (dsp->ds_flags & DS_MPON) {
			v_mpon();
		}
#ifdef BLINK
		v_onblnk();
#endif BLINK
	}

	return;
}	/* end of v_edraw() */
