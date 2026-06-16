/* wsgopm.c */

/*
 * Set the graphic operation mode.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wsgopm(wp, opm)
Register WINDOW	*wp;		/* window stream pointer */
int		opm;		/* graphic operation mode */
{
	wputc(wp, ESC);
	wputc(wp, ':');
	if (opm > 0) {
		wputc(wp, opm + '0');
	}
	wputc(wp, GOPM);

	return;
}	/* end of wsgopm() */
