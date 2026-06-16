/* wdarrw.c */

/*
 * Put the escape sequences for an arrow pointing downwards on the specified
 * window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wdarrw(wp, down, up, center, w)
Register WINDOW	*wp;		/* window stream pointer */
Register int	down;		/* lower side of arrow */
int		up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w;		/* width of pointing part of arrow */
{
	wmove(wp, center, up);
	wline(wp, center, down);
	wmove(wp, center - w, down + w);
	wline(wp, center, down);
	wline(wp, center + w, down + w);

	return;
}	/* end of wdarrw() */
