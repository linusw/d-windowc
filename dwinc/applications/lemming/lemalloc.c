/*
 * lemalloc.c -- allocation routines useful to the whole lemming family
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include "lem.h"

char *
salloc(s)
char	*s;
{
	char	*out;
	char	*calloc();

	if ((out = calloc((unsigned int)(strlen(s) + 1), sizeof(char))) == NULL) {
		err("out of memory in salloc()", (char *)NULL);
	}
	(void)strcpy(out, s);
	return(out);
}

objfree(i)
int	i;
{
	register pel	objp;

	objp = objs[i];
	if (POtext != NULL) {
		free(POtext);
		POtext = NULL;
	}
	free(objp);
	objs[i] = 0;
}

objalloc(t)
int	t;
{
	int		i;
	register pel	objp;
	char		*calloc();

	if (lastobj == MAXOBJS) {
		for (i = 1 ; i < lastobj ; i++) {
			if (Odel) {
				break;
			}
		}
		if (i == lastobj) {
			err("out of object space", (char *)NULL);
		}
		objfree(i);
	}
	else {
		i = lastobj++;
		objs[i] = (pel)(calloc((unsigned int)1, sizeof(el)));
	}
	objp = objs[i];
	POtext = 0;
	POtype = t;
	POalign= galign;
	POemph = gemph;
	POsize = gsize;
	return(i);
}

objcompress()
{
	int	i;
	int	j;

	for (i = 1 ; i < lastobj ; i++) {
		if (Onotdel) {		/* look for a hole */
			continue;
		}
		for(j = i + 1 ; j < lastobj ; j++) {
			pel	tmp;

			if (objs[j]->stat == DEL) {	/* look for non-hole */
				continue;
			}
			tmp = objs[j];
			objs[j] = objs[i];
			objs[i] = tmp;
			break;
		}
	}
	for (i = lastobj - 1 ; i > 0 ; i--) {
		if (Odel) {
			objfree(i);
		}
		else {
			break;
		}
	}
	lastobj = i+1;
}

objnew(i)
int	i;
{
	Ostat = DEL;
	Ogroup = 0;
	objectop(i, DEL, UNDEL);
}
