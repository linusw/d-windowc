/* wmvacur.c */

/*
 * Move alpha cursor to graphic cursor.
 */

/* 1987-09-17, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wmvacur(wp, sel)
Register WINDOW	*wp;		/* window stream pointer */
int		sel;		/* selector */
{
	wputc(wp, ESC);
	wputc(wp, ':');
	if (sel > 0) {
		wputc(wp, sel + '0');
	}
	wputc(wp, MVACUR);

	return;
}	/* end of wmvacur() */
