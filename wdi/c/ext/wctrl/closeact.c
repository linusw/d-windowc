/* closeact.c */

/* 1986-03-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is called when we want to inform the WDI which user supplied
 * function to call when the close box for the corresponding window is used.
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
v_clact(wn, cfuncp)
int	wn;		/* window number */
int	(*cfuncp)();	/* pointer to function to call */
{
	iwindow	*wsp;		/* pointer to internal window status */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* the window is not open */
	}
	wsp->iw_closact = cfuncp;

	return(wn);
}	/* end of v_clact() */
