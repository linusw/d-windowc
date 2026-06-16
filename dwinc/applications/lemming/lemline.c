/*
 * lemline.c - line primities
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include "lem.h"

lineadd(x0, y0, x1, y1)
int	x0;
int	y0;
int	x1;
int	y1;
{
	int	i;

	if ((x0 == x1) && (y0 == y1)) {
		return;
	}
	i = objalloc(LINE);
	lineupdate(i, x0, y0, x1, y1);
	objnew(i);
	return;
}

lineupdate(i, x0, y0, x1, y1)
int	i;
int	x0;
int	y0;
int	x1;
int	y1;
{
	register pel	objp;

	objp = objs[i];
	POxs = x0;
	POys = y0;
	POxe = x1;
	POye = y1;
	return;
}

linenearpt(i, x, y)
int	i;
int	x;
int	y;
{
	int		tol;
	int		hy;
	register pel	objp;

	objp = objs[i];
	if (ptinrect(x, y, POxl, POyl, POxh, POyh, LINETOL) == 0) {
		return(0);
	}
	hy = phypot(POw, POh);
	if (hy < SHRTTOL) {
		return(1);
	}
	if ((tol = (x - POx) * POh - (y - POy) * POw) < 0) {
		tol = -tol;
	}
	tol = tol / hy;
	return(LINETOL > tol);
}

lineinrect(i, xl, yl, xh, yh)
int	i;
int	xl;
int	yl;
int	xh;
int	yh;
{
	register pel	objp;

	objp = objs[i];
	return(ptinrect(POxl, POyl, xl, yl, xh, yh, LINETOL) &&
	       ptinrect(POxh, POyh, xl, yl, xh, yh, LINETOL));
}

linecantug(i, x, y)
int	i;
int	x;
int	y;
{
	return(linenearpt(i, x, y));
}

linetug(i, xs, ys, xe, ye)
int	i;
int	xs;
int	ys;
int	xe;
int	ye;
{
	register pel	objp;

	objp = objs[i];
	if (dist(POxs, POys, xs, ys) < TUGPROX) {
		lineupdate(i, xe, ye, POxe, POye);
	}
	else if (dist(POxe, POye, xs, ys) < TUGPROX) {
		lineupdate(i, POxs, POys, xe, ye);
	}
	else {
		linemove(i, xe - xs, ye - ys);
	}
	return;
}

linealign(i, x, y)
int	i;
int	*x;
int	*y;
{
	register pel	objp;

	objp = objs[i];
	if (dist(POxs, POys, *x, *y) < ENDTOL) {
		*x = POxs;
		*y = POys;
	}
	else if (dist(POxe, POye, *x, *y) < ENDTOL) {
		*x = POxe;
		*y = POye;
	}
	else {
		int	frac;

		frac = (ABS(POw) > ABS(POh)) ? (12 * (*x - POxs) + 6) / POw : (12 * (*y - POys) + 6) / POh;
		*x = ((12 - frac) * POxs + frac * POxe) / 12;
		*y = ((12 - frac) * POys + frac * POye) / 12;
	}
	return;
}

linemove(i, x, y)
int	i;
int	x;
int	y;
{
	objsupmove(i, x, y);
	return;
}

lineaffine(i, m11, m12, m21, m22)
int	i;
double	m11;
double	m12;
double	m21;
double	m22;
{
	objsupaffine(i, m11, m12, m21, m22, 1);
	return;
}

linedraw(i, col)
int	i;
int	col;
{
	int		wid;
	register pel	objp;

	objp = objs[i];
	wid = lemfont[POsizer].thick;
	drawvec(POxs, POys, POxe, POye, col, wid, POemph);
	if (POalign == ALIGNLEFT) {
		int	h;
		int	x;
		int	y;
		int	x1;
		int	y1;

		h = phypot(POw, POh) * 13;
		x = POw * ARROWLEN;
		y = POh * ARROWLEN;
		x1 = (x * 12 - y * 5) / h;
		y1 = (x * 5 + y * 12) / h;
		drawvec(POxs, POys, POxs + x1, POys + y1, col, wid, EMPHNONE);
		x1 = (x * 12 + y * 5) / h;
		y1 = (-x * 5 + y * 12) / h;
		drawvec(POxs, POys, POxs + x1, POys + y1, col, wid, EMPHNONE);
	}
	if (POalign == ALIGNRGHT) {
		int	h;
		int	x;
		int	y;
		int	x1;
		int	y1;

		h = phypot(POw, POh) * 13;
		x = POw * ARROWLEN;
		y = POh * ARROWLEN;
		x1 = (x * 12 - y * 5) / h;
		y1 = (x * 5 + y * 12) / h;
		drawvec(POxe, POye, POxe - x1, POye - y1, col, wid, EMPHNONE);
		x1 = (x * 12 + y * 5) / h;
		y1 = (-x * 5 + y * 12) / h;
		drawvec(POxe, POye, POxe - x1, POye - y1, col, wid, EMPHNONE);
	}
	return;
}
