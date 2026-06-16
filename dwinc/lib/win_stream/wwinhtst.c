/* wwinhtst.c */

/*
 * Function used to test if a window stream pointer refers to the window
 * handler.
 */

/* 1987-01-13, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinhtst(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winhtst(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinhtst() */
