/* changeact.c */

/* 1986-03-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is called when we want to inform the WDI which user supplied
 * functions to call when the corresponding window has changed in such a way
 * that it has to be redrawn.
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
v_chact(wn, cfuncp)
int	wn;		/* window number */
int	(*cfuncp)();	/* pointer to function to call */
{
	iwindow	*wsp;		/* pointer to internal window status */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* the window is not open */
	}
	wsp->iw_chngact = cfuncp;

	return(wn);
}	/* end of v_chact() */
