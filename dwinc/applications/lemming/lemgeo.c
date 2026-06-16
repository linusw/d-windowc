/*
 * lemgeo.c - low-level geometric routines
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

ptinrect(px, py, xl, yl, xh, yh, tol)
int	px;
int	py;
int	xl;
int	yl;
int	xh;
int	yh;
int	tol;
{
	xl -= tol;
	yl -= tol;
	xh += tol;
	yh += tol;
	return((xl <= px) && (xh >= px) && (yl <= py) && (yh >= py));
}

int
phypot(x, y)
int	x;
int	y;
{
	if (x < 0) {
		x = -x;
	}
	if (y < 0) {
		y = -y;
	}
	if (x > y) {
		return(x + y / 2);
	}
	return(y + x / 2);
}

dist(x0, y0, x1, y1)
int	x0;
int	y0;
int	x1;
int	y1;
{
	return(phypot(x1 - x0, y1 - y0));
}

spacealign(x, y)
int	*x;
int	*y;
{
	int	dx;
	int	dy;

	if ((dx = *x - markx) < 0) {
		dx = -dx;
	}
	if ((dy = *y - marky) < 0) {
		dy = -dy;
	}
	if (dx > FLATTOL * dy) {
		*y = marky;
	}
	if (dy > FLATTOL * dx) {
		*x = markx;
	}
	tickalign(x, y);
	return;
}
