/* clrwin.c */

/* 1985-09-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function clears the part of the window indicated by the arguments using
 * the current background colour for the window.
 * Only those areas which are visible in window whose status is pointed to by
 * 'wsp' are cleared (the border is not cleared).
 * Note: To clear the whole visible part of a window, it is ok to specify the
 * whole screen.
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
v_clrwin(wsp, left, right, down, up, mask)
Register iwindow *wsp;		/* pointer to internal window status */
Register pix_d	 left;		/* left abs. pixel coord. of rect. to clear */
Register pix_d	 right;		/* right coordinate */
pix_d		 down;		/* lower coordinate */
pix_d		 up;		/* upper coordinate */
col_t		 mask;		/* mask indicating which bitplanes to clear */
{
	Register winpart *wrp;		/* pointer to window parts */
	Register pix_d	 left1;		/* left side of next rectangle */
	Register pix_d	 right1;	/* right side of next rectangle */
	Register pix_d	 down1;		/* lower side of next rectangle */
	Register pix_d	 up1;		/* upper side of next rectangle */
	int		 n;		/* number of window parts */

	n = Gv_rcnt[wsp->iw_wn];
	wrp = Gv_wpp[wsp->iw_wn];

	/*
	 * Go through all the window parts and execute a fill on each of them.
	 */
	while (--n >= 0) {
		if (wrp->wp_flg & B_NOTEMPTY) {
			left1 = wrp->wp_nb.r_o.p_x;
			if (left1 < left) {
				left1 = left;
			}
			right1 = wrp->wp_nb.r_c.p_x;
			if (right1 > right) {
				right1 = right;
			}
			if (left1 <= right1) {
				down1 = wrp->wp_nb.r_o.p_y;
				if (down1 < down) {
					down1 = down;
				}
				up1 = wrp->wp_nb.r_c.p_y;
				if (up1 > up) {
					up1 = up;
				}
				if (down1 <= up1) {

					/*
					 * Fill this part.
					 */
					v_afrct(left1, right1, down1, up1, (word)wsp->iw_cbcol, mask);
				}
			}
		}

		/*
		 * Next window part.
		 */
		wrp++;
	}

	return;
}	/* end of v_clrwin() */
