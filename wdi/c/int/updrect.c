/* updrect.c */

/* 1985-09-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Update the window 'wnu' on the screen when the rectangle pointed to by
 * 'wrp' has been removed or changed level.
 * This is done by first computing the area of 'wnu' which become visible when
 * the rectangle was removed and then restore the possible bitmap or text
 * contents in the area.
 * The background can also be updated by using the window number MAXWINS for
 * 'wnu'.
 * The function returns a non-zero value if any part of the window had to be
 * rewritten.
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
v_updrect(wnu, wrp)
Register int	 wnu;		/* window to update */
Register winpart *wrp;		/* pointer to rectangles */
{
	Register winpart *wrp1;		/* pointer to rectangles */
	Register iwindow *wsp;		/* pointer to window status */
	Register int	 nrect;		/* number of rectangles */
	Register int	 i;		/* loop index */
	Register int	 n;		/* help variable */
	Register int	 npart;		/* number of non-empty window parts */

	/*
	 * Split the rectangle by overlaying it with windows on higher levels
	 * than 'wnu'.
	 */
	nrect = 1;			/* initially it is 1 rectangle */
	i = Gv_wtol[wnu];
	while (--i >= 0) {
		wrp1 = wrp;
		n = nrect;
		while (--n >= 0) {
			nrect = v_rsplit((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]), wrp, wrp1++, wrp + nrect);
		}

		/*
		 * Concatenate rectangles and then remove all rectangles of
		 * zero area.
		 */
		nrect = v_rmcon(wrp, nrect);
	}
	if (wnu != MAXWINS) {			/* not for background */
		v_visible(wnu, wrp, nrect);	/* compute additional data */
	}

	/*
	 * Clear or rewrite all the obtained rectangles.
	 */
	npart = 0;
	if (wnu == MAXWINS) {
		while (--nrect >= 0) {
			v_clrbgr(wrp++);
		}
	}
	else {
		wsp = (iwindow *)m_find(MR_WINDOW, wnu);
		while (--nrect >= 0) {
			if (wrp->wp_flg & B_NOTEMPTY) {

				/*
				 * This window part is non-empty.
				 */
				npart++;
				if (wsp->iw_flags & W_SBMAP) {

					/*
					 * Rewrite the window part.
					 */
					v_rewrit(wsp, wrp);
				}
				else if (wsp->iw_flags & W_STEXT) {

					/*
					 * Rewrite the text of the window part.
					 */
					v_trewrit(wsp, wrp);
				}
				else {

					/*
					 * Clear the window part.
					 */
					v_clrwin(wsp, wrp->wp_nb.r_o.p_x, wrp->wp_nb.r_c.p_x,
						 wrp->wp_nb.r_o.p_y, wrp->wp_nb.r_c.p_y, ~0);
				}
			}
			wrp++;		/* next window part */
		}
	}

	return(npart);
}	/* end of v_updrect() */
