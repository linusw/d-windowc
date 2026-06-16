/* wuarrw.c */

/*
 * Put the escape sequences for an arrow pointing upwards on the specified
 * window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wuarrw(wp, down, up, center, w)
Register WINDOW	*wp;		/* window stream pointer */
int		down;		/* lower side of arrow */
Register int	up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w;		/* width of pointing part of arrow */
{
	wmove(wp, center, down);
	wline(wp, center, up);
	wmove(wp, center - w, up - w);
	wline(wp, center, up);
	wline(wp, center + w, up - w);

	return;
}	/* end of wuarrw() */
