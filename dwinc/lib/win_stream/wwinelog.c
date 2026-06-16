/* wwinelog.c */

/*
 * Function used to enable the window refered by a window stream pointer
 * as log window.
 */

/* 1987-09-30, Peter Andersson, Diab Data AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinelog(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winelog(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinelog() */
