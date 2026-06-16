/* wltarrw.c */

/*
 * Put the escape sequences for a thich arrow pointing left on the specified
 * window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wltarrw(wp, left, right, center, w1, w2)
Register WINDOW	*wp;		/* window stream pointer */
Register int	left;		/* left side of arrow */
int		right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	wmove(wp, left, center);
	wline(wp, left + w2, center + w2);
	wline(wp, left + w2, center + w1);
	wline(wp, right, center + w1);
	wline(wp, right, center - w1);
	wline(wp, left + w2, center - w1);
	wline(wp, left + w2, center - w2);
	wline(wp, left, center);

	return;
}	/* end of wltarrw() */
