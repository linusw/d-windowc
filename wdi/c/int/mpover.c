/* mpover.c */

/* 1985-10-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function sets a flag indicating that the window (excluding the border)
 * is overlapped by the mouse pointer if this is the case. This is repeated for
 * all currently open windows.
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

void
v_mpover()
{
	Register	iwindow	 *wsp;	/* pointer to window status */
	Register 	winpart	 *wrp;	/* pointer to window parts */
	Register struct	pntstruc *pdp;	/* mouse pointer data */
	Register	int	 i;	/* loop index */
	Register	int	 n;	/* counter */

	pdp = &Gv_mpnt;
	i = MAXWINS - 1;
	do {
		if ((wsp = (iwindow *)m_find(MR_WINDOW, i)) != NULL) {

			/*
			 * This window is open. Check if it is overlapped
			 * by the mouse pointer.
			 */
			wsp->iw_stat &= ~MPOVER;
			if (pdp->pd_flags & PD_HCROSS) {
				if (i == pdp->pd_wn) {
					wsp->iw_stat |= MPOVER;
				}
			}
			else {
				wrp = Gv_wpp[i];
				n = Gv_rcnt[i];
				while (--n >= 0) {
					if ((wrp->wp_flg & B_NOTEMPTY) &&
					    wrp->wp_nb.r_o.p_x <=
					    pdp->pd_area.r_o.p_x + pdp->pd_area.r_s.s_x &&
					    wrp->wp_nb.r_c.p_x >= pdp->pd_area.r_o.p_x &&
					    wrp->wp_nb.r_o.p_y <=
					    pdp->pd_area.r_o.p_y + pdp->pd_area.r_s.s_y &&
					    wrp->wp_nb.r_c.p_y >= pdp->pd_area.r_o.p_y) {
						wsp->iw_stat |= MPOVER;	/* it overlappes */
						break;
					}
					wrp++;		/* next rectangle */
				}
			}
		}
	} while (--i >= 0);

	/*
	 * Set flag indicating that we have computed which windows are
	 * overlapped by the mouse pointer.
	 */
	pdp->pd_flags |= PD_OLAP;

	return;
}	/* end of v_mpover() */
