/* mvmous.c */

/*
 * Function used to move the mouse pointer to another position inside a
 * window. It is possible to move the pointer if the following things are
 * fulfilled:
 *
 *   - The window is the top level window.
 *   - The old position is inside the window or inside the window border.
 *   - The new position is inside the window.
 *
 * V_NOTOPN is returned if the window is not open, V_ILPARA if any of the
 * above things are not fulfilled, or the window number if the move was
 * successful.
 * If the move was successful, the mouse position coordinate is updated
 * to contain the absolute new psoition on the screen.
 */

/* 1987-09-16, Peter Andersson, Diab Data AB */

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


int
v_mvmous(wn, xp, yp)
int	wn;		/* window number */
int	*xp;		/* pointer to new x coordinate relative the virtual screen */
int	*yp;		/* pointer to new y coordinate relative the virtual screen */
{
	Register iwindow *wsp;		/* pointer to internal window status */
	Register pix_d	 x;		/* x coordinate */
	Register pix_d	 y;		/* y coordinate */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);
	}
	if (Gv_wtol[wn] == 0) {

		/*
		 * Test if the old position is inside the window or the
		 * window border.
		 */
		x = Gv_mpnt.pd_mpos.p_x;
		y = Gv_mpnt.pd_mpos.p_y;
		if (x >= wsp->iw_ab.r_o.p_x && x <= wsp->iw_ab.r_c.p_x &&
		    y >= wsp->iw_ab.r_o.p_y && y <= wsp->iw_ab.r_c.p_y) {

			/*
			 * Test if the new position is inside the window.
			 */
			x = *xp + wsp->iw_vir.r_o.p_x;
			y = *yp + wsp->iw_vir.r_o.p_y;
			if (x >= wsp->iw_anb.r_o.p_x && x <= wsp->iw_anb.r_c.p_x &&
			    y >= wsp->iw_anb.r_o.p_y && y <= wsp->iw_anb.r_c.p_y) {

				/*
				 * It is OK to move the mouse.
				 */
				v_mousch(M_MOVE, x, y);
				*xp = x;
				*yp = y;
				return(wn);
			}
		}
	}

	return(V_ILPARA);
}	/* end of v_mvmous() */
