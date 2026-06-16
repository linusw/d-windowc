/* haircross.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Enable or disable haircross mouse pointer.
 * The haircross is disabled if the x or y size is zero.
 */

#include	<tvdi.h>
#include	<tvdidraw.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_hcross(x, y, xsize, ysize)
int		x;	/* x coordinate of lower left corner of haircross area */
int		y;	/* y coordinate of lower left corner of haircross area */
Register int	xsize;	/* x size of haircross area */
Register int	ysize;	/* y size of haircross area */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */
	Register pix_d	 xc;	/* x coordinate of upper right corner of haircross area */
	Register pix_d	 yc;	/* y coordinate of upper right corner of haircross area */

	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	tsp = &gt_ts;
	if (xsize == 0 || ysize == 0) {

		/*
		 * Disable haircross.
		 */
		tsp->t_stat &= ~HCROSS;
	}
	else {
		xc = x + xsize - 1;
		yc = y + ysize - 1;
		if (x < 0 || y < 0 || xsize < 0 || ysize < 0 ||
		    xc > gt_hw.fg_scm1.s_x || yc > gt_hw.fg_scm1.s_y) {
			return(DRW_ERR);	/* illegal parameters */
		}
		tsp->t_hcr.r_o.p_x = x;
		tsp->t_hcr.r_o.p_y = y;
		tsp->t_hcr.r_c.p_x = xc;
		tsp->t_hcr.r_c.p_y = yc;
		tsp->t_stat |= HCROSS;
	}

	return(DRW_OK);
}	/* end of v_hcross() */
