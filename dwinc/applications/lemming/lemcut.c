/*
 * lemcut.c - code for chopping against intersecting lines.
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include "lem.h"

cutlines()
{
	int		i;
	int		x0;
	int		x1;
	int		y0;
	int		y1;
	int		x2;
	int		y2;
	int		x3;
	int		y3;
	register pel	objp;

	for (i = 1 ; i < lastobj ; i++) {
		objp = objs[i];
		if (POsel && POtype == LINE) {
			x2 = POxs;
			y2 = POys;
			x3 = POxe;
			y3 = POye;
			{
				int		i;	/* new "i" variable */
				int		j;
				int		xs;
				int		ys;
				long		det;
				long		det2;
				long		a;
				long		b;
				register pel	objp;	/* new "objp" variable */

				for (i = 1 ; i < lastobj ; i++) {
					objp = objs[i];
					if (POtype != LINE) {
						continue;
					}
					if (POstat != UNDEL) {
						continue; /* don't cut sel lines */
					}

					x0 = POxs;
					y0 = POys;
					x1 = POxe;
					y1 = POye;
					if ((x0 == x2) && (y0 == y2)) {
						continue; /* share endpnts */
					}
					if ((x1 == x2) && (y1 == y2)) {
						continue;
					}
					if ((x0 == x3) && (y0 == y3)) {
						continue;
					}
					if ((x1 == x3) && (y1 == y3)) {
						continue;
					}
					det = (x1-x0)*(y3-y2) - (y1-y0)*(x3-x2);
					if (det == 0) {
						continue;
					}
					det2 = det/2;
					a = ((y3-y2)*(x2-x0) + (x2-x3)*(y2-y0));
					b = ((y1-y0)*(x2-x0) + (x0-x1)*(y2-y0));
					if (a == 0) {
						continue;
					}
					if ((a < 0) && (a <= det)) {
						continue;
					}
					if ((a > 0) && (a >= det)) {
						continue;
					}
					if ((b < 0) && (b <= det)) {
						continue;
					}
					if ((b > 0) && (b >= det)) {
						continue;
					}
					xs = x0 + (a*(x1-x0)+det2)/det;
					ys = y0 + (a*(y1-y0)+det2)/det;
					if (dist(x0, y0, xs, ys) <= SPLTTOL) {
						continue;
					}
					if (dist(x1, y1, xs, ys) <= SPLTTOL) {
						continue;
					}
					objectop(i, UNDEL, DEL);
					j = objalloc(LINE);
					copyattr(j, i);
					lineupdate(i, x0, y0, xs, ys);
					lineupdate(j, xs, ys, x1, y1);
					objectop(i, DEL, UNDEL);
					objectop(j, DEL, UNDEL);
				}
			}
		}
	}
}
