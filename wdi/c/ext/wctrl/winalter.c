/* winalter.c */

/*
 * This file contains functions used when altering a window, i.e. change size,
 * change location, or scroll a window.
 */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_walter()
 *	altupd()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	int	altupd(register int, register int);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	int	altupd();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function alters a window.
 * On entry the pointer argument must point to a structure containing data
 * for the altered window.
 */

int
v_walter(wn, winp)
Register int	wn;		/* window number */
Register window	*winp;		/* data for the alteration */
{
	Register int	 i;		  /* loop index */
	Register int	 tmp;		  /* temporary */
	Register int	 xt;		  /* help variable */
	Register int	 lev;		  /* level of window to move */
	Register iwindow *wsp;		  /* pointer to window to alter */
	Register iwindow *wsp2;		  /* temp. window pointer */
	Register winpart *wrp;		  /* pointer to rectangle group */
	struct	borddst	 *bdp;		  /* pointer to border data */
	char		 ovrlp[MAXWINS];  /* window overlapped flags */
	char		 ovrlp2[MAXWINS];

	lev = Gv_wtol[wn];
	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);
	}

	/*
	 * Check if the virtual screen and the window will fit on the physical
	 * screen.
	 */
	bdp = &Gv_bordat[wsp->iw_border];	/* point to border data */
	winp->w_virt.r_s = wsp->iw_vir.r_s;
	if ((tmp = v_cksize(&winp->w_virt, &winp->w_wind, bdp)) != 0) {
		return(tmp);	/* window does not fit */
	}

	if (winp->w_wind.r_s.s_x <= 0 || winp->w_wind.r_s.s_y <= 0 ||
	    winp->w_wind.r_o.p_x < 0 || winp->w_wind.r_o.p_y < 0) {
		return(V_ILPARA);	/* illegal parameter */
	}
	if ((wsp->iw_flags & W_ALLSCR) && (winp->w_virt.r_s.s_x != winp->w_wind.r_s.s_x ||
	     winp->w_virt.r_s.s_y != winp->w_wind.r_s.s_y)) {
		return(V_ALLSCR);	/* whole virtual screen must be visible */
	}

	/*
	 * Compute the absolute position of the window after the move.
	 */
	wrp = &Gv_wpt1r[0];
	wrp->wp_nb.r_o.p_x = winp->w_virt.r_o.p_x + winp->w_wind.r_o.p_x;
	wrp->wp_nb.r_c.p_x = wrp->wp_nb.r_o.p_x + winp->w_wind.r_s.s_x - 1;
	wrp->wp_nb.r_o.p_y = winp->w_virt.r_o.p_y + winp->w_wind.r_o.p_y;
	wrp->wp_nb.r_c.p_y = wrp->wp_nb.r_o.p_y + winp->w_wind.r_s.s_y - 1;
	wrp->wp_b.r_o.p_x = wrp->wp_nb.r_o.p_x - bdp->bd_left;
	wrp->wp_b.r_c.p_x = wrp->wp_nb.r_c.p_x + bdp->bd_right;
	wrp->wp_b.r_o.p_y = wrp->wp_nb.r_o.p_y - bdp->bd_down;
	wrp->wp_b.r_c.p_y = wrp->wp_nb.r_c.p_y + bdp->bd_up;

	if (wsp->iw_ab.r_o.p_x != wrp->wp_b.r_o.p_x || wsp->iw_ab.r_o.p_y != wrp->wp_b.r_o.p_y ||
	    wsp->iw_ab.r_c.p_x != wrp->wp_b.r_c.p_x || wsp->iw_ab.r_c.p_y != wrp->wp_b.r_c.p_y) {

		/*
		 * The position and/or the size has changed.
		 */
		if (wsp->iw_flags & W_NOMOVE) {
			return(V_NOMOVE);	/* window must not be moved */
		}

		/*
		 * If the moved window has the W_NOVER flag set, check that it
		 * will not be overlapped when it has been moved.
		 */
		if (wsp->iw_flags & W_NOVER) {
			for (i = 0 ; i < lev ; i++) {
				if (v_ovrlp(&wrp->wp_nb,
				    &((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]))->iw_ab) != 0) {
					return(V_LORO);	/* window will be overlapped */
				}
			}
		}

		/*
		 * Check that the moved window does not overlap any window
		 * with the W_NOVER flag set.
		 * Also set flags for all windows overlapped by the window
		 * to move.
		 */
		for (i = lev + 1 ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			wsp2 = (iwindow *)m_find(MR_WINDOW, tmp);
			ovrlp[tmp] = 0;
			if (v_ovrlp(&wrp->wp_b, &wsp2->iw_anb) != 0) {
				if (wsp2->iw_flags & W_NOVER) {
					return(V_LORO);
				}
				ovrlp[tmp] |= BITPOS(0);
			}
			if (v_ovrlp(&wrp->wp_b, &wsp2->iw_ab) != 0) {
				ovrlp[tmp] |= BITPOS(1);
			}
			ovrlp2[tmp] = v_ovrlp(&wsp->iw_ab, &wsp2->iw_ab);
		}

#ifdef BLINK
		/*
		 * Stop text cursor blink.
		 */
		v_offblnk();
#endif BLINK

		/*
		 * Remove the mouse pointer.
		 */
		v_mpoff();

		/*
		 * Restore a possible inverted icon.
		 */
		v_invoff();

		/*
		 * Remove the symbol cursor.
		 */
		v_curoff();

		/*
		 * Make sure that the bitmap save areas for the windows which
		 * will be overlapped by the moved window are up to date.
		 */
		for (i = lev + 1 ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			if (ovrlp[tmp] & BITPOS(0)) {
				v_bmupd1((iwindow *)m_find(MR_WINDOW, tmp));
			}
		}
		v_bmupd1(wsp);	/* update bitmap save area for the moved window */

		/*
		 * Now we know that it is OK to move the window. Update the
		 * internal window status structure, but first save the old
		 * absolute location of the window.
		 */
		wrp->wp_b = wsp->iw_ab;
		v_cpst(wsp, &winp->w_virt, &winp->w_wind, bdp);

		/*
		 * Split the moved window.
		 */
		v_wsplit(wn);

		/*
		 * Split all the windows which are on lower levels than the
		 * moved window, but only if they were overlapped before and/
		 * or after the move.
		 */
		for (i = lev + 1 ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			if (ovrlp[tmp] != 0 || ovrlp2[tmp] != 0) {
				v_wsplit(tmp);
			}
		}

		v_wsplit(MAXWINS);		/* split the background */

		/*
		 * Update the screen.
		 */
		xt = v_rmcon(wrp, v_rsplit(wsp, wrp, wrp, wrp + 1));

		/*
		 * Update the background.
		 */
		altupd(MAXWINS, xt);

		for (i = 0 ; i < MAXWINS ; i++) {
			ovrlp[i] = NO;
		}

		/*
		 * Rewrite or clear the moved window.
		 */
		v_drwbord(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);
		v_dsphdr(wsp, ON);
		i = Gv_rcnt[wn];
		wrp = Gv_wpp[wn];
		tmp = 0;
		while (--i >= 0) {
			if (wrp->wp_flg & B_NOTEMPTY) {
				tmp++;
				if (wsp->iw_flags & W_SBMAP) {
					v_rewrit(wsp, wrp);
				}
				else if (wsp->iw_flags & W_STEXT) {
					v_trewrit(wsp, wrp);
				}
			}
			wrp++;
		}
		if ((wsp->iw_flags & (W_SBMAP | W_STEXT)) == 0) {
			v_clrwin(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y, ~0);
		}
		if (tmp != 0) {
			ovrlp[wn] = YES;
		}

		/*
		 * Turn on the symbol cursor again.
		 */
		v_curon();

		/*
		 * Update all the windows on lower levels than the moved one.
		 */
		for (i = lev + 1 ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			if (ovrlp2[tmp] != 0) {
				if (altupd(tmp, xt) != 0) {
					ovrlp[tmp] = YES;
				}
			}
		}

		/*
		 * Update the overlap flags for all the windows which are on
		 * the same and lower levels than the moved one.
		 */
		for (i = lev ; i < Gv_nwin ; i++) {
			wsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
			wsp->iw_flags &= ~W_OVRLP;
			for (tmp = 0 ; tmp < i ; tmp++) {
				if (v_ovrlp(&((iwindow *)m_find(MR_WINDOW, Gv_ltow[tmp]))->iw_ab,
				    &wsp->iw_anb) != 0) {
					wsp->iw_flags |= W_OVRLP;
				}
			}
		}

		/*
		 * Check if an icon shall be inverted.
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
		 * Clear flag indicating that which windows that are
		 * overlapped by the mouse pointer has been computed.
		 */
		Gv_mpnt.pd_flags &= ~PD_OLAP;

		/*
		 * Inform the windows of the change.
		 */
		v_chinfo(&ovrlp[0]);
	}	/* end of if location or size has changed */

	/*
	 * If just the visible part of the viritual screen has changed, just
	 * do some updating and rewrite the contents of the window.
	 */
	else if (wsp->iw_win.r_o.p_x != winp->w_wind.r_o.p_x ||
		 wsp->iw_win.r_o.p_y != winp->w_wind.r_o.p_y) {

#ifdef BLINK
		/*
		 * Stop text cursor blink.
		 */
		v_offblnk();
#endif BLINK

		/*
		 * Remove the mouse pointer.
		 */
		v_mpoff();

		/*
		 * Restore a possible inverted icon.
		 */
		v_invoff();

		/*
		 * Remove the symbol cursor.
		 */
		v_curoff();

		/*
		 * Make sure the bitmap save area for the window is up to date.
		 */
		v_bmupd1(wsp);

		/*
		 * Update the internal window status structure.
		 */
		v_cpst(wsp, &winp->w_virt, &winp->w_wind, bdp);

		i = Gv_rcnt[wn];
		wrp = Gv_wpp[wn];
		v_visible(wn, wrp, i);

		/*
		 * Rewrite the visible indicators.
		 */
		v_dspind(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);

		/*
		 * Clear or rewrite the whole window.
		 */
		tmp = 0;
		while (--i >= 0) {
			if (wrp->wp_flg & B_NOTEMPTY) {
				tmp++;
				if (wsp->iw_flags & W_SBMAP) {
					v_rewrit(wsp, wrp);
				}
				else if (wsp->iw_flags & W_STEXT) {
					v_trewrit(wsp, wrp);
				}
			}
			wrp++;
		}
		if ((wsp->iw_flags & (W_SBMAP | W_STEXT)) == 0) {
			v_clrwin(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y, ~0);
		}

		/*
		 * Turn symbol cursor on again.
		 */
		v_curon();

		/*
		 * Check if an icon shall be inverted.
		 */
		v_iconchk();

		/*
		 * Restore the mouse pointer.
		 */
		v_mpon();

#ifdef BLINK
		/*
		 * Enable symbol cursor blink again.
		 */
		v_onblnk();
#endif BLINK

		/*
		 * Inform the window of the change if necessary.
		 */
		if (tmp != 0 && wsp->iw_chngact != NULL) {
			(*(wsp->iw_chngact))(wn);
		}
	}

	return(wn);
}	/* end of v_walter() */



/*
 * Function used by v_walter() to update a window or the background on the
 * screen.
 * A non-zero value is returned if any part of the window had to be rewritten.
 */

static int
altupd(wn, n)
Register int	wn;		/* window to update */
Register int	n;		/* # of rectangles to overlay window wn */
{
	Register iwindow *wsp;	/* window status structure */
	Register winpart *wrp;	/* pointer to rectangle group */
	Register winpart *wrp1;	/* pointer to rectangle group */
	Register int	 npart;	/* number of rewritten window parts */

	if (wn != MAXWINS) {
		wsp = (iwindow *)m_find(MR_WINDOW, wn);
	}
	wrp = &Gv_work.wa_wpt[0];
	wrp1 = &Gv_wpt1r[0];
	npart = 0;

	while (--n >= 0) {
		wrp->wp_b = wrp1->wp_b;
		wrp1++;
		if (wn != MAXWINS) {		/* if not background */
			if (wrp->wp_b.r_o.p_x < wsp->iw_ab.r_o.p_x) {
				wrp->wp_b.r_o.p_x = wsp->iw_ab.r_o.p_x;
			}
			if (wrp->wp_b.r_c.p_x > wsp->iw_ab.r_c.p_x) {
				wrp->wp_b.r_c.p_x = wsp->iw_ab.r_c.p_x;
			}
			if (wrp->wp_b.r_o.p_y < wsp->iw_ab.r_o.p_y) {
				wrp->wp_b.r_o.p_y = wsp->iw_ab.r_o.p_y;
			}
			if (wrp->wp_b.r_c.p_y > wsp->iw_ab.r_c.p_y) {
				wrp->wp_b.r_c.p_y = wsp->iw_ab.r_c.p_y;
			}

			/*
			 * Draw border.
			 */
			v_drwbord(wsp, wrp->wp_b.r_o.p_x, wrp->wp_b.r_c.p_x,
				  wrp->wp_b.r_o.p_y, wrp->wp_b.r_c.p_y);
			v_ldsphdr(wsp, ON, wrp->wp_b.r_o.p_x, wrp->wp_b.r_c.p_x,
				  wrp->wp_b.r_o.p_y, wrp->wp_b.r_c.p_y);
		}
		npart += v_updrect(wn, wrp);	/* update one rectangle */
	}

	return(npart);
}	/* end of altupd() */
