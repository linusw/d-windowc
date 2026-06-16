/* wwinicon.c */

/*
 * Function used to set up an icon in a window on a window stream.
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
wwinicon(wp, iconp)
WINDOW		*wp;		/* window stream pointer */
struct	icondat	*iconp;		/* pointer to icon data */
{
	if (winicon(wfileno(wp), iconp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinicon() */
