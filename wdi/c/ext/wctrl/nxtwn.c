/* nxtwn.c */

/* 1986-07-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function returns the window number for the next window to be opened.
 * The number is valid as long as no windows are closed or any other windows
 * are opened.
 * If no more windows can be opened, an error code is returned.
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
v_nxtwn()
{
	Register int	wn;	/* window number */

	for (wn = 0 ; wn < MAXWINS ; wn++) {
		if (Gv_wn[wn] == NOTUSED) {
			return(wn);
		}
	}

	/*
	 * No more window can be opened.
	 */
	return(V_NOENT);
}	/* end of v_nxtwn() */
