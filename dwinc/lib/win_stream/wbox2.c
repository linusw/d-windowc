/* wbox2.c */

/*
 * Put the escape sequences for a box (consiting of 4 lines) on the specified
 * window output stream. This function makes some checks to make sure that
 * the box lines does not overlap each other. This is useful when drawing in
 * EOR mode. If this feature is not needed, use the wbox1() function instead.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wbox2(wp, x1, y1, x2, y2)
Register WINDOW	*wp;		/* window stream pointer */
Register int	x1;		/* x coordinate of first corner */
Register int	y1;		/* y coordinate of first corner */
Register int	x2;		/* x coordinate of second corner */
Register int	y2;		/* y coordinate of second corner */
{
	Register int	tmp;	/* temporary used for swapping */

	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;
	}
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;
	}
	wmove(wp, x1, y1);
	wline(wp, x1, y2);
	if (x2 > x1) {
		wmove(wp, x2, y1);
		wline(wp, x2, y2);
		x1++;
		x2--;
		if (x1 <= x2) {
			wmove(wp, x1, y1);
			wline(wp, x2, y1);
			if (y1 < y2) {
				wmove(wp, x1, y2);
				wline(wp, x2, y2);
			}
		}
	}

	return;
}	/* end of wbox2() */
