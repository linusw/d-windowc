/* wbox1.c */

/*
 * Put the escape sequences for a box (consisting of 4 lines) on the specified
 * window output stream.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wbox1(wp, x1, y1, x2, y2)
Register WINDOW	*wp;		/* window stream pointer */
Register int	x1;		/* x coordinate of first corner of box */
Register int	y1;		/* y coordinate of first corner of box */
int		x2;		/* x coordinate of second corner of box */
int		y2;		/* y coordinate of second corner of box */
{
	wmove(wp, x1, y1);
	wline(wp, x1, y2);
	wline(wp, x2, y2);
	wline(wp, x2, y1);
	wline(wp, x1, y1);

	return;
}	/* end of wbox1() */
