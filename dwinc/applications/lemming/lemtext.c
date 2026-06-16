/*
 * lemtext.c - text primitives
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"
#include	"lemfont.h"

textadd(x0, y0, s)
int	x0;
int	y0;
char	*s;
{
	int		i;
	register pel	objp;

	if ((!s) || (strlen(s) == 0)) {
		return;
	}
	i = objalloc(TEXT);
	objp = objs[i];
	POtext = salloc(s);
	POxs = x0;
	POys = y0;
	textresize(i);
	objnew(i);
	return;
}

textresize(i)
int	i;
{
	register pel	objp;

	objp = objs[i];
	POxe = fontmeasure(bfont[POsizer], POtext, POemph);
	POye = lemfont[POsizer].psize;
	return;
}

textnearpt(i, x, y)
int	i;
int	x;
int	y;
{
	int		oxlt;
	int		oylt;
	int		oxht;
	int		oyht;
	register pel	objp;

	objp = objs[i];
	oxlt = POxlt;
	oylt = POylt;
	oxht = POxht;
	oyht = POyht;
	return(ptinrect(x, y, oxlt, oylt, oxht, oyht, TEXTTOL));	/* must be ON the text */
}

textinrect(i, xl, yl, xh, yh)
int	i;
int	xl;
int	yl;
int	xh;
int	yh;
{
	int		oxlt;
	int		oylt;
	int		oxht;
	int		oyht;
	register pel	objp;

	objp = objs[i];
	oxlt = POxlt;
	oylt = POylt;
	oxht = POxht;
	oyht = POyht;
	return(ptinrect(oxlt, oylt, xl, yl, xh, yh, TEXTTOL) &&
	       ptinrect(oxht, oyht, xl, yl, xh, yh, TEXTTOL));
}

textcantug(i, x, y)
int	i;
int	x;
int	y;
{
	return(textnearpt(i, x, y));
}

texttug(i, xs, ys, xe, ye)
int	i;
int	xs;
int	ys;
int	xe;
int	ye;
{
	register pel	objp;

	objp = objs[i];
	POxs += xe - xs;
	POys += ye - ys;
	return;
}

textalign(i, x, y)
int	i;
int	*x;
int	*y;
{
	register pel	objp;

	objp = objs[i];
	*x = POxs;
	*y = POys;
	return;
}

textmove(i, x, y)
int	i;
int	x;
int	y;
{
	register pel	objp;

	objp = objs[i];
	POxs += x;
	POys += y;
	return;
}

textaffine(i, m11, m12, m21, m22)
int	i;
double	m11;
double	m12;
double	m21;
double	m22;
{
	objsupaffine(i, m11, m12, m21, m22, 0);
	return;
}

textdraw(i, col)
int	i;
int	col;
{
	register pel	objp;

	objp = objs[i];
	fontwrite(POsizer, POxlt, POys, POtext, POemph, col);
	return;
}
