/*
 * lemio.c - I/O routines
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

writefile()
{
	int		i;
	char		*fname;
	FILE		*f;
	register pel	objp;

	if (lastobj == 1) {
		return;		/* nothing on display -- fast return */
	}
	fname = prompt("output file: ");
	f = (fname && (strlen(fname) > 1)) ? fopen(fname, "w") : 0;
	if (f) {
		(void)fprintf(f, "LEMMING %d\n", VERNO);
		for (i = 1 ; i < lastobj ; i++) {
			objp = objs[i];
			if (POnotdel) {
				(void)fprintf(f, "%c %d %d %d %d %d %c %c",
					      POtype, POxs, POys, POxe, POye, POsize, POalign, POemph);
				if (POtext && strlen(POtext)) {
					(void)fprintf(f, " \\%s", POtext);
				}
				(void)fprintf(f, "\n");
			}
		}
		(void)fclose(f);
		changes = 0;
		msgpost("output done");
	}
	else {
		msgpost("output failed");
	}
	free(fname);
	return;
}

readfileint(fname)
char	*fname;
{
	int		i;
	int		g;
	int		ver;
	char		*s;
	char		fline[MAXCHAR+50];
	FILE		*f;
	register pel	objp;

	f = 0;
	if (fname && (strlen(fname) > 0)) {
		f = fopen(fname, "r");
		if (!f) {
			char	filename[100];

			(void)sprintf(filename, "%s.%s", fname, LEMEXTN);
			f = fopen(filename, "r");
		}
	}
	if (f) {
		(void)fgets(fline, sizeof(fline), f);
		if ((sscanf(fline, "LEMMING %d", &ver) == 1) && (ver == VERNO)) {
			g = uniquegroup();
			for ( ; ; ) {
				int	x0;
				int	y0;
				int	x1;
				int	y1;
				int	size;

				(void)fgets(fline, sizeof(fline), f);
				if (feof(f)) {
					break;
				}
				i = objalloc(0);
				objp = objs[i];
				(void)sscanf(fline, "%c %d %d %d %d %d %c %c", &POtype, &x0, &y0,
					     &x1, &y1, &size, &POalign, &POemph);
				POxs = x0;
				POys = y0;
				POxe = x1;
				POye = y1;
				POsize = size;

				/*
				 * Possible input text.
				 */
				s = fline;
				while ((*s) && (*s != '\\')) {
					s++;
				}
				if (*s == '\\') {
					s++;
				}
				if (*s) {
					s[strlen(s)-1] = '\0';	/* snuff trailing CR */
				}
				POtext = (s && strlen(s)) ? salloc(s) : 0;

				/*
				 * Now assign attributes.
				 */
				POgroup = g;
				POstat = DEL;
				objresize(i);
				objectop(i, DEL, SEL);
			}
			(void)fclose(f);
			msgpost("input done");
		}
		else {
			msgpost("bogus input file");
		}
	}
	else {
		msgpost("input not found");
	}
	return;
}

readfile()
{
	char	*fname;

	fname = prompt("input file: ");
	readfileint(fname);
	free(fname);
	return;
}
