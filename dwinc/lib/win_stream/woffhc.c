/* woffhc.c */

/*
 * Disable the hair cross.
 */

/* 1986-09-21, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


woffhc(wp)
Register WINDOW	*wp;		/* window stream pointer */
{
	wputc(wp, ESC);
	wputc(wp, ':');
	wputc(wp, HCROSS);

	return;
}	/* end of woffhc() */
