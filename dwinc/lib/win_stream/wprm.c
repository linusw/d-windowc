/* wprm.c */

/*
 * Private reset mode.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wprm(wp, mode)
Register WINDOW	*wp;		/* window stream pointer */
int		mode;		/* mode to reset */
{
	wputc(wp, ESC);
	wputc(wp, ':');
	if (mode > 0) {
		wputc(wp, mode + '0');
	}
	wputc(wp, PRM);

	return;
}	/* end of wprm() */
