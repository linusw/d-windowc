/* updwin.c */

/* 1985-09-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Update the window 'wnu' on the screen when the window 'wnr' has been
 * removed or been moved to a lower level.
 * This is done by first computing the area of 'wnu' which became visible when
 * 'wnr' was removed and then restore the bitmap in the area.
 * The background can also be updated by using the window number MAXWINS for
 * 'wnu'.
 * Note that this routine assumes that 'wnr' really overlapped 'wnu' and it
 * will produce garbage if that was not the case.
 * The function returns a non-zero value if any part of the window had to be
 * rewritten.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/macros.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_updwin(wnu, wnr)
Register int	wnu;	/* window to update */
int		wnr;	/* removed window */
{
	Register iwindow *wspu;	/* pointer to wnu window status structure */
	Register iwindow *wspr;	/* pointer to wnr window status structure */
	Register winpart *wrp;	/* pointer into temporary rectangle group */

	wspr = (iwindow *)m_find(MR_WINDOW, wnr);
	wrp = &Gv_work.wa_wpt[0];
	if (wnu == MAXWINS) {		/* if update background */
		wrp->wp_b = wspr->iw_ab;
	}
	else {
		wspu = (iwindow *)m_find(MR_WINDOW, wnu);
		wrp->wp_b.r_o.p_x = MAX(wspr->iw_ab.r_o.p_x, wspu->iw_ab.r_o.p_x);
		wrp->wp_b.r_c.p_x = MIN(wspr->iw_ab.r_c.p_x, wspu->iw_ab.r_c.p_x);
		wrp->wp_b.r_o.p_y = MAX(wspr->iw_ab.r_o.p_y, wspu->iw_ab.r_o.p_y);
		wrp->wp_b.r_c.p_y = MIN(wspr->iw_ab.r_c.p_y, wspu->iw_ab.r_c.p_y);

		/*
		 * Draw the border and insert the header for the window.
		 */
		v_drwbord(wspu, wrp->wp_b.r_o.p_x, wrp->wp_b.r_c.p_x, wrp->wp_b.r_o.p_y, wrp->wp_b.r_c.p_y);
		v_ldsphdr(wspu, ON, wrp->wp_b.r_o.p_x, wrp->wp_b.r_c.p_x,
			  wrp->wp_b.r_o.p_y, wrp->wp_b.r_c.p_y);
	}

	/*
	 * Update the window 'wnu' when overlayed by the rectangle pointed to
	 * by 'wrp'.
	 */
	return(v_updrect(wnu, wrp));
}	/* end of v_updwin() */
