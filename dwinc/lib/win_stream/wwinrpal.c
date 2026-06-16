/* wwinrpal.c */

/*
 * Function used to read the palette table for a window through a window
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
wwinrpal(wp, palp)
WINDOW		*wp;		/* window stream pointer */
unsigned char	*palp;		/* pointer to where to put palette table */
{
	if (winrpal(wfileno(wp), palp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinrpal() */
