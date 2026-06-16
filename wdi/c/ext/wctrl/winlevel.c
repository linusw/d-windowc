/* winlevel.c */

/*
 * This file contains functions to change the level of a window.
 */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_wlevel()
 *	wlevsup()
 *	updhlev()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/macros.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	wlevsup(register iwindow *, register int);
static	int	updhlev(register iwindow *, int, int);

#else  /* NOT __STDC__ */

static	void	wlevsup();
static	int	updhlev();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Change level of a window. If the given window is the topmost window it
 * is moved to the bottom. If it is not on the top, the window is moved to
 * the top.
 */

int
v_wlevel(wn)
int	wn;		/* window number */
{
	Register iwindow *wsp;		/* pointer to window status */
	Register iwindow *wsp2;		/* pointer to window status */
	Register int	 i;		/* loop index */
	Register int	 fromlev;	/* move from 'fromlev' */
	Register int	 tolev;		/* to 'tolev' */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* window not open */
	}
	if (wsp->iw_flags & W_SPEC) {
		return(V_SPEC);		/* cannot move SPECIAL window */
	}

	/*
	 * Find out which window to move.
	 */
	if (Gv_nnswin > 1) {
		if ((fromlev = Gv_wtol[wn]) == 0) {

			/*
			 * Move window to the bottom.
			 */
			if (wsp->iw_flags & W_LOCK) {
				return(V_LORO);		/* window is locked */
			}
			tolev = Gv_nnswin - 1;
			if (wsp->iw_flags & W_NOVER) {
				for (i = 1 ; i < Gv_nnswin ; i++) {
					if (v_ovrlp(&wsp->iw_anb,
					    &((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]))->iw_ab) != 0) {
						return(V_LORO);
					}
				}
			}
		}
		else {

			/*
			 * Move window to the top.
			 */
			tolev = 0;
			for (i = 0 ; i < fromlev ; i++) {
				wsp2 = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
				if (wsp2->iw_flags & W_LOCK) {
					return(V_LORO);		/* window is locked */
				}
				if (wsp2->iw_flags & W_NOVER) {
					if (v_ovrlp(&wsp->iw_ab, &wsp2->iw_anb) != 0) {
						return(V_LORO);
					}
				}
			}
		}

		/*
		 * It is OK to change the level.
		 */
		wlevsup(wsp, tolev);
	}

	return(wn);
}	/* end of v_wlevel() */



/*
 * This function moves the window whose status is pointed to by 'wsp' to the
 * given level. It is supposed that the window is open and that it is OK to
 * move the window without overlapping any window with the W_NOVER flag set,
 * etc.
 */

static void
wlevsup(wsp, newlev)
Register iwindow *wsp;		/* pointer to window status */
Register int	 newlev;	/* level to move window to */
{
	Register int	 i;		  /* loop index */
	Register int	 tmp;		  /* temporary and loop index */
	Register int	 lev;		  /* level of window */
	Register int	 n1;		  /* help variable */
	Register int	 wnt;		  /* temporary window number */
	Register winpart *wrp;		  /* pointer to rectangles */
	Register winpart *wrp1;		  /* temporary pointer */
	int		 twn;		  /* window number of new top window */
	int		 ntwn;		  /* window number of old top window */
	int		 (*topact)();	  /* moved to top report function */
	int		 (*ntopact)();	  /* moved from top report function */
	char		 ovrlp[MAXWINS];  /* overlap flags */
	char		 chflgs[MAXWINS]; /* window changed flags */

	lev = Gv_wtol[wsp->iw_wn];
	if (newlev == lev) {
		return;		/* do not need to do anything */
	}

	for (i = 0 ; i < MAXWINS ; i++) {
		chflgs[i] = NO;
	}
	topact = NULL;
	ntopact = NULL;

	if (newlev < lev) {		/* if move to higher level */

		/*
		 * Move all the windows affected one level down.
		 */
		for (i = lev - 1 ; i >= newlev ; i--) {
			tmp = Gv_ltow[i];
			Gv_wtol[tmp]++;
			Gv_ltow[i+1] = tmp;
		}
		Gv_wtol[wsp->iw_wn] = newlev;
		Gv_ltow[newlev] = wsp->iw_wn;

#ifdef BLINK
		/*
		 * Stop symbol cursor blink.
		 */
		v_offblnk();
#endif BLINK

		/*
		 * Remove the mouse pointer.
		 */
		v_mpoff();

		/*
		 * Restore any inverted icon.
		 */
		v_invoff();

		/*
		 * Split the moved window.
		 */
		v_wsplit(wsp->iw_wn);

		/*
		 * Split all the rectangles belonging to windows that
		 * previously were on a higher level than the moved window.
		 */
		wrp = &Gv_work.wa_wpt[0];
		for (i = newlev + 1 ; i <= lev ; i++) {
			wnt = Gv_ltow[i];
			v_cpyrect(wnt);
			n1 = tmp = Gv_rcnt[wnt];
			wrp1 = wrp;
			while (--tmp >= 0) {
				n1 = v_rsplit(wsp, wrp, wrp1++, wrp + n1);
			}
			tmp = v_rmcon(wrp, n1);
			v_visible(wnt, wrp, tmp);
			v_rplrect(wnt, tmp);
			ovrlp[i] = v_ovrlp(&wsp->iw_ab, &((iwindow *)m_find(MR_WINDOW, wnt))->iw_anb);
		}

		if (newlev == 0) {

			/*
			 * Alter the old level zero header to normal video (if
			 * the flags says so).
			 */
			twn = wsp->iw_wn;
			ntwn = Gv_ltow[1];
			wrp = (winpart *)((iwindow *)m_find(MR_WINDOW, ntwn));
			v_dsphdr((iwindow *)wrp, ON);
			topact = wsp->iw_topact;
			ntopact = ((iwindow *)wrp)->iw_ntopact;
		}

		/*
		 * Remove the cursor.
		 */
		v_curoff();

		/*
		 * Make sure all the bitmap save areas for windows that becomes
		 * overlapped by the moved window are up to date.
		 */
		for (i = newlev + 1 ; i <= lev ; i++) {
			if (ovrlp[i] != 0) {
				v_bmupd1((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]));
			}
		}

		/*
		 * Update the moved window.
		 */
		if (updhlev(wsp, lev, newlev) != 0) {
			chflgs[wsp->iw_wn] = YES;
		}
		v_dsphdr(wsp, ON);
	}	/* if (newlev < lev) */

	else {		/* move window to lower level */

		/*
		 * Determine which windows are overlapped by the window to
		 * move.
		 */
		i = MAXWINS - 1;	/* first clear all the flags */
		do {
			ovrlp[i] = 0;
		} while (--i >= 0);

		n1 = 0;
		for (i = lev + 1 ; i <= newlev ; i++) {
			tmp = Gv_ltow[i];
			wrp = (winpart *)((iwindow *)m_find(MR_WINDOW, tmp));
			ovrlp[tmp] = v_ovrlp(&wsp->iw_ab, &((iwindow *)wrp)->iw_ab);
			n1 += v_ovrlp(&wsp->iw_anb, &((iwindow *)wrp)->iw_ab);
		}

		/*
		 * Adjust the level-to-window and window-to-level mapping
		 * arrays.
		 */
		for (i = lev ; i < newlev ; i++) {
			Gv_wtol[Gv_ltow[i]=Gv_ltow[i+1]]--;
		}
		Gv_ltow[newlev] = wsp->iw_wn;
		Gv_wtol[wsp->iw_wn] = newlev;

#ifdef BLINK
		/*
		 * Stop symbol cursor blink.
		 */
		v_offblnk();
#endif BLINK

		/*
		 * Remove the mouse pointer.
		 */
		v_mpoff();

		/*
		 * Restore any inverted icon.
		 */
		v_invoff();

		/*
		 * Split all the windows which were on lower levels than the
		 * moved window (and on higher levels than the new level for
		 * the moved window), but only if a window was overlapped by
		 * the moved window.
		 */
		for (i = 0 ; i < MAXWINS ; i++) {
			if (ovrlp[i] != 0) {
				v_wsplit(i);
			}
		}
		v_wsplit(wsp->iw_wn);	/* split the moved window */

		if (lev == 0) {

			/*
			 * Alter the header on the old level zero window to
			 * non-inverse (or what the flags says).
			 */
			v_dsphdr(wsp, ON);
		}

		/*
		 * Remove the cursor.
		 */
		v_curoff();

		/*
		 * Update the bitmap save area for the moved window if any new
		 * window now will overlap it.
		 */
		if (n1 != 0) {
			v_bmupd1(wsp);
		}

		/*
		 * Rewrite all the newly split windows, except the moved
		 * window.
		 */
		for (i = 0 ; i < MAXWINS ; i++) {
			if (ovrlp[i] != 0) {

				/*
				 * If window was split, update it.
				 */
				if (v_updwin(i, wsp->iw_wn) != 0) {
					chflgs[i] = YES;
				}
			}
		}

		if (lev == 0) {

			/*
			 * Alter the header of the new top level window to
			 * inverse (if the flags says so).
			 */
			twn = Gv_ltow[0];
			ntwn = wsp->iw_wn;
			ntopact = wsp->iw_ntopact;
			wsp = (iwindow *)m_find(MR_WINDOW, twn);
			topact = wsp->iw_topact;
			v_dsphdr(wsp, ON);

		}

	}	/* else */

	/*
	 * Turn on the cursor again.
	 */
	v_curon();

	/*
	 * Invert an icon if we are pointing to one.
	 */
	v_iconchk();

	/*
	 * Restore the mouse pointer.
	 */
	v_chkmpon();

#ifdef BLINK
	/*
	 * Enable text cursor blink again.
	 */
	v_onblnk();
#endif BLINK

	/*
	 * Update the overlap flags for all the non-special windows.
	 */
	for (i = 0 ; i < Gv_nnswin ; i++) {
		wsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
		wsp->iw_flags &= ~W_OVRLP;
		for (n1 = 0 ; n1 < i ; n1++) {
			if (v_ovrlp(&((iwindow *)m_find(MR_WINDOW, Gv_ltow[n1]))->iw_ab,
				    &wsp->iw_anb) != 0) {
				wsp->iw_flags |= W_OVRLP;
				break;
			}
		}
	}
	Gv_mpnt.pd_flags &= ~PD_OLAP;

	/*
	 * Inform all windows of the change.
	 */
	v_chinfo(&chflgs[0]);

	/*
	 * Report the level change.
	 */
	if (topact != NULL) {
		(*topact)(twn);
	}
	if (ntopact != NULL) {
		(*ntopact)(ntwn);
	}

	return;
}	/* end of wlevsup() */



/*
 * This function is used to rewrite the parts of a window which becomes visible
 * when it has been moved to a higher level.
 * This function returns a non-zero value if any part of the window had to be
 * rewritten.
 */

static int
updhlev(wsp, oldlev, newlev)
Register iwindow *wsp;		/* pointer to status of changed window */
int		 oldlev;	/* old level of window */
int		 newlev;	/* new level of window */
{
	Register iwindow *wsp2;	/* pointer to window status */
	Register winpart *wrp;	/* pointer to window parts */
	Register winpart *wrp1;	/* pointer to window parts */
	Register iwindow *wsp3;	/* pointer to window status */
	Register int	 nrect;	/* rectangle count */
	Register int	 i;	/* loop index */
	Register int	 j;	/* loop index */
	Register int	 n;	/* temporary rectangle count */
	Register int	 npart;	/* number of rewritten rectangles */

	npart = 0;

	for (i = oldlev ; i > newlev ; i--) {
		wsp2 = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
		if (v_ovrlp(&wsp->iw_ab, &wsp2->iw_ab) != 0) {

			/*
			 * The changed window was overlapped by this window.
			 * Compute the area which was overlapped.
			 */
			wrp = &Gv_work.wa_wpt[0];
			wrp->wp_b.r_o.p_x = MAX(wsp->iw_ab.r_o.p_x, wsp2->iw_ab.r_o.p_x);
			wrp->wp_b.r_c.p_x = MIN(wsp->iw_ab.r_c.p_x, wsp2->iw_ab.r_c.p_x);
			wrp->wp_b.r_o.p_y = MAX(wsp->iw_ab.r_o.p_y, wsp2->iw_ab.r_o.p_y);
			wrp->wp_b.r_c.p_y = MIN(wsp->iw_ab.r_c.p_y, wsp2->iw_ab.r_c.p_y);
			nrect = 1;

			/*
			 * Now split the obtained rectangle by overlaying it
			 * with all windows on higher levels than the window
			 * on level 'i' (except the window we are updating).
			 */
			for (j = i - 1 ; j >= 0 ; j--) {
				wsp3 = (iwindow *)m_find(MR_WINDOW, Gv_ltow[j]);
				if (wsp3 != wsp) {
					wrp1 = wrp;
					n = nrect;
					while (--n >= 0) {
						nrect = v_rsplit(wsp3, wrp, wrp1++, wrp + nrect);
					}

					/*
					 * Concatenate and remove empty parts.
					 */
					nrect = v_rmcon(wrp, nrect);
				}
			}

			/*
			 * Compute additional data.
			 */
			v_visible(wsp->iw_wn, wrp, nrect);

			/*
			 * Update the obtained parts.
			 */
			while (--nrect >= 0) {
				v_drwbord(wsp, wrp->wp_b.r_o.p_x, wrp->wp_b.r_c.p_x,
					  wrp->wp_b.r_o.p_y, wrp->wp_b.r_c.p_y);
				if (wrp->wp_flg & B_NOTEMPTY) {
					npart++;
					if (wsp->iw_flags & W_SBMAP) {
						v_rewrit(wsp, wrp);
					}
					else if (wsp->iw_flags & W_STEXT) {
						v_trewrit(wsp, wrp);
					}
					else {
						v_clrwin(wsp, wrp->wp_nb.r_o.p_x, wrp->wp_nb.r_c.p_x,
							 wrp->wp_nb.r_o.p_y, wrp->wp_nb.r_c.p_y, ~0);
					}
				}

				/*
				 * Next part.
				 */
				wrp++;
			}
		}
	}

	return(npart);
}	/* end of updhlev() */
