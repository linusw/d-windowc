/* wclose.c */

/* 1985-09-06, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function removes (closes) a window.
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
v_wclose(wn)
Register int	wn;		/* window to remove */
{
	Register int	 lev;		  /* level of window to remove */
	Register int	 i;		  /* loop index */
	Register int	 j;		  /* loop index */
	Register int	 tmp;		  /* temporary */
	Register iwindow *wsp;		  /* pointer to window status */
	Register iwindow *twsp;		  /* temporary pointer */
	int		 (*topact)();	  /* window moved to top report */
	char		 olflgs[MAXWINS]; /* window overlapped flags */
	char		 chflgs[MAXWINS]; /* window changed flags */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) != NULL) {

		/*
		 * The window has been opened.
		 */
		lev = Gv_wtol[wn];

		/*
		 * Remove all icons for the window.
		 */
		v_rmicon(wn);

		/*
		 * Determine which windows are overlapped by the window we are
		 * going to remove.
		 */
		i = MAXWINS - 1;	/* first clear all the flags */
		do {
			olflgs[i] = 0;
		} while (--i >= 0);
		for (i = lev + 1 ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			olflgs[tmp] = v_ovrlp(&wsp->iw_ab, &((iwindow *)m_find(MR_WINDOW, tmp))->iw_ab);
		}

		/*
		 * Adjust the level-to-window and window-to-level mapping arrays.
		 */
		for (i = lev ; i < Gv_nwin ; i++) {	/* include the background */
			Gv_wtol[Gv_ltow[i]=Gv_ltow[i+1]]--;
		}

		/*
		 * Now we have one window less.
		 */
		Gv_nwin--;
		if ((wsp->iw_flags & W_SPEC) == 0) {
			Gv_nnswin--;	/* not a special window */
		}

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
		 * Remove a possible inverted icon.
		 */
		v_invoff();

		/*
		 * Split all the windows which were on lower levels than the
		 * removed one, but only if a window was overlapped by the
		 * removed window.
		 */
		for (i = lev ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			if (olflgs[tmp] != 0) {		/* if window was overlapped */
				v_wsplit(tmp);		/* split the window */
			}
		}
		v_wsplit(MAXWINS);	/* split the background */

		Gv_nwin++;	/* must do this to make v_curoff() work */

		/*
		 * Remove the symbol cursor.
		 */
		v_curoff();

		Gv_nwin--;	/* restore window count */

		/*
		 * Make sure all the bitmap save areas are up to date.
		 */
		if (Gv_bmu.bm_wn == wn) {
			Gv_bmu.bm_flags &= ~BM_WAMOD;
		}

		/*
		 * Fix the background first (makes it look smoother).
		 */
		v_updwin(MAXWINS, wn);

		/*
		 * Rewrite all the newly split windows.
		 */
		for (i = 0 ; i < MAXWINS ; i++) {
			chflgs[i] = NO;
			if (olflgs[i] != 0) {		/* if window was split */
				if (v_updwin(i, wn) != 0) {
					chflgs[i] = YES;
				}
			}
		}

		/*
		 * Remove the rectangles for the removed window.
		 */
		v_rplrect(wn, 0);

		/*
		 * Invert the header on the new level 0 window (if the flags
		 * says so).
		 */
		topact = NULL;
		if (lev == 0 && Gv_nwin != 0) {
			twsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[0]);
			v_dsphdr(twsp, ON);
			topact = twsp->iw_topact;
		}

		/*
		 * Turn on the cursor.
		 */
		v_curon();

		/*
		 * Invert an icon if we point to one.
		 */
		v_iconchk();

		/*
		 * Restore the mouse pointer.
		 */
		v_chkmpon();

#ifdef BLINK
		/*
		 * Enable symbol cursor blink again.
		 */
		v_onblnk();
#endif BLINK

		/*
		 * Update the overlap flags for all the windows which were on
		 * lower levels than the removed one.
		 */
		for (i = lev ; i < Gv_nwin ; i++) {
			twsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
			twsp->iw_flags &= ~W_OVRLP;
			for (j = 0 ; j < i ; j++) {
				if (v_ovrlp(&((iwindow *)m_find(MR_WINDOW, Gv_ltow[j]))->iw_ab,
				    &twsp->iw_anb) != 0) {
					twsp->iw_flags |= W_OVRLP;
					break;
				}
			}
		}

		/*
		 * Clear flag indicating that which windows that are
		 * overlapped by the mouse pointer has been computed.
		 */
		Gv_mpnt.pd_flags &= ~PD_OLAP;

		/*
		 * Free the memory occupied by the bitmap or text save.
		 */
		if (wsp->iw_flags & W_SBMAP) {
			m_free(MR_BITMAP, wn);
		}
		else if (wsp->iw_flags & W_STEXT) {
			m_free(MR_SAVTXT, wn);
		}

		/*
		 * Free the memory occupied by the window.
		 */
		Gv_wn[wn] = NOTUSED;
		m_free(MR_WINDOW, wn);
		m_free(MR_CPTXT, wn);

		/*
		 * Inform the windows of the change.
		 */
		v_chinfo(&chflgs[0]);

		/*
		 * Inform the new top window.
		 */
		if (topact != NULL) {
			(*topact)(Gv_ltow[0]);
		}
	}

	return;
}	/* end of v_wclose() */
