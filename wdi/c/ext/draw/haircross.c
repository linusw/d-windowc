/* haircross.c */

/* 1986-05-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Enable or disable haircross mouse pointer for the window currently
 * drawn in.
 * The haircross is disabled if the x or y size is zero.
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
v_hcross(x, y, xsize, ysize)
int		x;	/* x coordinate of lower left corner of haircross area */
int		y;	/* y coordinate of lower left corner of haircross area */
Register int	xsize;	/* x size of haircross area */
Register int	ysize;	/* y size of haircross area */
{
	Register iwindow *wsp;	/* pointer to internal window status */
	Register pix_d	 xc;	/* x coordinate of upper right corner of haircross area */
	Register pix_d	 yc;	/* y coordinate of upper right corner of haircross area */

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	wsp = Gv_draw.ds_wsp;
	if (xsize == 0 || ysize == 0) {

		/*
		 * Disable haircross.
		 */
		wsp->iw_stat &= ~HCROSS;
	}
	else {
		xc = x + xsize - 1;
		yc = y + ysize - 1;
		if (x < 0 || y < 0 || xsize < 0 || ysize < 0 ||
		    xc >= wsp->iw_vir.r_s.s_x || yc >= wsp->iw_vir.r_s.s_y) {
			return(DRW_ERR);	/* illegal parameters */
		}
		wsp->iw_hcr.r_o.p_x = x;
		wsp->iw_hcr.r_o.p_y = y;
		wsp->iw_hcr.r_c.p_x = xc;
		wsp->iw_hcr.r_c.p_y = yc;
		wsp->iw_stat |= HCROSS;
	}

	return(DRW_OK);
}	/* end of v_hcross() */
