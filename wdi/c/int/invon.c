/* invon.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Check if we are pointing into an icon area, and if so invert the area.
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
v_invon(wsp)
Register iwindow *wsp;	/* pointer to window status which mouse pointer points into */
{
	Register	pix_d	 x;	/* x coordinate of mouse pointer */
	Register	pix_d	 y;	/* y coordinate of mouse pointer */
	Register	iicon	 *iconp;/* pointer to icons */
	Register struct	invstruc *invp;	/* pointer to inverted icon data */

	x = Gv_mpnt.pd_mpos.p_x;
	y = Gv_mpnt.pd_mpos.p_y;
	invp = &Gv_inv;
	invp->inv_flg = OFF;	/* no icon's are supposed to be inverted */

	if (x >= wsp->iw_anb.r_o.p_x && x <= wsp->iw_anb.r_c.p_x &&
	    y >= wsp->iw_anb.r_o.p_y && y <= wsp->iw_anb.r_c.p_y) {
		iconp = (iicon *)m_find(MR_ICON, wsp->iw_wn);
		while (iconp != NULL) {
			if (((iconp->ii_flags & I_IEXBF) || iconp->ii_invmsk != 0) &&
			    ((iconp->ii_flags & I_LZERO) == 0 || Gv_wtol[wsp->iw_wn] == 0)) {
				invp->inv_area.r_o.p_x = wsp->iw_vir.r_o.p_x + iconp->ii_area.r_o.p_x;
				invp->inv_area.r_o.p_y = wsp->iw_vir.r_o.p_y + iconp->ii_area.r_o.p_y;
				invp->inv_area.r_c.p_x = invp->inv_area.r_o.p_x + iconp->ii_area.r_s.s_x - 1;
				invp->inv_area.r_c.p_y = invp->inv_area.r_o.p_y + iconp->ii_area.r_s.s_y - 1;
				if (x >= invp->inv_area.r_o.p_x && x <= invp->inv_area.r_c.p_x &&
				    y >= invp->inv_area.r_o.p_y && y <= invp->inv_area.r_c.p_y) {

					/*
					 * We are pointing into an icon which
					 * shall be inverted.
					 */
					invp->inv_wn = wsp->iw_wn;
					if (iconp->ii_flags & I_IEXBF) {
						invp->inv_msk = (*Gv_trcol)(wsp->iw_cbcol ^ wsp->iw_cfcol);
					}
					else {
						invp->inv_msk = iconp->ii_invmsk;
					}
					v_invicon();	/* invert the area */
					invp->inv_flg = ON;
					break;		/* exit while loop */
				}
			}
			iconp = (iicon *)m_fnext((char *)iconp);
		}
	}

	return;
}	/* end of v_invon() */
