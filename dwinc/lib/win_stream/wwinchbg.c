/* wwinchbg.c */

/*
 * Function used to change the background pattern through a window stream.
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
wwinchbg(wp, bgp)
WINDOW		*wp;		/* window stream pointer */
struct	bgdata	*bgp;		/* pointer to window data */
{
	if (winchbg(wfileno(wp), bgp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinchbg() */
