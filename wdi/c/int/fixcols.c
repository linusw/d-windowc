/* fixcols.c */

/* 1986-07-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function adjusts the values of all colours when the graphic operation
 * mode has changed.
 */

#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_fixcols(opm)
Register int	opm;	/* new graphic operation mode */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	wsp->iw_stat &= ~BPLANES;
	if (wsp->iw_bmask != (col_t )~0 && opm == WD_ORPL) { /* Cast pm 890914 */
		wsp->iw_stat |= BPLANES;	/* we must clear first */
	}
	wsp->iw_stat &= ~SPECOMOD;
	if (opm == WD_OCEQ || opm == WD_OCNE || opm == WD_OCLT || opm == WD_OCGT) {
		wsp->iw_stat |= SPECOMOD;	/* special graphic operation mode */
	}
	if (wsp->iw_bmask == (col_t )~0 || (wsp->iw_stat & SPECOMOD)) { /* Cast pm 890914 */
		wsp->iw_mcbcol = wsp->iw_cbcol;
		wsp->iw_mcfcol = wsp->iw_cfcol;
		wsp->iw_msbcol = wsp->iw_sbcol;
		wsp->iw_msfcol = wsp->iw_sfcol;
	}
	else {
		wsp->iw_mcbcol = (*Gv_trcol)(wsp->iw_cbcol & wsp->iw_bmask);
		wsp->iw_mcfcol = (*Gv_trcol)(wsp->iw_cfcol & wsp->iw_bmask);
		wsp->iw_msbcol = (*Gv_trcol)(wsp->iw_sbcol & wsp->iw_bmask);
		wsp->iw_msfcol = (*Gv_trcol)(wsp->iw_sfcol & wsp->iw_bmask);
	}

	return;
}	/* end of v_fixcols() */
