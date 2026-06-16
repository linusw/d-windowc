/* wtol.c */

/* 1985-10-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function returns the level of the specified window.
 */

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
v_wtol(wn)
Register int	wn;		/* window number */
{
	if (wn < 0 || wn >= MAXWINS) {
		return(V_ILPARA);
	}
	if (Gv_wn[wn] == NOTUSED) {
		return(V_NOTOPN);	/* window is not open */
	}

	return(Gv_wtol[wn]);
}	/* end of v_wtol() */
