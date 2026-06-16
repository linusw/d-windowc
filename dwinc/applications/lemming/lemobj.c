/*
 * lemobj.c - object dispatch
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

objresize(i)
int	i;
{
	switch(Otype) {
	case LINE:
		/* lineresize(i); */
		break;
	case TEXT:
		textresize(i); 
		break;
	case BOX: 
		/* boxresize(i); */
		break;
	case ELLI:
		/* elliresize(i); */
		break;
	}
	return;
}

objnearpt(i, x, y)
int	i;
int	x;
int	y;
{
	int	ret;

	switch(Otype) {
	case LINE: 
		ret = linenearpt(i, x, y);
		break;
	case TEXT: 
		ret = textnearpt(i, x, y);
		break;
	case BOX:  
		ret = boxnearpt(i, x, y);
		break;
	case ELLI: 
		ret = ellinearpt(i, x, y);
		break;
	}
	return(ret);
}

objinrect(i, xl, yl, xh, yh)
int	i;
int	xl;
int	yl;
int	xh;
int	yh;
{
	int	ret;

	switch(Otype) {
	case TEXT: 
		ret = textinrect(i, xl, yl, xh, yh);
		break;
	case LINE: 
		ret = lineinrect(i, xl, yl, xh, yh);
		break;
	case BOX:  
		ret = boxinrect(i, xl, yl, xh, yh);
		break;
	case ELLI: 
		ret = elliinrect(i, xl, yl, xh, yh);
		break;
	}
	return(ret);
}

objcantug(i, x, y)
int	i;
int	x;
int	y;
{
	int	ret;

	switch(Otype) {
	case TEXT:
		ret = textcantug(i, x, y);
		break;
	case LINE:
		ret = linecantug(i, x, y);
		break;
	case BOX:
		ret = boxcantug(i, x, y);
		break;
	case ELLI:
		ret = ellicantug(i, x, y);
		break;
	}
	return(ret);
}

objtug(i, xs, ys, xe, ye)
int	i;
int	xs;
int	ys;
int	xe;
int	ye;
{
	switch(Otype) {
	case TEXT:
		texttug(i, xs, ys, xe, ye);
		break;
	case LINE:
		linetug(i, xs, ys, xe, ye);
		break;
	case BOX:
		boxtug(i, xs, ys, xe, ye);
		break;
	case ELLI:
		ellitug(i, xs, ys, xe, ye);
		break;
	}
	return;
}

objectalign(i, x, y)
int	i;
int	*x;
int	*y;
{
	switch(Otype) {
	case TEXT:
		textalign(i, x, y);
		break;
	case BOX:
		boxalign(i, x, y);
		break;
	case LINE:
		linealign(i, x, y);
		break;
	case ELLI:
		ellialign(i, x, y);
		break;
	}
	return;
}

objmove(i, x, y)
int	i;
int	x;
int	y;
{
	switch(Otype) {
	case LINE:
		linemove(i, x, y);
		break;
	case TEXT:
		textmove(i, x, y);
		break;
	case BOX:
		boxmove(i, x, y);
		break;
	case ELLI:
		ellimove(i, x, y);
		break;
	}
	return;
}

objaffine(i, m11, m12, m21, m22)
int	i;
double	m11;
double	m12;
double	m21;
double	m22;
{
	switch(Otype) {
	case LINE:
		lineaffine(i, m11, m12, m21, m22);
		break;
	case TEXT:
		textaffine(i, m11, m12, m21, m22);
		break;
	case BOX:
		boxaffine(i, m11, m12, m21, m22);
		break;
	case ELLI:
		elliaffine(i, m11, m12, m21, m22);
		break;
	}
	return;
}

objdraw(i, col)
int	i;
int	col;
{
	switch(Otype) {
	case LINE:
		linedraw(i, col);
		break;
	case TEXT:
		textdraw(i, col);
		break;
	case BOX:
		boxdraw(i, col);
		break;
	case ELLI:
		ellidraw(i, col);
		break;
	}
	return;
}
