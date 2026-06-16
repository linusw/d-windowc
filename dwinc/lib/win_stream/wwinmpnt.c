/* wwinmpnt.c */

/*
 * Function used to set up a new mouse pointer through a window stream.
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
wwinmpnt(wp, mpp)
WINDOW		*wp;		/* window stream pointer */
struct	mousdat	*mpp;		/* pointer to mouse pointer data */
{
	if (winmpnt(wfileno(wp), mpp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinmpnt() */
