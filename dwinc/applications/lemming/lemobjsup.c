/*
 * lemobjsup.c - superclass for generic object operations
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include <math.h>		/* to define "double floor()" */
#include "lem.h"

objsupinrect(i, xl, yl, xh, yh)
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

objsupcantug(i, x, y)
int	i;
int	x;
int	y;
{
	return(objnearpt(i, x, y));
}

objsupmove(i, x, y)
int	i;
int	x;
int	y;
{
	register pel	objp;

	objp = objs[i];
	POxs += x;
	POxe += x;
	POys += y;
	POye += y;
	return;
}

objsupaffine(i, m11, m12, m21, m22, both)
int	i;
double	m11;
double	m12;
double	m21;
double	m22;
{
	double		x;
	double		y;
	register pel	objp;

	objp = objs[i];
	if (both) {
		x = floor((m11 * POxs + m12 * POys) + 0.5);
		y = floor((m21 * POxs + m22 * POys) + 0.5);
		POxs = x;
		POys = y;
		x = floor((m11 * POxe + m12 * POye) + 0.5);
		y = floor((m21 * POxe + m22 * POye) + 0.5);
		POxe = x;
		POye = y;
	}
	else {
		x = floor((m11 * POxcen + m12 * POycen) + 0.5);
		y = floor((m21 * POxcen + m22 * POycen) + 0.5);

		/*
		 * Move only the center point, don't the other endpoint
		 * (presumably object dimensions -- this is a text element).
		 */
		objmove(i, (int)(x - POxcen), (int)(y - POycen));
	}
	return;
}
