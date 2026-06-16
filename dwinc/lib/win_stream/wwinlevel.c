/* wwinlevel.c */

/*
 * Function used to move a window to the top level through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinlevel(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winlevel(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinlevel() */
