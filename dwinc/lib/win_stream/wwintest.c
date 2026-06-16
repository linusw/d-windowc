/* wwintest.c */

/*
 * Function used to test if window mode is enabled through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwintest(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (wintest(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwintest() */
