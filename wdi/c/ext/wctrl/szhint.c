/* szhint.c */

/*
 * This function is used to set the desired relation-ship between window width
 * and height when the window is changed using the mouse.
 */

/* 1987-10-08, Peter Andersson, Diab Data AB */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_szhint(wn, width, height)
int		wn;		/* window number */
Register int	width;		/* "width" and "height" gives the relation-ship */
Register int	height;		/* between the desired width and height */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);
	}
	if (width < 0 || width > wsp->iw_vir.r_s.s_x ||
	    height < 0 || height > wsp->iw_vir.r_s.s_y) {
		return(V_ILPARA);
	}
	else if (width == 0 || height == 0) {
		wsp->iw_stat &= ~SZHINT;
	}
	else {
		wsp->iw_stat |= SZHINT;
		wsp->iw_hint.s_x = width;
		wsp->iw_hint.s_y = height;
	}

	return(wn);
}	/* end of v_szhint() */
