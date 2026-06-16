/*
 * lemspecial.c - extra functions for random applications
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"
#include	<math.h>

specialfunc()
{
	char	ch;

	msgpost("<F>lip <C>cw <M>agnify <R>otate <S>tretch <A>lign: ");
	ch = getstroke();
	switch(UC(ch)) {
	case 'F':
		flip();
		break;
	case 'C':
		ccw();
		break;
	case 'M':
		magnify();
		break;
	case 'R':
		rotate();
		break;
	case 'S':
		stretch();
		break;
	case 'A':
		align();
		break;
	default:
		msgpost("unknown transformation");
		break;
	}
	return;
}

transform(m11, m12, m21, m22)
double	m11;
double	m12;
double	m21;
double	m22;
{
	int	i;

	/*
	 * Record inverse transformation and set undo flag for undoing.
	 */
	undo = UNDOAFF;
	unx = markx;
	uny = marky;
	un11 = m11;
	un12 = m12;
	un21 = m21;
	un22 = m22;

	/*
	 * Now do the transformations.
	 */
	for (i = 1 ; i < lastobj ; i++) {
		if (Osel) {
			objectop(i, SEL, DEL);
			objmove(i, -markx, -marky);
			objaffine(i, m11, m12, m21, m22);
			objmove(i,  markx,  marky);
			objresize(i);
			objectop(i, DEL, SEL);
		}
	}
	return;
}

flip()
{
	if (markon) {
		transform(-1.0, 0.0, 0.0, 1.0);
		msgpost("flip done");
	}
	else {
		msgpost("flip -- no mark present");
	}
	return;
}

ccw()
{
	if (markon) {
		transform(0.0, -1.0, 1.0, 0.0);
		msgpost("ccw turn done");
	}
	else {
		msgpost("ccw -- no mark present");
	}
	return;
}

magnify()
{
	int	xx1;
	int	yy1;
	int	xx2;
	int	yy2;
	int	xs;
	int	ys;
	int	xe;
	int	ye;
	double	mag;
	double	outlen;

	if (findmark(&xx1, &yy1, &xx2, &yy2)) {
		xs = xx2 - markx;
		ys = yy2 - marky;
		xe = xx1 - markx;
		ye = yy1 - marky;
		outlen = xs * xs + ys * ys;
		if (outlen != 0.0) {
			mag = sqrt((double)(xe * xe + ye * ye) / outlen);
			mag = (mag < 0.1) ? 0.1 : (mag > 10.0 ? 10.0 : mag);
			transform(mag, 0.0, 0.0, mag);
			msgpost("magnify done");
		}
		else {
			msgpost("null magnify ignored");
		}
	}
	return;
}

stretch()
{
	int	xx1;
	int	yy1;
	int	xx2;
	int	yy2;
	int	xs;
	int	ys;
	int	xe;
	int	ye;
	double	xmag;
	double	ymag;

	if (findmark(&xx1, &yy1, &xx2, &yy2)) {
		xs = xx2 - markx;
		ys = yy2 - marky;
		xe = xx1 - markx;
		ye = yy1 - marky;
		xmag = (xs == 0) ? 1.0 : (double)(xe) / xs;
		ymag = (ys == 0) ? 1.0 : (double)(ye) / ys;
		xmag = (xmag < 0.1) ? 0.1 : (xmag > 10.0 ? 10.0 : xmag);
		ymag = (ymag < 0.1) ? 0.1 : (ymag > 10.0 ? 10.0 : ymag);
		transform(xmag, 0.0, 0.0, ymag);
		msgpost("stretch done");
	}
	return;
}

rotate()
{
	int	xx1;
	int	yy1;
	int	xx2;
	int	yy2;
	int	xs;
	int	ys;
	int	xe;
	int	ye;
	double	s;
	double	c;
	double	hy;

	if (findmark(&xx1, &yy1, &xx2, &yy2)) {
		xs = xx2 - markx;
		ys = yy2 - marky;
		xe = xx1 - markx;
		ye = yy1 - marky;
		hy = sqrt((double)((xs * xs + ys * ys) * (xe * xe + ye * ye)));
		if (hy != 0.0) {
			c = (xs * xe + ys * ye) / hy;
			s = (xs * ye - xe * ys) / hy;
			transform(c, -s, s, c);
			msgpost("rotate done");
		}
		else {
			msgpost("null rotation ignored");
		}
	}
	return;
}

align()
{
	int	xx1;
	int	yy1;
	int	xx2;
	int	yy2;
	int	xs;
	int	ys;
	int	xe;
	int	ye;
	int	scale;
	double	m11;
	double	m12;
	double	m21;
	double	m22;
	double	det;

	if (findmark(&xx1, &yy1, &xx2, &yy2)) {
		xs = xx2 - markx;
		ys = yy2 - marky;
		xe = xx1 - markx;
		ye = yy1 - marky;
		scale = MAX(MAX(ABS(xs), ABS(ys)), MAX(ABS(xe), ABS(ye)));
		det = xe * ys - xs * ye; 
		m11 = (double)(ys * scale) / det;
		m12 = (double)(-xs * scale) / det;
		m21 = (double)(-ye * scale) / det;
		m22 = (double)(xe * scale) / det;
		transform(m11, m12, m21, m22);
		msgpost("align done");
	}
	return;
}

findmark(xx1, yy1, xx2, yy2)
int	*xx1;
int	*yy1;
int	*xx2;
int	*yy2;
{
	int		i;
	int		s;
	int		e;
	int		arrow;
	int		straight;
	register pel	objp;

	arrow = straight = 0;
	if (!markon) {
		msgpost("transform: no mark present");
		return(0);
	}
	else {
		for (i = 1 ; i < lastobj ; i++) {
			objp = objs[i];
			if (POtype != LINE) {
				continue;
			}
			s = (POxs == markx) && (POys == marky);
			e = (POxe == markx) && (POye == marky);
			if (s || e) {
				switch (POalign) {
				case ALIGNCENT:
					*xx1 = s ? POxe : POxs;
					*yy1 = s ? POye : POys;
					straight++;
					break;
				case ALIGNLEFT:	    
					if (s) {
						msgpost("transform: arrowhead at origin");
						return(0);
					}
					*xx2 = POxs;
					*yy2 = POys;
					arrow++;
					break;
				case ALIGNRGHT:
					if (e) {
						msgpost("transform: arrowhead at origin");
						return(0);
					}
					*xx2 = POxe;
					*yy2 = POye;
					arrow++;
					break;
				}
			}
		}
	}
	if ((arrow == 1) && (straight == 1)) {
		return(1);
	}

	/*
	 * Errors .
	 */
	if (arrow + straight == 0) {
		msgpost("transform: no basis vectors at mark");
	}
	else if (arrow != 1) {
		msgpost("transform: exactly one arrow basis vector needed");
	}
	else if (straight != 1) {
		msgpost("transform: exactly one non-arrow basis vector needed");
	}
	return(0);
}
