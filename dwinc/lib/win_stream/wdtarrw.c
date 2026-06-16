/* wdtarrw.c */

/*
 * Put the escape sequences for a thich arrow pointing downwards on the
 * specified window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wdtarrw(wp, down, up, center, w1, w2)
Register WINDOW	*wp;		/* window stream pointer */
Register int	down;		/* lower side of arrow */
int		up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	wmove(wp, center, down);
	wline(wp, center - w2, down + w2);
	wline(wp, center - w1, down + w2);
	wline(wp, center - w1, up);
	wline(wp, center + w1, up);
	wline(wp, center + w1, down + w2);
	wline(wp, center + w2, down + w2);
	wline(wp, center, down);

	return;
}	/* end of wdtarrw() */
