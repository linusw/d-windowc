/* wwinhead.c */

/*
 * Function used to change the header of a window through a window stream.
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
wwinhead(wp, headp)
WINDOW		*wp;		/* window stream pointer */
struct	headata	*headp;		/* pointer to header data */
{
	if (winhead(wfileno(wp), headp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinhead() */
