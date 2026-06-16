/* restore.c */

/* 1986-04-15, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function restores the screen, i.e. rewrites it.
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
v_restor()
{
	Register iwindow *wsp;		/* pointer to internal window status */
	Register winpart *wrp;		/* pointer to window parts */
	Register int	 wn;		/* window number */
	Register char	 *rfp;		/* pointer to redraw flags */
	Register int	 n;		/* window parts counter */
	char		 rflgs[MAXWINS];/* window redrawn flags */

#ifdef BLINK
	v_offblnk();		/* turn of symbol cursor blink */
#endif BLINK
	v_mpoff();		/* remove mouse pointer */
	v_invoff();		/* remove inverted icon */
	v_curoff();		/* remove symbol cursor */

	/*
	 * Redraw the background.
	 */
	v_drawbg();

	/*
	 * Redraw all the windows.
	 */
	rfp = &rflgs[0];
	for (wn = 0 ; wn < MAXWINS ; wn++) {
		*rfp = NO;
		if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) != NULL) {

			/*
			 * Update the bitmap save area.
			 */
			v_bmupd1(wsp);

			/*
			 * Redraw the border.
			 */
			v_drwbord(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);

			/*
			 * Display the window header.
			 */
			v_dsphdr(wsp, ON);

			/*
			 * Redraw the window contents.
			 */
			wrp = Gv_wpp[wn];
			n = Gv_rcnt[wn];
			while (--n >= 0) {
				if (wrp->wp_flg & B_NOTEMPTY) {
					*rfp = YES;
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
				wrp++;		/* next window part */
			}
		}
		rfp++;
	}

	v_curon();	/* enable symbol cursor */
	v_iconchk();	/* invert icon if necessary */
	v_mpon();	/* enable mouse pointer */
#ifdef BLINK
	v_onblnk();	/* enable symbol cursor blink */
#endif BLINK

	/*
	 * Inform all windows about the redrawing.
	 */
	v_chinfo(&rflgs[0]);

	return;
}	/* end of v_restor() */
