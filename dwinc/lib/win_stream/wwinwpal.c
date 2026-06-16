/* wwinwpal.c */

/*
 * Function used to set up a new palette table for a window through a window
 * stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinwpal(wp, palp)
WINDOW		*wp;		/* window stream pointer */
unsigned char	*palp;		/* pointer to palette table */
{
	if (winwpal(wfileno(wp), palp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinwpal() */
