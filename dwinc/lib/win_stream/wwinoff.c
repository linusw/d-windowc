/* wwinoff.c */

/*
 * Function used to disable window mode on a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinoff(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winoff(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinoff() */
