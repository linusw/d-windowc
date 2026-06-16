/* scarea.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the clipping area.
 */

#include	<tvdi.h>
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
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;

	/*
	 * If the x size is zero the width of the clipping area is the whole
	 * screen.
	 */
	if (xsize == 0) {
		xsize = gt_hw.fg_usr.cf_scsz.s_x;
		x = 0;
	}

	/*
	 * If the y size is zero the height of the clipping area is the whole
	 * screen.
	 */
	if (ysize == 0) {
		ysize = gt_hw.fg_usr.cf_scsz.s_y;
		y = 0;
	}

	/*
	 * Check that the parameters are legal.
	 */
	if (x < 0 || y < 0 || xsize <= 0 || ysize <= 0 ||
	    x + xsize > gt_hw.fg_usr.cf_scsz.s_x || y + ysize > gt_hw.fg_usr.cf_scsz.s_y) {
		return(DRW_ERR);
	}

	/*
	 * The parameters are ok.
	 */
	tsp->t_clar.r_o.p_x = x;
	tsp->t_clar.r_o.p_y = y;
	tsp->t_clar.r_c.p_x = x + xsize - 1;
	tsp->t_clar.r_c.p_y = y + ysize - 1;

	return(DRW_OK);
}	/* end of v_scarea() */
