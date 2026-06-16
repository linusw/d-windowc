/* wutarrw.c */

/*
 * Put the escape sequences for a thich arrow pointing upwards on the
 * specified window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wutarrw(wp, down, up, center, w1, w2)
Register WINDOW	*wp;		/* window stream pointer */
int		down;		/* lower side of arrow */
Register int	up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	wmove(wp, center, up);
	wline(wp, center + w2, up - w2);
	wline(wp, center + w1, up - w2);
	wline(wp, center + w1, down);
	wline(wp, center - w1, down);
	wline(wp, center - w1, up - w2);
	wline(wp, center - w2, up - w2);
	wline(wp, center, up);

	return;
}	/* end of wutarrw() */
