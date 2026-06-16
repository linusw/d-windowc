/* scpp.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the current pattern pointer for the window currently drawn into.
 */

#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_scpp(ppx, ppy)
Register int	ppx;	/* current pattern pointer - x */
Register int	ppy;	/* current pattern pointer - y */
{
	Register iwindow *wsp;		/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;

	/*
	 * Check if the given point is legal.
	 */
	if ((pix_d)ppx < wsp->iw_psp.p_x || (pix_d)ppx > wsp->iw_pep.p_x ||
	    (pix_d)ppy < wsp->iw_psp.p_y || (pix_d)ppy > wsp->iw_pep.p_y) {
		return(DRW_ERR);
	}

	/*
	 * The point is ok.
	 */
	wsp->iw_cpp.p_x = ppx;
	wsp->iw_cpp.p_y = ppy;
	wsp->iw_prc0 = Ptncoord(ppx, ppy);

	return(DRW_OK);
}	/* end of v_scpp() */
