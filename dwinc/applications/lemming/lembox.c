/*
 * lembox.c - box primitives
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include "lem.h"

boxnearpt(i, x, y)
int	i;
int	x;
int	y;
{
	int		dx;
	int		dy;
	int		tmp;
	register pel	objp;

	objp = objs[i];
	if (ptinrect(x, y, POxl, POyl, POxh, POyh, LINETOL)) {
		if ((dx = POx-x) < 0) {
			dx = -dx;
		}
		if ((tmp = POxh-x) < 0) {
			tmp = -tmp;
		}
		if (dx > tmp) {
			dx = tmp;
		}
		if ((tmp = POxl-x) < 0) {
			tmp = -tmp;
		}
		if (dx > tmp) {
			dx = tmp;
		}
		if ((dy = POy-y) < 0) {
			dy = -dy;
		}
		if ((tmp = POyh-y) < 0) {
			tmp = -tmp;
		}
		if (dy > tmp) {
			dy = tmp;
		}
		if ((tmp = POyl-y) < 0) {
			tmp = -tmp;
		}
		if (dy > tmp) {
			dy = tmp;
		}
		if ((dx < ENDTOL && dy < 2*ENDTOL) || (dx < 2*ENDTOL && dy < ENDTOL)) {
			return(1);
		}
	}
	return(0);
}

boxinrect(i, xl, yl, xh, yh)
int	i;
int	xl;
int	yl;
int	xh;
int	yh;
{
	return(objsupinrect(i, xl, yl, xh, yh));
}

boxcantug(i, x, y)
int	i;
int	x;
int	y;
{
	return(objsupcantug(i, x, y));
}

boxtug(i, xs, ys, xe, ye)
int	i;
int	xs;
int	ys;
int	xe;
int	ye;
{
	int		lx;
	int		mx;
	int		hx;
	int		ly;
	int		my;
	int		hy;
	register pel	objp;

	objp = objs[i];
	if ((lx = POxl - xs) < 0) {
		lx = -lx;
	}
	if ((mx = POx - xs) < 0) {
		mx = -mx;
	}
	if ((hx = POxh - xs) < 0) {
		hx = -hx;
	}
	if (lx < mx && lx < hx) { 
		if (POxs < POxe) {
			POxs = xe;
		}
		else {
			POxe = xe;
		}
	}
	if (hx < lx && hx < mx) { 
		if (POxs > POxe) {
			POxs = xe;
		}
		else {
			POxe = xe;
		}
	}
	if ((ly = POyl - ys) < 0) {
		ly = -ly;
	}
	if ((my = POy - ys) < 0) {
		my = -my;
	}
	if ((hy = POyh - ys) < 0) {
		hy = -hy;
	}
	if (ly < my && ly < hy) { 
		if (POys < POye) {
			POys = ye;
		}
		else {
			POye = ye;
		}
	}
	if (hy < ly && hy < my) { 
		if (POys > POye) {
			POys = ye;
		}
		else {
			POye = ye;
		}
	}
	if (mx <= hx && mx <= lx && my <= hy && my <= ly) {
		boxmove(i, xe - xs, ye - ys);
	}
	return;
}

boxalign(i, x, y)
int	i;
int	*x;
int	*y;
{
	int		l;
	int		m;
	int		h;
	register pel	objp;

	objp = objs[i];
	if ((l = POxl - *x) < 0) {
		l = -l;
	}
	if ((m = POx - *x) < 0) {
		m = -m;
	}
	if ((h = POxh - *x) < 0) {
		h = -h;
	}
	if (l < m && l < h) {
		*x = POxl;
	}
	if (m < h && m < l) {
		*x = POx;
	}
	if (h <= l && h <= m) {
		*x = POxh;
	}
	if ((l = POyl - *y) < 0) {
		l = -l;
	}
	if ((m = POy - *y) < 0) {
		m = -m;
	}
	if ((h = POyh - *y) < 0) {
		h = -h;
	}
	if (l < m && l < h) {
		*y = POyl;
	}
	if (m < h && m < l) {
		*y = POy;
	}
	if (h <= l && h <= m) {
		*y = POyh;
	}
	return;
}

boxmove(i, x, y)
int	i;
int	x;
int	y;
{
	objsupmove(i, x, y);
	return;
}

boxaffine(i, m11, m12, m21, m22)
int	i;
double	m11;
double	m12;
double	m21;
double	m22;
{
	objsupaffine(i, m11, m12, m21, m22, 1);
	return;
}

boxdraw(i, col)
int	i;
int	col;
{
	int		wid;
	register pel	objp;

	objp = objs[i];
	wid = lemfont[POsizer].thick;
	drawvec(POxs, POys, POxe, POys, col, wid, POemph);
	drawvec(POxe, POys, POxe, POye, col, wid, POemph);
	drawvec(POxe, POye, POxs, POye, col, wid, POemph);
	drawvec(POxs, POye, POxs, POys, col, wid, POemph);
	return;
}
