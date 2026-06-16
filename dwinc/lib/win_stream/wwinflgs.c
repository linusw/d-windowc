/* wwinflgs.c */

/*
 * Function used to alter the flags for a window through a window stream.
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
wwinflgs(wp, flagp)
WINDOW		*wp;		/* window stream pointer */
struct	flgdata	*flagp;		/* pointer to new flags */
{
	if (winflgs(wfileno(wp), flagp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinflgs() */
