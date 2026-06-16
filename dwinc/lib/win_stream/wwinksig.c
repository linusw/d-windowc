/* wwinksig.c */

/*
 * Function used to set up a keyboard signal for a window through a window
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
wwinksig(wp, sig)
WINDOW	*wp;		/* window stream pointer */
int	sig;		/* keyboard signal */
{
	if (winksig(wfileno(wp), sig) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinksig() */
