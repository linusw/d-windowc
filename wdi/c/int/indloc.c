/* indloc.c */

/*
 * This file contains functions to compute the center and the size of
 * the horizontal and vertical visible indicators.
 * The center of the indicator is returned and half the size is put at the
 * area where the supplied pointer points to.
 * The returned values are guaranteed to fit between the scroll boxes.
 */

/* 1986-01-26, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_hviloc()
 *	v_vviloc()
 */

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
 * The horizontal visible indicator.
 */

int
v_hviloc(wsp, szp)
Register iwindow *wsp;		/* pointer to internal window status */
int		 *szp;		/* where to put computed size */
{
	Register int	size;	/* size of indicator */
	Register int	center;	/* used to compute center of indicator */
	Register int	wsize;	/* total size of border part containing indicator */

	size = wsp->iw_bwsiz.s_x - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
	center = size * (wsp->iw_win.r_o.p_x + (unsigned)wsp->iw_win.r_s.s_x / 2);
	center /= wsp->iw_vir.r_s.s_x;
	size *= wsp->iw_win.r_s.s_x;
	size /= wsp->iw_vir.r_s.s_x;
	wsize = wsp->iw_bwsiz.s_x - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
	if (size > wsize) {
		size = wsize;
	}
	if ((size & 1) == 0) {
		size--;
	}
	if (size < 0) {
		size = 0;
	}
	size = (unsigned)size / 2;
	if (center < size) {
		center = size;
	}
	else if (center >= wsize - size) {
		center = wsize - size - 1;
	}
	*szp = size;

	return(center);
}	/* end of v_hviloc() */



/*
 * The vertical visible indicator.
 */

int
v_vviloc(wsp, szp)
Register iwindow *wsp;		/* pointer to internal window status */
int		 *szp;		/* where to put computed size */
{
	Register int	size;	/* size of indicator */
	Register int	center;	/* used to compute center of indicator */
	Register int	wsize;	/* total size of border part containing indicator */

	size = wsp->iw_bwsiz.s_y - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
	center = size * (wsp->iw_win.r_o.p_y + (unsigned)wsp->iw_win.r_s.s_y / 2);
	center /= wsp->iw_vir.r_s.s_y;
	size *= wsp->iw_win.r_s.s_y;
	size /= wsp->iw_vir.r_s.s_y;
	wsize = wsp->iw_bwsiz.s_y - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
	if (size > wsize) {
		size = wsize;
	}
	if ((size & 1) == 0) {
		size--;
	}
	if (size < 0) {
		size = 0;
	}
	size = (unsigned)size / 2;
	if (center < size) {
		center = size;
	}
	else if (center >= wsize - size) {
		center = wsize - size - 1;
	}
	*szp = size;

	return(center);
}	/* end of v_vviloc() */
