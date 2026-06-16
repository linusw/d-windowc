/* sgincr.c */

/* 1985-10-24, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function changes the x and y symbol increment (the increment after
 * writing one character) for the window we are currently drawing in.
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
v_sgincr(xincr, yincr)
pix_d	xincr;		/* increment in x direction */
pix_d	yincr;		/* increment in y direction */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	if (wsp->iw_flags & W_STEXT) {
		return(DRW_ERR);	/* cannot change increment */
	}

	/*
	 * This is not a text window so we are allowed to change
	 * the symbol increment.
	 */
	wsp->iw_fincr.s_x = xincr;
	wsp->iw_fincr.s_y = yincr;

	return(DRW_OK);
}	/* end of v_sgincr() */
