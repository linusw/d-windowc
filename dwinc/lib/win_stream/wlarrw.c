/* wlarrw.c */

/*
 * Put the escape sequences for an arrow pointing to the left on the
 * specified window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wlarrw(wp, left, right, center, w)
Register WINDOW	*wp;		/* window stream pointer */
Register int	left;		/* left side of arrow */
int		right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w;		/* width of pointing part of arrow */
{
	wmove(wp, right, center);
	wline(wp, left, center);
	wmove(wp, left + w, center - w);
	wline(wp, left, center);
	wline(wp, left + w, center + w);

	return;
}	/* end of wlarrw() */
