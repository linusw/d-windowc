/* wwinstat.c */

/*
 * Function used to get the status of a window through a window stream.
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
wwinstat(wp, winp)
WINDOW		*wp;		/* window stream pointer */
struct	windat	*winp;		/* pointer to window data */
{
	if (winstat(wfileno(wp), winp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinstat() */
