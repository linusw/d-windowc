/*
 * lemmisc.c - low-level routines
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

redraw()
{
	int	i;

	erase();
	if (tickflag) {
		tickdraw();
	}
	for (i = 1 ; i < lastobj ; i++) {
		objectop(i, UNDEL, UNDEL);
		objectop(i, SEL, SEL);
	}
	if (markon) {
		markadd(markx, marky);
	}
	return;
}
