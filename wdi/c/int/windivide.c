/* windivide.c */

/*
 * This file contains low level routines to divide a window into visible
 * parts (rectangles).
 */

/*
 * Functions in this file:
 *	v_wsplit()
 *	v_rmcon()
 *	v_rsplit()
 *	v_visible()
 *	v_ovrlp()
 *	v_cpyrect()
 *	v_rplrect()
 */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */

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



/*
 * Split the visible part of a window into rectangles which are not overlayed
 * by other windows.
 * Also the background can be split by this routine by using the window number
 * MAXWINS.
 */

void
v_wsplit(wn)
Register int	wn;		/* window to split */
{
	Register int	 i;	/* loop index */
	Register int	 nrect;	/* resulting rectangle count */
	Register int	 n;	/* counter */
	Register iwindow *wsp;	/* pointer to window status structure */
	Register winpart *wrp;	/* pointer to rectangle group */
	Register winpart *wrp1;	/* temp. pointer to rectangle group */

	/*
	 * Initialize the first element of the rectangle group to be the whole
	 * window to be split, or the whole screen if it is the background.
	 */
	nrect = 1;
	wrp = &Gv_work.wa_wpt[0];
	if (wn != MAXWINS) {		/* if not background */
		wsp = (iwindow *)m_find(MR_WINDOW, wn);
		wrp->wp_b = wsp->iw_ab;
	}
	else {
		wrp->wp_b.r_o.p_x = 0;
		wrp->wp_b.r_c.p_x = Gv_hw.fg_scm1.s_x;
		wrp->wp_b.r_o.p_y = 0;
		wrp->wp_b.r_c.p_y = Gv_hw.fg_scm1.s_y;
	}

	/*
	 * Split the window into smaller rectangles.
	 */
	i = Gv_wtol[wn];
	while (--i >= 0) {
		wrp1 = wrp;
		wsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
		n = nrect;
		while (--n >= 0) {
			nrect = v_rsplit(wsp, wrp, wrp1++, wrp + nrect);
		}

		/*
		 * Concatenate rectangles and remove all rectangles of zero
		 * area.
		 */
		nrect = v_rmcon(wrp, nrect);
	}
	if (wn != MAXWINS) {
		v_visible(wn, wrp, nrect);	/* compute additional data */
	}
	v_rplrect(wn, nrect);			/* replace old rectangles */

	return;
}	/* end of v_wsplit() */



/*
 * Try to concatenate rectangles and then remove all rectangles of zero area.
 * The number of rectangles left when the zero area ones have been removed is
 * returned.
 * WARNING: THIS FUNCTION USES STRUCTURE ASSIGNMENT.
 */

/*
 * Macro to check if a rectangle is of non-zero area.
 */

#define	NONZERORECT(r)	((r)->wp_b.r_o.p_x <= (r)->wp_b.r_c.p_x && (r)->wp_b.r_o.p_y <= (r)->wp_b.r_c.p_y)

int
v_rmcon(rgp, nrect)
Register winpart *rgp;		/* pointer to rectangle group */
Register int	 nrect;		/* no. of rectangles in group */
{
	Register int	 i;		/* loop index */
	Register int	 j;		/* loop index */
	Register winpart *wrp1;		/* pointer used for copying */
	Register winpart *wrp2;		/* pointer used for copying */

	/*
	 * First try to concatenate rectangles.
	 */
	wrp1 = rgp;
	i = nrect;
	while (--i >= 0) {
		if (NONZERORECT(wrp1)) {
			wrp2 = rgp;
			j = nrect;
			while (--j >= 0) {
				if (wrp1->wp_b.r_c.p_y + 1 == wrp2->wp_b.r_o.p_y && NONZERORECT(wrp2) &&
				    wrp1->wp_b.r_o.p_x == wrp2->wp_b.r_o.p_x &&
				    wrp1->wp_b.r_c.p_x == wrp2->wp_b.r_c.p_x) {
					wrp1->wp_b.r_c.p_y = wrp2->wp_b.r_c.p_y;	/* concatenate */
					wrp2->wp_b.r_c.p_x = -1;	/* make other zero area */
				}
				wrp2++;
			}
		}
		wrp1++;
	}

	/*
	 * Remove all windows of zero area.
	 */
	i = 0;
	while (i < nrect) {
		if (NONZERORECT(rgp)) {

			/*
			 * Non-zero area rectangle.
			 */
			rgp++;
			i++;
		}
		else {

			/*
			 * Zero area rectangle, remove it.
			 */
			nrect--;
			*rgp = *--wrp1;		/**** WARNING ****/
		}
	}

	return(nrect);
}	/* end of v_rmcon() */



/*
 * This function splits a rectangle pointed to by 'rsp' into smaller
 * rectangles if it is overlayed by the window pointed to by 'wsp'.
 * The new number of rectangles in the rectangle group is returned.
 * A rectangle is a whole window or a piece of a window obtained by an earlier
 * call to this function.
 *
 * In the function the x,y coordinates for the corners of the rectangle
 * and the window are as follows:
 *
 *       lr,ur              rr,ur        lw,uw              rw,uw
 *         ####################            ####################
 *         #                  #            #                  #
 *         #                  #            #                  #
 *         #    RECTANGLE     #            #     WINDOW       #
 *         #                  #            #                  #
 *         #                  #            #                  #
 *         ####################            ####################
 *       lr,dr              rr,dr        lw,dw              rw,dw
 *
 *
 * Note that it is possible that some of the new rectangles obtained will
 * have an empty area. These empty areas can be removed when the decomposition
 * of a window into rectangles is complete.
 */

/*
 * Some constants.
 */
#define		UP_LEFT		(1 << 0)
#define		UP_RIGHT	(1 << 1)
#define		LOW_LEFT	(1 << 2)
#define		LOW_RIGHT	(1 << 3)

int
v_rsplit(wsp, rgp, rsp, rfp)
Register iwindow *wsp;	/* pointer to window status */
winpart		 *rgp;	/* pointer to base of rectangle group */
Register winpart *rsp;	/* pointer to rectangle to split */
Register winpart *rfp;	/* pointer to first free area after rectangles */
{
	Register pix_d	lw;	/* coordinate of left side of window */
	Register pix_d	rw;	/* coordinate of right side of window */
	Register pix_d	uw;	/* coordinate of upper side of window */
	Register pix_d	dw;	/* coordinate of lower (down) side of window */
	Register pix_d	lr;	/* coordinate of left side of rectangle */
	Register pix_d	rr;	/* coordinate of right side of rectangle */
	Register pix_d	ur;	/* coordinate of upper side of rectangle */
	Register pix_d	dr;	/* coordinate of lower (down) side of rectangle */
	int		flags;	/* corners inside flags */


	/*
	 * Load the coordinates of the sides of the rectangle.
	 */
	lr = rsp->wp_b.r_o.p_x;
	dr = rsp->wp_b.r_o.p_y;
	rr = rsp->wp_b.r_c.p_x;
	ur = rsp->wp_b.r_c.p_y;

	/*
	 * If it is a zero area rectangle the following code may not work, so
	 * don't execute it in that case.
	 */
	if (lr <= rr && dr <= ur) {

		/*
		 * Load the coordinates of the sides of the window (including
		 * the border).
		 */
		lw = wsp->iw_ab.r_o.p_x;
		dw = wsp->iw_ab.r_o.p_y;
		rw = wsp->iw_ab.r_c.p_x;
		uw = wsp->iw_ab.r_c.p_y;

		/*
		 * Check which of the corners of the window are inside the
		 * rectangle.
		 *
		 * Lower left or right corner of the window inside the
		 * rectangle?
		 */
		flags = 0;
		if (dw >= dr && dw <= ur) {
			if (lw >= lr && lw <= rr) {
				flags = LOW_LEFT;
			}
			if (rw >= lr && rw <= rr) {
				flags |= LOW_RIGHT;
			}
		}

		/*
		 * Upper left or right corner of the window inside the
		 * rectangle?
		 */
		if (uw >= dr && uw <= ur) {
			if (lw >= lr && lw <= rr) {
				flags |= UP_LEFT;
			}
			if (rw >= lr && rw <= rr) {
				flags |= UP_RIGHT;
			}
		}

		/*
		 * Now the behaviour depends on how many corners there were
		 * inside the rectangle.
		 */
		switch (flags) {
		case 0:				/* no corners inside */

			/*
			 * In this case we have to obtain more information.
			 * To do so we have to count how many of the corners of
			 * the rectangle that are inside the window.
			 * Note that 'flags' is 0 here.
			 *
			 * Lower left or right corner of the rectangle inside
			 * the window?
			 */
			if (dr >= dw && dr <= uw) {
				if (lr >= lw && lr <= rw) {
					flags = LOW_LEFT;
				}
				if (rr >= lw && rr <= rw) {
					flags |= LOW_RIGHT;
				}
			}

			/*
			 * Upper left or right corner of the rectangle inside
			 * the window?
			 */
			if (ur >= dw && ur <= uw) {
				if (lr >= lw && lr <= rw) {
					flags |= UP_LEFT;
				}
				if (rr >= lw && rr <= rw) {
					flags |= UP_RIGHT;
				}
			}

			/*
			 * Now check which case it is.
			 */
			switch (flags) {
			case 0:				/* no corners inside */

				/*
				 * If it is 0 two possibilities exist:
				 * 1) There is no overlay or
				 * 2) The rectangle and the window are placed
				 *    in a cross-like formation.
				 * To check if it is a cross-like formation,
				 * check if any of the horizontal sides of the
				 * window intersects a vertical side of the
				 * rectangle or vice versa.
				 */
				if (lw <= lr && rw >= lr && dr <= dw && ur >= dw) {

					/*
					 * The vertical sides of the rectangle
					 * are intersected.
					 */
					rfp->wp_b.r_o.p_x = lr;
					rfp->wp_b.r_c.p_x = rr;
					rfp->wp_b.r_o.p_y = ++uw;
					(rfp++)->wp_b.r_c.p_y = ur;

					rsp->wp_b.r_c.p_y = --dw;
				}
				else if (dw <= dr && uw >= dr && lr <= lw && rr >= lw) {

					/*
					 * The horizontal sides of the
					 * rectangle are intersected.
					 */
					rfp->wp_b.r_o.p_x = ++rw;
					rfp->wp_b.r_c.p_x = rr;
					rfp->wp_b.r_o.p_y = dr;
					(rfp++)->wp_b.r_c.p_y = ur;

					rsp->wp_b.r_c.p_x = --lw;
				}

				break;

#ifdef SHOULD_NOT_HAPPEN
			case UP_LEFT:			/* 1 corner inside */
			case UP_RIGHT:
			case LOW_LEFT:
			case LOW_RIGHT:

				/*
				 * One corner inside should not occur because
				 * in this case there is also one corner of the
				 * window inside the rectangle.
				 */
				panic("rsplit: Error, impossible case occured!\n");
				break;
#endif SHOULD_NOT_HAPPEN

			/*
			 * If two corners inside, one of the sides of the
			 * rectangle is overlayed. Remove that side.
			 */
			case UP_RIGHT | LOW_RIGHT:
				rsp->wp_b.r_c.p_x = --lw;	/* remove right side */
				break;

			case UP_LEFT | LOW_LEFT:
				rsp->wp_b.r_o.p_x = ++rw;	/* remove left side */
				break;

			case UP_LEFT | UP_RIGHT:
				rsp->wp_b.r_c.p_y = --dw;	/* remove upper side */
				break;

			case LOW_LEFT | LOW_RIGHT:
				rsp->wp_b.r_o.p_y = ++uw;	/* remove lower side */
				break;

			/*
			 * If 4 corners inside the window, the rectangle is
			 * completely overlayed by the window. Remove it.
			 */
			case UP_LEFT | UP_RIGHT | LOW_LEFT | LOW_RIGHT:

				/*
				 * This will make the width of the window
				 * < 0, and we can therefore remove it later.
				 */
				rsp->wp_b.r_c.p_x = -1;
				break;
			}	/* end of inner switch body */

			break;

		/*
		 * If 1 corner inside rectangle, it shall be split into two new
		 * rectangles.
		 */
		case LOW_LEFT:
			rsp->wp_b.r_o.p_y = dw;
			rsp->wp_b.r_c.p_x = --lw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = dr;
			(rfp++)->wp_b.r_c.p_y = --dw;
			break;

		case LOW_RIGHT:
			rsp->wp_b.r_o.p_y = dw;
			rsp->wp_b.r_o.p_x = ++rw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = dr;
			(rfp++)->wp_b.r_c.p_y = --dw;
			break;

		case UP_LEFT:
			rsp->wp_b.r_c.p_y = uw;
			rsp->wp_b.r_c.p_x = --lw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = ++uw;
			(rfp++)->wp_b.r_c.p_y = ur;
			break;

		case UP_RIGHT:
			rsp->wp_b.r_c.p_y = uw;
			rsp->wp_b.r_o.p_x = ++rw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = ++uw;
			(rfp++)->wp_b.r_c.p_y = ur;
			break;

		/*
		 * If 2 corners inside the rectangle, the rectangle shall be
		 * split into 3 rectangles.
		 */
		case LOW_RIGHT | UP_RIGHT:
			rfp->wp_b.r_o.p_x = ++rw;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = dw;
			(rfp++)->wp_b.r_c.p_y = uw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = ++uw;
			(rfp++)->wp_b.r_c.p_y = ur;

			rsp->wp_b.r_c.p_y = --dw;
			break;

		case LOW_LEFT | UP_LEFT:
			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = --lw;
			rfp->wp_b.r_o.p_y = dw;
			(rfp++)->wp_b.r_c.p_y = uw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = ++uw;
			(rfp++)->wp_b.r_c.p_y = ur;

			rsp->wp_b.r_c.p_y = --dw;
			break;

		case UP_LEFT | UP_RIGHT:
			rfp->wp_b.r_o.p_x = ++rw;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = dr;
			(rfp++)->wp_b.r_c.p_y = uw;

			rsp->wp_b.r_c.p_x = --lw;
			rsp->wp_b.r_c.p_y = uw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = ++uw;
			(rfp++)->wp_b.r_c.p_y = ur;
			break;

		case LOW_LEFT | LOW_RIGHT:
			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = --lw;
			rfp->wp_b.r_o.p_y = dw;
			(rfp++)->wp_b.r_c.p_y = ur;

			rfp->wp_b.r_o.p_x = ++rw;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = dw;
			(rfp++)->wp_b.r_c.p_y = ur;

			rsp->wp_b.r_c.p_y = --dw;
			break;

		/*
		 * If 4 corners inside the rectangle, the whole window is
		 * inside the rectangle. The rectangle shall therefore be
		 * split into 4 rectangles.
		 */
		case UP_LEFT | UP_RIGHT | LOW_LEFT | LOW_RIGHT:
			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = --lw;
			rfp->wp_b.r_o.p_y = dw;
			(rfp++)->wp_b.r_c.p_y = uw;

			rfp->wp_b.r_o.p_x = ++rw;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = dw;
			(rfp++)->wp_b.r_c.p_y = uw;

			rfp->wp_b.r_o.p_x = lr;
			rfp->wp_b.r_c.p_x = rr;
			rfp->wp_b.r_o.p_y = ++uw;
			(rfp++)->wp_b.r_c.p_y = ur;

			rsp->wp_b.r_c.p_y = --dw;
			break;

		}		/* end of outer switch body */

	}	/* if (lr <= rr && dr <= ur) */

	return(rfp - rgp);
}	/* end of v_rsplit() */



/*
 * Compute the area of the rectangles, excluding the border, and set a flag to
 * indicate if anything is left of the rectangle when the border is removed.
 */

void
v_visible(wn, wrp, nrect)
int		 wn;		/* window number */
Register winpart *wrp;		/* pointer to rectangle group */
int		 nrect;		/* # of rectangles in rectangle group */
{
	Register iwindow *wsp;		/* pointer to window status structure */
	Register pix_d	 side;		/* side of the rectangle not including border */

	wsp = (iwindow *)m_find(MR_WINDOW, wn);

	while (--nrect >= 0) {
		wrp->wp_flg = 0;
		side = wrp->wp_b.r_o.p_x;
		if (side < wsp->iw_anb.r_o.p_x) {
			side = wsp->iw_anb.r_o.p_x;
			wrp->wp_flg = B_LEFT;
		}
		wrp->wp_nb.r_o.p_x = side;	/* left side excluding border */

		side = wrp->wp_b.r_c.p_x;
		if (side > wsp->iw_anb.r_c.p_x) {
			side = wsp->iw_anb.r_c.p_x;
			wrp->wp_flg |= B_RIGHT;
		}
		wrp->wp_nb.r_c.p_x = side;	/* right side excluding border */

		side = wrp->wp_b.r_o.p_y;
		if (side < wsp->iw_anb.r_o.p_y) {
			side = wsp->iw_anb.r_o.p_y;
			wrp->wp_flg |= B_LOW;
		}
		wrp->wp_nb.r_o.p_y = side;	/* lower side excluding border */

		side = wrp->wp_b.r_c.p_y;
		if (side > wsp->iw_anb.r_c.p_y) {
			side = wsp->iw_anb.r_c.p_y;
			wrp->wp_flg |= B_UP;
		}
		wrp->wp_nb.r_c.p_y = side;	/* upper side excluding border */

		if (wrp->wp_nb.r_o.p_x <= wrp->wp_nb.r_c.p_x && wrp->wp_nb.r_o.p_y <= side) {
			wrp->wp_flg |= B_NOTEMPTY;	/* set flag indicating non-zero area */
		}
		wrp++;				/* next rectangle */
	}

	return;
}	/* end of v_visible() */



/*
 * Check if the rectangle pointed to by rp1 overlaps the rectangle pointed to
 * by rp2 or vice versa.
 * One is returned if overlapped, else zero.
 */

int
v_ovrlp(rp1, rp2)
Register rect	*rp1;
Register rect	*rp2;
{
	return(rp1->r_c.p_x >= rp2->r_o.p_x && rp1->r_o.p_x <= rp2->r_c.p_x &&
	       rp1->r_c.p_y >= rp2->r_o.p_y && rp1->r_o.p_y <= rp2->r_c.p_y);
}	/* end of v_ovrlp() */



/*
 * This function copies the rectangles for window wn to the temporary
 * area g_work.wpt[].
 * WARNING: THIS FUNCTION USES STRUCTURE ASSIGNMENT.
 */

void
v_cpyrect(wn)
int	wn;
{
	Register winpart *wrp1;
	Register winpart *wrp2;
	Register int	 n;		/* no. of rectangles */

	wrp1 = Gv_wpp[wn];
	wrp2 = &Gv_work.wa_wpt[0];
	n = Gv_rcnt[wn];
	while (--n >= 0) {
		*wrp2++ = *wrp1++;	/**** WARNING ****/
	}

	return;
}	/* end of v_cpyrect() */



/*
 * This function replaces the rectangles for a window with the rectangles in
 * the temporary area g_work.wpt[].
 * WARNING: THIS ROUTINE USES STRUCTURE ASSIGNMENT.
 */

void
v_rplrect(wn, cnt)
Register int	wn;	/* window to replace rectangles for */
Register int	cnt;	/* new number of rectangles */
{
	Register winpart *wrp;
	Register winpart *wrp1;
	Register winpart *wrp2;
	Register winpart **wrpp;	/* pointer to the g_wpp[] array */
	Register int	 i;		/* loop index */
	Register int	 n;		/* previous number of rectangles */
	Register int	 nm;		/* number of rectangles to move */
	Register int	 diff;		/* rectangle count difference */

	n = Gv_rcnt[wn];
	wrp = Gv_wpp[wn];
	nm = &Gv_wp[0] + Gv_rtot - wrp - n;	/* # of rectangles to move */
	diff = cnt - n;

	/*
	 * Update the pointers in the g_wpp[] array.
	 */
	wrpp = &Gv_wpp[0];
	for (i = 0 ; i <= MAXWINS ; i++) {
		if (*wrpp > wrp || (i != wn && *wrpp == wrp && Gv_rcnt[i] != 0)) {
			*wrpp += diff;
		}
		wrpp++;
	}

	if (cnt > n) {
		wrp1 = &Gv_wp[0] + Gv_rtot;
		wrp2 = wrp1 + diff;
		while (--nm >= 0) {
			*--wrp2 = *--wrp1;	/**** WARNING ****/
		}
	}
	else if (cnt < n) {
		wrp1 = wrp + n;
		wrp2 = wrp + cnt;
		while (--nm >= 0) {
			*wrp2++ = *wrp1++;	/**** WARNING ****/
		}
	}
	Gv_rcnt[wn] = cnt;	/* new rectangle count */
	Gv_rtot += diff;	/* new total rectangle count */
	wrp1 = &Gv_work.wa_wpt[0];
	while (--cnt >= 0) {
		*wrp++ = *wrp1++;		/**** WARNING ****/
	}

	return;
}	/* end of v_rplrect() */
