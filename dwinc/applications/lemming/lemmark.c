/*
 * lemmark.c - mark control
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

markadd(x, y)
int	x;
int	y;
{
	markdraw(x, y, markobj ? MARKONOBJCOL : MARKONREGCOL);
	markx = x;
	marky = y;
	markon = 1;
	return;
}

markdelete()
{
	markhide();
	markon = 0;
	return;
}

markhide()
{
	if (markon) {
		markdraw(markx, marky, MARKOFFCOL);
	}
	return;
}

markupdate(x, y)
int	x;
int	y;
{
	markdelete();
	markobj = objnearany(x, y);
	markadd(x, y);
	return;
}

markdraw(x, y, col)
int	x;
int	y;
int	col;
{
	drawvec(x - MARKSIZE, y, x + MARKSIZE, y, col, 1, EMPHNONE);
	drawvec(x, y - MARKSIZE, x, y + MARKSIZE, col, 1, EMPHNONE);
	return;
}
