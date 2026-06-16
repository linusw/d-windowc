/* wcolor.c */

/*
 * Change the colour for a window stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#undef wcolor()

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wcolor(wp, col)
WINDOW	*wp;		/* window stream pointer */
int	col;		/* new colour */
{
	wp->_wcol = col;

	return;
}	/* end of wcolor() */
