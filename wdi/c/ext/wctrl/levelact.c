/* levelact.c */

/* 1986-03-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is called when we want to inform the WDI which user supplied
 * functions to call when the corresponding window moves to the top level or
 * it moves from the top level.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_levact(wn, tfuncp, nfuncp)
int	wn;		/* window number */
int	(*tfuncp)();	/* pointer to function to call when move to the top */
int	(*nfuncp)();	/* pointer to function to call when leaving the top */
{
	iwindow	*wsp;		/* pointer to internal window status */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* the window is not open */
	}
	wsp->iw_topact = tfuncp;
	wsp->iw_ntopact = nfuncp;

	return(wn);
}	/* end of v_levact() */
