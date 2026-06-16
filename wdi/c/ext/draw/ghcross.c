/* ghcross.c */

/*
 * Get the position and size of the haircross mouse pointer. If the haircross
 * is not enabled, all parameters are set to zeros.
 */

/* 1987-10-07, Peter Andersson, Diab Data AB */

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
v_ghcross(xp, yp, wp, hp)
int	*xp;	/* x coordinate of lower left corner of haircross area */
int	*yp;	/* y coordinate of lower left corner of haircross area */
int	*wp;	/* x size of haircross area */
int	*hp;	/* y size of haircross area */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	if ((wsp->iw_stat & HCROSS) == 0) {
		*xp = 0;
		*yp = 0;
		*wp = 0;
		*hp = 0;
	}
	else {
		*xp = wsp->iw_hcr.r_o.p_x;
		*yp = wsp->iw_hcr.r_o.p_y;
		*wp = wsp->iw_hcr.r_c.p_x - wsp->iw_hcr.r_o.p_x + 1;
		*hp = wsp->iw_hcr.r_c.p_y - wsp->iw_hcr.r_o.p_y + 1;
	}

	return(DRW_OK);
}	/* end of v_ghcross() */
