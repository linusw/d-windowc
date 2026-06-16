/* pwinno.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Return a pointer to the internal window status structure for the window
 * which the mouse pointer is pointing to, or NULL if it is pointing to the
 * background.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

iwindow *
v_pwinno()
{
	Register pix_d	 x;	/* x position of mouse pointer */
	Register pix_d	 y;	/* y position of mouse pointer */
	Register int	 i;	/* loop index */
	Register iwindow *wsp;	/* pointer to window status */

	x = Gv_mpnt.pd_mpos.p_x;
	y = Gv_mpnt.pd_mpos.p_y;
	for (i = 0 ; i < Gv_nwin ; i++) {
		wsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
		if (x >= wsp->iw_ab.r_o.p_x && x <= wsp->iw_ab.r_c.p_x &&
		    y >= wsp->iw_ab.r_o.p_y && y <= wsp->iw_ab.r_c.p_y) {
			return(wsp);
		}
	}

	return(NULL);
}	/* end of v_pwinno() */
