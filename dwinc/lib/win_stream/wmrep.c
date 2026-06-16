/* wmrep.c */

/*
 * Mouse report.
 */

/* 1987-09-17, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wmrep(wp, sel)
Register WINDOW	*wp;		/* window stream pointer */
int		sel;		/* selector */
{
	wputc(wp, ESC);
	wputc(wp, ':');
	if (sel > 0) {
		wputc(wp, sel + '0');
	}
	wputc(wp, MREP);

	return;
}	/* end of wmrep() */
