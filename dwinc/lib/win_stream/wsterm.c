/* wsterm.c */

/*
 * String Terminator.
 */

/* 1987-10-20, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wsterm(wp)
Register WINDOW	*wp;		/* window stream pointer */
{
	wputc(wp, ESC);
	wputc(wp, '\\');

	return;
}	/* end of wsterm() */
