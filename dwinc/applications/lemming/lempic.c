/*
 * lempic.c - PIC output processor
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

#define		PTSSCALE	96.0
#define		PENSCALE	12	/* ln03 dimp troff drivers like 13 (!a common PntSz) */

int	curx;
int	cury;
int	curw;
int	curh;
int	ps;
int	pemph;

FILE	*f;

writepicint(fname)
char	*fname;
{
	int		i;
	register pel	objp;

	f = (fname && (strlen(fname) > 1)) ? fopen(fname, "w") : 0;
	if (f) {
		curx = cury = curw = curh = ps = pemph = -1;
		(void)fprintf(f, ".PS\n");
		for (i = 1 ; i < lastobj ; i++) {
			objp = objs[i];
			if (POdel) {
				continue;
			}
			switch (POtype) {
			case TEXT:
				ptext(i);
				at(POxs, POys);
				break;
			case LINE:
				thick(i);
				pline(i);
				em(i);
				from(POxs, POys);
				to(POxe, POye);
				break;
			case BOX:
				thick(i);
				(void)fprintf(f, "box");
				em(i);
				at(POx, POy);
				size(POw, POh);
				break;
			case ELLI:
				thick(i);
				(void)fprintf(f, "ellipse");
				em(i);
				at(POx, POy);
				size(POw, POh);
				break;
			}
			(void)fprintf(f, ";\n");
		}
		(void)fprintf(f, ".PE\n");
		(void)fclose(f);
		msgpost("pic output done");
	}
	else {
		msgpost("pic output failed");
	}
	free(fname);
	return;
}


writepic()
{
	char	*fname;

	fname = prompt("pic file: ");
	writepicint(fname);
	free(fname);
	return;
}

thick(i)
int	i;
{
	register pel	objp;

	objp = objs[i];
	if (ps != lemfont[POsizer].thick) {
		ps = lemfont[POsizer].thick;
		(void)fprintf(f, ".ps %d\n", ps*PENSCALE);
	}
	return;
}

pt(x, y)
int	x;
int	y;
{
	(void)fprintf(f, " %.3fi,%.3fi", (double)(x) / PTSSCALE, (double)(y) / PTSSCALE);
	return;
}

at(x, y)
int	x;
int	y;
{
	(void)fprintf(f, " at");
	pt(x, y);
	return;
}

from(x, y)
int	x;
int	y;
{
	if ((x == curx) && (y == cury)) {
		return;
	}
	(void)fprintf(f, " from");
	pt(x, y);
	curx = x;
	cury = y;
	return;
}

to(x, y)
int	x;
int	y;
{
	(void)fprintf(f, " to");
	pt(x, y);
	curx = x;
	cury = y;
	return;
}

size(w, h)
int	w;
int	h;
{
	w = ABS(w);
	h = ABS(h);
	if ((w == curw) && (h == curh)) {
		(void)fprintf(f, " same");
	}
	else {
		(void)fprintf(f, " wid %.3fi ht %.3fi", (double)(w) / PTSSCALE, (double)(h) / PTSSCALE);
		curw = w;
		curh = h;
	}
	return;
}

ptext(i)
int	i;
{
	int		fontflag;
	char		*ft;
	register pel	objp;

	objp = objs[i];
	fontflag = ((POemph != pemph) || (lemfont[POsizer].psize != ps));
	pemph = POemph;
	ps = lemfont[POsizer].psize;
	(void)fprintf(f, "\"");
	if (fontflag) {
		switch(POemph) {
		case EMPHNONE:
			ft = lemfont[POsizer].tyr;
			break;
		case EMPHBOLD:
			ft = lemfont[POsizer].tyb;
			break;
		case EMPHITAL:
			ft = lemfont[POsizer].tyi;
			break;
		}
		(void)fprintf(f, "\\f%s%s", strlen(ft) > 1 ? "(" : "", ft);
	}
	(void)fprintf(f, "\\s%d%s\"", lemfont[POsizer].psize, POtext);
	switch(POalign) {
	case ALIGNLEFT:
		(void)fprintf(f, " ljust");
		break;
	case ALIGNRGHT:
		(void)fprintf(f, " rjust");
		break;
	case ALIGNCENT:
		break;
	default:
		break;
	}
	return;
}

pline(i)
int	i;
{
	(void)fprintf(f, "line");
	switch(Oalign) {
	case ALIGNLEFT:
		(void)fprintf(f, " <-");
		break;
	case ALIGNRGHT:
		(void)fprintf(f, " ->");
		break;
	case ALIGNCENT:
		break;
	default:
		break;
	}
	return;
}

em(i)
int	i;
{
	switch(Oemph) {
	case EMPHBOLD:
		(void)fprintf(f, " dashed");
		break;
	case EMPHITAL:
		(void)fprintf(f, " dotted");
		break;
	case EMPHNONE:
		break;
	default:
		break;
	}
	return;
}
