/* gmouse.c */

/* 1985-10-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function returns the current position of the mouse pointer for the
 * window currently drawn in.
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
v_gmouse(xp, yp)
int	*xp;	/* pointer to x position */
int	*yp;	/* pointer to y position */
{
	Register iwindow *wsp;	/* pointer to internal window status */
	Register int	 pos;	/* position */

	wsp = Gv_draw.ds_wsp;

	/*
	 * Compute x position of mouse for the window.
	 */
	pos = Gv_mpnt.pd_mpos.p_x - wsp->iw_vir.r_o.p_x;
	if (pos < 0) {
		pos = 0;
	}
	else if (pos >= wsp->iw_vir.r_s.s_x) {
		pos = wsp->iw_vir.r_s.s_x - 1;
	}
	*xp = pos;

	/*
	 * Compute y position of mouse for the window.
	 */
	pos = Gv_mpnt.pd_mpos.p_y - wsp->iw_vir.r_o.p_y;
	if (pos < 0) {
		pos = 0;
	}
	else if (pos >= wsp->iw_vir.r_s.s_y) {
		pos = wsp->iw_vir.r_s.s_y - 1;
	}
	*yp = pos;

	return(DRW_OK);
}	/* end of v_gmouse() */
