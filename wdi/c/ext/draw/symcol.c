/* symcol.c */

/* 1986-02-26, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set new foreground and background colours to use when writing symbols in
 * the window.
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

int
v_symcol(bcol, fcol)
col_t	bcol;		/* background colour */
col_t	fcol;		/* foreground colour */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	wsp->iw_sbcol = (*Gv_trcol)(bcol);
	wsp->iw_sfcol = (*Gv_trcol)(fcol);
	if (wsp->iw_stat & SPECOMOD) {
		wsp->iw_msbcol = wsp->iw_sbcol;
		wsp->iw_msfcol = wsp->iw_sfcol;
	}
	else {
		wsp->iw_msbcol = (*Gv_trcol)(wsp->iw_sbcol & wsp->iw_bmask);
		wsp->iw_msfcol = (*Gv_trcol)(wsp->iw_sfcol & wsp->iw_bmask);
	}

	return(DRW_OK);
}	/* end of v_symcol() */
