/* wwinszrel.c */

/*
 * Function used to set the "size hint" for a window through a window stream.
 */

/* 1987-10-14, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinszrel(wp, wszp)
WINDOW		*wp;		/* window stream pointer */
struct	wszrel	*wszp;		/* pointer to "size hint" data */
{
	if (winszrel(wfileno(wp), wszp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinszrel() */
