/*
 * lemgroup.c - object group maintenance
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

addgroup()
{
	int		i;
	int		g;
	register pel	objp;

	g = uniquegroup();
	for (i = 1 ; i < lastobj ; i++) {
		objp = objs[i];
		if (POsel) {
			POgroup = g;
		}
	}
	return;
}

removegroup()
{
	int		i;
	register pel	objp;

	for (i = 1 ; i < lastobj ; i++) {
		objp = objs[i];
		if (POgroup) {
			POgroup = 0;
		}
	}
	return;
}

uniquegroup()
{
	int	i;
	int	groups[256];

	for (i = 0 ; i < 256 ; i++) {
		groups[i] = 0;
	}
	for (i = 1 ; i < lastobj ; i++) {
		groups[Ogroup]++;
	}
	for (i = 1 ; i < 256 ; i++) {
		if (groups[i] == 0) {
			break;
		}
	}
	return(groups[i] == 0 ? i : 0);
}
