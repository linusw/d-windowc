/*
 * lemselect.c - object selection and proximity testing
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

ellinearpt(i, x, y)
int	i;
int	x;
int	y;
{
	register pel	objp;

	objp = objs[i];
	if (ptinrect(x, y, POxl, POyl, POxh, POyh, LINETOL)) {
		if (dist(POx, POyh, x, y) < ENDTOL) {
			return(1);
		}
		if (dist(POx, POyl, x, y) < ENDTOL) {
			return(1);
		}
		if (dist(POxl, POy, x, y) < ENDTOL) {
			return(1);
		}
		if (dist(POxh, POy, x, y) < ENDTOL) {
			return(1);
		}
		if (dist(POx, POy,  x, y) < ENDTOL) {
			return(1);
		}
	}
	return(0);
}

elliinrect(i, xl, yl, xh, yh)
int	i;
int	xl;
int	yl;
int	xh;
int	yh;
{
	return(objsupinrect(i, xl, yl, xh, yh));
}

ellicantug(i, x, y)
int	i;
int	x;
int	y;
{
	return(objsupcantug(i, x, y));
}

ellitug(i, xs, ys, xe, ye)
int	i;
int	xs;
int	ys;
int	xe;
int	ye;
{
	int		n;
	int		s;
	int		e;
	int		w;
	int		c;
	register pel	objp;

	objp = objs[i];
	n = dist(POx, POyh, xs, ys);
	s = dist(POx, POyl, xs, ys);
	w = dist(POxl, POy, xs, ys);
	e = dist(POxh, POy, xs, ys);
	c = dist(POx, POy, xs, ys);
	if (n < s && n < e && n < w && n < c) { 
		if (POys > POye) {
			POys = ye;
		}
		else {
			POye = ye;
		}
	}
	if (s < n && s < e && s < w && s < c) { 
		if (POys < POye) {
			POys = ye;
		}
		else {
			POye = ye;
		}
	}
	if (e < w && e < n && e < s && e < c) { 
		if (POxs > POxe) {
			POxs = xe;
		}
		else {
			POxe = xe;
		}
	}
	if (w < e && w < n && w < s && w < c) { 
		if (POxs < POxe) {
			POxs = xe;
		}
		else {
			POxe = xe;
		}
	}
	if (c <= n && c <= s && c <= e && c <= w) {
		ellimove(i, xe-xs, ye-ys);
	}
	return;
}

ellialign(i, x, y)
int	i;
int	*x;
int	*y;
{
	int		n;
	int		s;
	int		e;
	int		w;
	int		c;
	register pel	objp;

	objp = objs[i];
	n = dist(POx, POyh, *x, *y);
	s = dist(POx, POyl, *x, *y);
	w = dist(POxl, POy, *x, *y);
	e = dist(POxh, POy, *x, *y);
	c = dist(POx, POy, *x, *y);
	*x = POx;
	*y = POy;
	if (n < s && n < e && n < w && n < c) {
		*y = POyh;
	}
	if (s < n && s < e && s < w && s < c) {
		*y = POyl;
	}
	if (e < w && e < n && e < s && e < c) {
		*x = POxh;
	}
	if (w <= e && w <= n && w <= s && w <= c) {
		*x = POxl;
	}
	return;
}

ellimove(i, x, y)
int	i;
int	x;
int	y;
{
	objsupmove(i, x, y);
	return;
}

elliaffine(i, m11, m12, m21, m22)
int	i;
double	m11;
double	m12;
double	m21;
double	m22;
{
	objsupaffine(i, m11, m12, m21, m22, 1);
	return;
}

ellidraw(i, col)
int	i;
int	col;
{
	int		wid;
	int		hw2;
	int		hh2;
	int		hw7;
	int		hh7;
	register pel	objp;

	objp = objs[i];
	wid = lemfont[POsizer].thick;
	hw2 = ABS(POw) / 4;
	hh2 = ABS(POh) / 4;
	hw7 = ABS(POw) * 7 / 16;
	hh7 = ABS(POh) * 7 / 16;
	drawvec(POxl, POy, POx - hw7, POy + hh2, col, wid, POemph);
	drawvec(POx - hw7, POy + hh2, POx - hw2, POy + hh7, col, wid, POemph);
	drawvec(POx - hw2, POy + hh7, POx, POyh, col, wid, POemph);
	drawvec(POx, POyh, POx + hw2, POy + hh7, col, wid, POemph);
	drawvec(POx + hw2, POy + hh7, POx + hw7, POy + hh2, col, wid, POemph);
	drawvec(POx + hw7, POy + hh2, POxh, POy, col, wid, POemph);
	drawvec(POxh, POy, POx + hw7, POy - hh2, col, wid, POemph);
	drawvec(POx + hw7, POy - hh2, POx + hw2, POy - hh7, col, wid, POemph);
	drawvec(POx + hw2, POy - hh7, POx, POyl, col, wid, POemph);
	drawvec(POx, POyl, POx - hw2, POy - hh7, col, wid, POemph);
	drawvec(POx - hw2, POy - hh7, POx - hw7, POy - hh2, col, wid, POemph);
	drawvec(POx - hw7, POy - hh2, POxl, POy, col, wid, POemph);
	return;
}
