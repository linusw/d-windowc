/* mpglbl.c */

/* 1985-10-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function sets the mouse pointer for a window equal to the global
 * mouse pointer.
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
v_mpglbl(wn)
int	wn;		/* window number */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* window is not open */
	}

	/*
	 * Copy the global mouse pointer to this window.
	 */
	v_cpmem((char *)(&Gv_mpd), (char *)(&wsp->iw_mpd), sizeof(imouse));

	/*
	 * Show the new mouse pointer.
	 */
#ifdef BLINK
	v_offblnk();
#endif BLINK
	v_mpoff();
	v_mpon();
#ifdef BLINK
	v_onblnk();
#endif BLINK

	return(wn);
}	/* end of v_mpglbl() */
