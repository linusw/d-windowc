/* cpst.c */

/* 1985-09-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Function used by v_wopen() and v_walter() to copy data from the received
 * structure to the internal one and also doing some calculations.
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
v_cpst(wsp, virtp, windp, bdp)
Register	iwindow *wsp;	/* structure to update */
srect			*virtp;	/* pointer to location and size of virtual screen */
Register	srect	*windp;	/* pointer to location and size of window */
Register struct	borddst	*bdp;	/* pointer to border data */
{
	Register word	bordf;	/* border data flags */
	Register word	bpres;	/* present boxes flags */
	Register pix_d	mscrw;	/* min width for scroll boxes to be present */

	wsp->iw_vir.r_o = virtp->r_o;
	wsp->iw_win = *windp;
	wsp->iw_anb.r_o.p_x = wsp->iw_vir.r_o.p_x + wsp->iw_win.r_o.p_x;
	wsp->iw_anb.r_o.p_y = wsp->iw_vir.r_o.p_y + wsp->iw_win.r_o.p_y;
	wsp->iw_anb.r_c.p_x = wsp->iw_anb.r_o.p_x + wsp->iw_win.r_s.s_x - 1;
	wsp->iw_anb.r_c.p_y = wsp->iw_anb.r_o.p_y + wsp->iw_win.r_s.s_y - 1;
	wsp->iw_ab.r_o.p_x = wsp->iw_anb.r_o.p_x - bdp->bd_left;
	wsp->iw_ab.r_o.p_y = wsp->iw_anb.r_o.p_y - bdp->bd_down;
	wsp->iw_ab.r_c.p_x = wsp->iw_anb.r_c.p_x + bdp->bd_right;
	wsp->iw_ab.r_c.p_y = wsp->iw_anb.r_c.p_y + bdp->bd_up;
	wsp->iw_bwsiz.s_x = wsp->iw_ab.r_c.p_x - wsp->iw_ab.r_o.p_x + 1;
	wsp->iw_bwsiz.s_y = wsp->iw_ab.r_c.p_y - wsp->iw_ab.r_o.p_y + 1;

	/*
	 * Now find out which boxes and indicators are present in the border.
	 */
	bordf = wsp->iw_brdflg;
	bpres = wsp->iw_boxes & ~(BXI_HIND | BXI_VIND);
	if ((bordf & BD_ULC) == 0) {
		bpres &= ~BX_CLOS;
	}
	if ((bordf & BD_URC) == 0) {
		bpres &= ~BX_MOVE;
	}
	if ((bordf & BD_DRC) == 0) {
		bpres &= ~BX_SIZE;
	}
	mscrw = 2 * Gv_hw.fg_usr.cf_lbsz + 5 + Gv_hw.fg_2dlbw;
	if (bpres & BX_VSCR) {
		if ((bordf & BD_RIGHT) == 0 || wsp->iw_bwsiz.s_y < mscrw ||
		    wsp->iw_vir.r_s.s_y == wsp->iw_win.r_s.s_y) {
			bpres &= ~BX_VSCR;
		}
		else {
			bpres |= BXI_VIND;
		}
	}
	if (bpres & BX_HSCR) {
		if ((bordf & BD_DOWN) == 0 || wsp->iw_bwsiz.s_x < mscrw ||
		    wsp->iw_vir.r_s.s_x == wsp->iw_win.r_s.s_x) {
			bpres &= ~BX_HSCR;
		}
		else {
			bpres |= BXI_HIND;
		}
	}
	wsp->iw_bpres = bpres;

	return;
}	/* end of v_cpst() */
