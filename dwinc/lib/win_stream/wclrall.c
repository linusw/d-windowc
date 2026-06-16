/* wclrall.c */

/*
 * Clear all.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wclrall(wp)
Register WINDOW	*wp;		/* window stream pointer */
{
	wputc(wp, ESC);
	wputc(wp, ':');
	wputc(wp, CLRALL);

	return;
}	/* end of wclrall() */
