/* wrarrw.c */

/*
 * Put the escape sequences for an arrow pointing to the right on the
 * specified window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wrarrw(wp, left, right, center, w)
Register WINDOW	*wp;		/* window stream pointer */
int		left;		/* left side of arrow */
Register int	right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w;		/* width of pointing part of arrow */
{
	wmove(wp, left, center);
	wline(wp, right, center);
	wmove(wp, right - w, center - w);
	wline(wp, right, center);
	wline(wp, right - w, center + w);

	return;
}	/* end of wrarrw() */
