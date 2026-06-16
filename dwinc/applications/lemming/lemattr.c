/*
 * lemattr.c - change object attributes (and reset global defaults)
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include "lem.h"

remake(newtype)
int	newtype;
{
	int		i;
	register pel	objp;

	gtype = newtype;
	for (i = 1 ; i < lastobj ; i++) {
		objp = objs[i];
		if (POsel && (POtype != newtype) && (POtype != TEXT)) {
			objectop(i, SEL, DEL);
			POtype = newtype;
			objectop(i, DEL, SEL);
		}
	}
}

setattr(ch)
char	ch;
{
	switch(UC(ch)) {
	case 'B': 
		gemph = EMPHBOLD; 
		break;
	case 'I':
		gemph = EMPHITAL; 
		break;
	case 'N': 
		gemph = EMPHNONE; 
		break;
	case 'L': 
		galign = ALIGNLEFT; 
		break;
	case 'R': 
		galign = ALIGNRGHT; 
		break;
	case 'C': 
		galign = ALIGNCENT; 
		break;
	case '0': 
		gsize = 1; 
		galign = ALIGNCENT; 
		gemph = EMPHNONE; 
		break;
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9': 
		gsize = ch - '0'; 
		break;
	default: 
		return(0);		/* invalid char - fail */
	}
	return(1);	/* good char */
}

/*
 * Rewrite all objects with these attributes.
 */

forceattr()
{
	int		i;
	int		salign;
	int		semph;
	int		ssize;
	char		ch;
	register pel	objp;

	ch = getstroke();
	if (setattr(ch)) {		/* set global attributes */
		salign = galign;	/* save new global attributes */
		semph = gemph;
		ssize = gsize;
		for (i = 1 ; i < lastobj ; i++) {
			objp = objs[i];
			if (POsel) {
				objectop(i, SEL, DEL);	/* get object */
				galign = POalign;	/* set matching global attribs, */
				gemph = POemph;
				gsize = POsize;
				(void)setattr(ch);	/* reset some new attribute(s) */
				POalign = galign;	/* write back */
				POemph = gemph;
				POsize = gsize;
				objresize(i);		/* in case this changes geometry */
				objectop(i, DEL, SEL);
			}
		}
		galign = salign;	/* reset to new global attributes */
		gemph = semph;
		gsize = ssize;
	}
}
