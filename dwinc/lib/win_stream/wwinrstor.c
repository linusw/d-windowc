/* wwinrstor.c */

/*
 * Function used to restore the screen through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinrstor(wp)
WINDOW	*wp;		/* window stream pointer */
{
	if (winrstor(wfileno(wp)) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinrstor() */
