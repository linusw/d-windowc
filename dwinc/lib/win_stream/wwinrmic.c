/* wwinrmic.c */

/*
 * Function used to remove all icons in a window through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinrmic(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winrmic(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinrmic() */
