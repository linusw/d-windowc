/* wflags.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Change flags for a window.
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
v_wflags(wn, flags)
Register int	wn;	/* window number */
Register word	flags;	/* new flags */
{
	Register iwindow *wsp;	/* pointer to internal window status */
	Register int	 lev;	/* level of window */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* the window is not open */
	}

	/*
	 * Construct the new flags word.
	 */
	flags &= W_LOCK | W_NOVER | W_NOMOVE | W_ALLSCR | W_IKYBRD | W_CURON | W_BLNKON;
	flags |= wsp->iw_flags & (W_OVRLP | W_SBMAP | W_STEXT | W_SPEC | W_IEXBF | W_TXTSZ);

	/*
	 * Check if the flag combination is Ok.
	 */
	if ((flags & (W_LOCK | W_SPEC)) == (W_LOCK | W_SPEC)) {
		return(V_ILPARA);
	}
	lev = Gv_wtol[wn];
	if (((flags & W_LOCK) && lev != 0) || ((flags & W_NOVER) && (flags & W_OVRLP))) {
		return(V_LORO);
	}
	if ((flags & W_ALLSCR) && (wsp->iw_vir.r_s.s_x != wsp->iw_win.r_s.s_x ||
	    wsp->iw_vir.r_s.s_y != wsp->iw_win.r_s.s_y)) {
		return(V_ALLSCR);
	}

	/*
	 * Turn the cursor on or off if the W_CURON flag has changed.
	 */
	if (lev == 0) {
#ifdef BLINK
		v_offblnk();
#endif BLINK
		if ((flags ^ wsp->iw_flags) & W_CURON) {
			v_mpoff();
			v_curoff();
			v_curon();
			v_mpon();
		}
#ifdef BLINK
		v_onblnk();
#endif BLINK
	}

	/*
	 * The flags are Ok.
	 */
	wsp->iw_flags = flags;

	return(wn);
}	/* end of v_wflags() */
