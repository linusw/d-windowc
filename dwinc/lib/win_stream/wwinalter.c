/* wwinalter.c */

/*
 * Function used to alter a window through a window stream.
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
wwinalter(wp, waltp)
WINDOW		*wp;		/* window stream pointer */
struct	waltdat	*waltp;		/* pointer to window alter data */
{
	if (winalter(wfileno(wp), waltp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinalter() */
