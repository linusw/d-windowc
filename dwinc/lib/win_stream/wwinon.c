/* wwinon.c */

/*
 * Function used to enable window mode on a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinon(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winon(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinon() */
