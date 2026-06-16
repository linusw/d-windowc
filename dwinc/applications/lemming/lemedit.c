/*
 * lemedit.c - object manipulation
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include "lem.h"

moveselect(x, y)
int	x;
int	y;
{
	int	i;

	/*
	 * Set flag and record last movement for undo.
	 */
	unx = x;
	uny = y;
	undo = UNDOMOVE;

	/*
	 * Do the move.
	 */
	if (!anysel) {
		return;
	}
	for (i = 1 ; i < lastobj ; i++) {
		if (Osel) {
			objectop(i, SEL, DEL);
			objmove(i, x, y);
			objectop(i, DEL, SEL);
		}
	}
	return;
}

tugunselect(xs, ys, xe, ye)
int	xs;
int	ys;
int	xe;
int	ye;
{
	int	i;

	/*
	 * Set flag and record last movement for undo.
	 */
	unx =  xs;
	uny =  ys;
	unxe = xe;
	unye = ye;
	undo = UNDOTUG;

	/*
	 * Do the tug.
	 */
	if (anysel) {
		return;
	}
	for (i = 1 ; i < lastobj ; i++) {
		if (Oundel && objcantug(i, xs, ys)) {
			objectop(i, UNDEL, DEL);
			objtug(i, xs, ys, xe, ye);
			objectop(i, DEL, UNDEL);
		}
	}
	return;
}

copyattr(j, i)
int	j;
int	i;
{
	register pel	objp;
	register pel	objp2;

	objp = objs[i];
	objp2 = objs[j];
	objp2->stat = POstat;
	objp2->type = POtype;
	objp2->x0 = POxs;
	objp2->y0 = POys;
	objp2->x1 = POxe;
	objp2->y1 = POye;
	objp2->align = POalign;
	objp2->emph = POemph;
	objp2->size = POsize;
	objp2->group = POgroup;
	if (POtext) {
		objp2->text = salloc(POtext);
	}
	return;
}

copysel()
{
	int		i;
	int		j;
	int		g;
	int		dx;
	int		dy;
	register pel	objp;
	register pel	objp2;

	if (!anysel) {
		return;
	}
	dx = tickflag ? tx : DEFCOPYWID;
	dy = tickflag ? ty : DEFCOPYWID;
	g = uniquegroup();
	for (i = 1 ; i < lastobj ; i++) {
		objp = objs[i];
		if (POsel) {
			j = objalloc(POtype);
			objp2 = objs[j];
			copyattr(j, i);
			objp2->x0 = POxs + dx;
			objp2->y0 = POys + dy;
			if (POtype != TEXT) {
				objp2->x1 = POxe + dx;
				objp2->y1 = POye + dy;
			}
			objp2->group = g;
			objp2->stat = DEL;
			objectop(i, SEL, UNDEL);
			objectop(j, DEL, UNDEL);
		}
	}
	if (markobj) {
		markupdate(markx + dx, marky + dy);
	}
	return;
}
