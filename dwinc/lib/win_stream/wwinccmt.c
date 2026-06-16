/* wwinccmt.c */

/*
 * Function used to change the colour map table through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinccmt(wp, cmapp)
WINDOW		*wp;		/* window stream pointer */
struct	colmap	*cmapp;		/* pointer to colour map table */
{
	if (winccmt(wfileno(wp), cmapp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinccmt() */
