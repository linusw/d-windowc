/* wstat.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Get the status for a window.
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

int
v_wstat(wn, winp)
int		wn;		/* window number */
Register window	*winp;		/* pointer to structure to fill in */
{
	Register iwindow *wsp;	/* pointer to internal window status */
	Register col_t	 cmask;	/* used to extract colour number */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* window is not open */
	}
	cmask = Gv_hw.fg_usr.cf_colrs - 1;

	/*
	 * Fill in the structure.
	 */
	winp->w_virt = wsp->iw_vir;
	winp->w_wind = wsp->iw_win;
	winp->w_bcolr = wsp->iw_bcol & cmask;
	winp->w_fcolr = wsp->iw_fcol & cmask;
	winp->w_cbcolr = wsp->iw_cbcol & cmask;
	winp->w_cfcolr = wsp->iw_cfcol & cmask;
	winp->w_invmsk = wsp->iw_invmsk & cmask;
	winp->w_border = wsp->iw_border;
	winp->w_symbl = wsp->iw_symb;
	winp->w_boxes = wsp->iw_boxes;
	winp->w_flags = wsp->iw_flags & ~W_TXTSZ;

	return(wn);
}	/* end of v_wstat() */
