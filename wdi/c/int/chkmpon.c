/* chkmpon.c */

/* 1985-10-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * First find out which mouse pointer we shall use and then turn the mouse
 * pointer on.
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

void
v_chkmpon()
{
	Register	int	 wn;	/* window number */
	Register	iwindow	 *wsp;	/* pointer to internal window status */
	Register struct	pntstruc *pdp;	/* pointer to mouse pointer status */

	pdp = &Gv_mpnt;
	pdp->pd_wn = MAXWINS;
	if ((wsp = v_pwinno()) != NULL) {
		if (pdp->pd_mpos.p_x >= wsp->iw_anb.r_o.p_x &&
		    pdp->pd_mpos.p_x <= wsp->iw_anb.r_c.p_x &&
		    pdp->pd_mpos.p_y >= wsp->iw_anb.r_o.p_y &&
		    pdp->pd_mpos.p_y <= wsp->iw_anb.r_c.p_y) {
			pdp->pd_wn = wsp->iw_wn;
		}
	}

	/*
	 * Turn the mouse pointer on.
	 */
	v_mpon();

	return;
}	/* end of v_chkmpon() */
