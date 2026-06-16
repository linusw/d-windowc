/* scarea.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the clipping area for the window currently drawn into.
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
v_scarea(x, y, xsize, ysize)
Register int	x;	/* x coordinate of lower left corner of clipping area */
Register int	y;	/* y coordinate */
Register int	xsize;	/* width of clipping area */
Register int	ysize;	/* height of clipping area */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;

	/*
	 * If the x size is zero the width of the clipping area is the whole
	 * virtual screen.
	 */
	if (xsize == 0) {
		xsize = wsp->iw_vir.r_s.s_x;
		x = 0;
	}

	/*
	 * If the y size is zero the height of the clipping area is the whole
	 * virtual screen.
	 */
	if (ysize == 0) {
		ysize = wsp->iw_vir.r_s.s_y;
		y = 0;
	}

	/*
	 * Check that the parameters are legal.
	 */
	if (x < 0 || y < 0 || xsize <= 0 || ysize <= 0 ||
	    x + xsize > wsp->iw_vir.r_s.s_x || y + ysize > wsp->iw_vir.r_s.s_y) {
		return(DRW_ERR);
	}

	/*
	 * The parameters are ok.
	 */
	wsp->iw_clar.r_o.p_x = x;
	wsp->iw_clar.r_o.p_y = y;
	wsp->iw_clar.r_c.p_x = x + xsize - 1;
	wsp->iw_clar.r_c.p_y = y + ysize - 1;

	return(DRW_OK);
}	/* end of v_scarea() */
