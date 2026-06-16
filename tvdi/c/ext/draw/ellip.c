/* ellip.c */

/*
 * Draw an ellipse with the center at xc,yc. The x radius is 'dx' and a/b
 * specifies the ratio between the squared x and y radiuses, i.e. (dx/dy)**2.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_ellip()
 *	gcd()
 *	bitlen()
 *	mccwe()
 *	mcwe()
 */

#include	<tvdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#define		ABS(x)		(((x) >= 0) ? (x) : -(x))

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_ellip(xc, yc, a, b, dx)
int		xc;		/* x coordinate of center */
int		yc;		/* y coordinate of center */
Register int	a;
Register int	b;
Register int	dx;
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  dy;		/* approximate y radius */
	Register	  int	  dir;		/* drawing direction */
	int			  eflag;	/* flag saying if we can use the ACRTC or not */

	if (dx > 0) {
		dir = C_CW;	/* draw clockwise */
	}
	else {
		dir = C_CCW;	/* draw counterclockwise */
		dx = -dx;
	}

	/*
	 * Check if the parameters are legal.
	 */
	if (a <= 0 || b <= 0 || dx == 0) {
		return(DRW_ERR);	/* not legal parameters */
	}

	/*
	 * If the bitlength of a, b, dx are La, Lb, Ldx the following
	 * limitations must be fulfilled (ACRTC limitations):
	 *   La + Ldx <= 13
	 *   Lb + Ldx <= 13
	 */
	while (dy = 13 - bitlen(dx), (bitlen(a) > dy || bitlen(b) > dy)) {

		/*
		 * Find the greatest common divisor of a and b.
		 */
		if ((dy = gcd(a, b)) != 1) {
			a /= dy;
			b /= dy;
		}
		else {

			/*
			 * There was not any, we have to approximate.
			 */
			a /= 2;
			b /= 2;
			if (a <= 0 || b <= 0) {
				return(DRW_ERR);	/* parameters became unlegal */
			}

		}
	}

	/*
	 * This test must hold to guarantee that the ACRTC does not go into an
	 * infinite loop.
	 */
	eflag = NO;
	if (a >= 2 * b * (2 * dx - 1)) {
		eflag = YES;
	}

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}
	cmdreg = Gcaddr();
	if (tsp->t_stat & BPLANES) {
		Accwempty();
		Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		Awtcmd(tsp->t_prc0, cmdreg);
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		if (eflag != NO) {

			/*
			 * We must draw the ellipse manually
			 * to avoid a bug in the ACRTC.
			 */
			if (dir == C_CCW) {
				mccwe(xc, yc, a, b, dx, Dot(AR_DCON, tsp->t_andclr, 0));
			}
			else {
				mcwe(xc, yc, a, b, dx, Dot(AR_DCON, tsp->t_andclr, 0));
			}
			Accwempty();
		}
		else {
			Accwempty();
			Awtcmd(Amove(), cmdreg);
			Awtcmd(xc, cmdreg);
			Awtcmd(yc, cmdreg);
			Accwempty();
			Awtcmd(Elps(dir, AR_DCON, tsp->t_andclr, 0), cmdreg);
			Awtcmd(a, cmdreg);
			Awtcmd(b, cmdreg);
			Awtcmd(dx, cmdreg);
		}
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}
	Accwempty();
	Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
	Awtcmd(tsp->t_prc0, cmdreg);
	if (eflag != NO) {

		/*
		 * We must draw the ellipse manually
		 * to avoid a bug in the ACRTC.
		 */
		if (dir == C_CCW) {
			mccwe(xc, yc, a, b, dx, Dot(AR_DCON, tsp->t_opclr, 0));
		}
		else {
			mcwe(xc, yc, a, b, dx, Dot(AR_DCON, tsp->t_opclr, 0));
		}
	}
	else {
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc, cmdreg);
		Awtcmd(yc, cmdreg);
		Awtcmd(Elps(dir, AR_DCON, tsp->t_opclr, 0), cmdreg);
		Awtcmd(a, cmdreg);
		Awtcmd(b, cmdreg);
		Awtcmd(dx, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_ellip() */



/*
 * This function computes the greatest common divisor of two positive integers.
 */

static int
gcd(m, n)
Register int	m;	/* the first integer */
Register int	n;	/* the second integer */
{
	Register int	tmp;	/* used for swapping */

	while ((n %= m) != 0) {
		tmp = n;
		n = m;
		m = tmp;
	}

	return(m);
}	/* end of gcd() */



/*
 * This function computes the number of bits used to represent an integer.
 */

static int
bitlen(n)
int	n;	/* integer to compute the bitlength for */
{
	Register unsigned int	x;	/* used to compute the length */
	Register	  int	blen;	/* computed bit length */

	x = (unsigned int)n;
	blen = 0;
	while (x != 0) {
		blen++;
		x >>= 1;
	}

	return(blen);
}	/* end of bitlen() */



/*
 * This function draws an ellipse (counter-clockwise) by computing the points
 * in the ellipse and setting those points. This function is used instead of
 * the ACRTC ellipse command when the ellipse parameters would cause the ACRTC
 * to go into an infinite loop (ACRTC bug).
 */

static
mccwe(xc, yc, a, b, dx, dotcmd)
int	xc;		/* x coordinate of center */
int	yc;		/* y coordinate of center */
int	a;		/* see above */
int	b;		/* see above */
int	dx;		/* x radius of ellipse */
word	dotcmd;		/* dot command used to draw pixels */
{
	Register	  int	x;		/* x coordinate relative ellipse origin */
	Register	  int	y;		/* y coordinate relative ellipse origin */
	Register	  int	e;		/* error term */
	Register	  int	ay;		/* a * y */
	Register	  int	bx;		/* b * x */
	Register	  int	etst;		/* error test term */
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register volatile word	*statreg;	/* pointer to status register of ACRTC */

	cmdreg = Gcaddr();
	statreg = Gsaddr();

	/*
	 * Make some initializations.
	 */
	x = dx;
	y = 0;
	bx = b * x;
	ay = 0;
	e = 0;

	/*
	 * Draw the first part in the first quadrant.
	 */
	while (ay < bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y++;
		e += ay;
		ay += a;
		e += ay;
		etst = e - 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x--;
			e = etst;
			bx -= b;
		}
	}

	/*
	 * Draw the second part in the first quadrant.
	 */
	while (x > 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x--;
		e -= bx;
		bx -= b;
		e -= bx;
		etst = e + 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y++;
			e = etst;
			ay += a;
		}
	}

	/*
	 * Draw the first part in the second quadrant.
	 */
	while (ay > -bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x--;
		e -= bx;
		bx -= b;
		e -= bx;
		etst = e - 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y--;
			e = etst;
			ay -= a;
		}
	}

	/*
	 * Draw the second part in the second quadrant.
	 */
	while (y > 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y--;
		e -= ay;
		ay -= a;
		e -= ay;
		etst = e - 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x--;
			e = etst;
			bx -= b;
		}
	}

	/*
	 * Draw the first part in the third quadrant.
	 */
	while (ay > bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y--;
		e -= ay;
		ay -= a;
		e -= ay;
		etst = e + 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x++;
			e = etst;
			bx += b;
		}
	}

	/*
	 * Draw the second part in the third quadrant.
	 */
	while (x < 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x++;
		e += bx;
		bx += b;
		e += bx;
		etst = e - 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y--;
			e = etst;
			ay -= a;
		}
	}

	/*
	 * Draw the first part in the fourth quadrant.
	 */
	while (bx < -ay) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x++;
		e += bx;
		bx += b;
		e += bx;
		etst = e + 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y++;
			e = etst;
			ay += a;
		}
	}

	/*
	 * Draw the second part in the fourth quadrant.
	 */
	while (y < 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y++;
		e += ay;
		ay += a;
		e += ay;
		etst = e + 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x++;
			e = etst;
			bx += b;
		}
	}

	return;
}	/* end of mccwe() */



/*
 * This function draws an ellipse (clockwise) by computing the points in the
 * ellipse and setting those points. This function is used instead of the
 * ACRTC ellipse command when the ellipse parameters would cause the ACRTC to
 * go into an infinite loop (ACRTC bug).
 */

static
mcwe(xc, yc, a, b, dx, dotcmd)
int	xc;		/* x coordinate of center */
int	yc;		/* y coordinate of center */
int	a;		/* see above */
int	b;		/* see above */
int	dx;		/* x radius of ellipse */
word	dotcmd;		/* dot command used to draw pixels */
{
	Register	  int	x;		/* x coordinate relative ellipse origin */
	Register	  int	y;		/* y coordinate relative ellipse origin */
	Register	  int	e;		/* error term */
	Register	  int	ay;		/* a * y */
	Register	  int	bx;		/* b * x */
	Register	  int	etst;		/* error test term */
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register volatile word	*statreg;	/* pointer to status register of ACRTC */

	cmdreg = Gcaddr();
	statreg = Gsaddr();

	/*
	 * Make some initializations.
	 */
	x = dx;
	y = 0;
	bx = b * x;
	ay = 0;
	e = 0;

	/*
	 * Draw the first part in the fourth quadrant.
	 */
	while (-ay < bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y--;
		e -= ay;
		ay -= a;
		e -= ay;
		etst = e - 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x--;
			e = etst;
			bx -= b;
		}
	}

	/*
	 * Draw the second part in the fourth quadrant.
	 */
	while (x > 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x--;
		e -= bx;
		bx -= b;
		e -= bx;
		etst = e - 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y--;
			e = etst;
			ay -= a;
		}
	}

	/*
	 * Draw the first part in the third quadrant.
	 */
	while (ay < bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x--;
		e -= bx;
		bx -= b;
		e -= bx;
		etst = e + 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y++;
			e = etst;
			ay += a;
		}
	}

	/*
	 * Draw the second part in the third quadrant.
	 */
	while (y < 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y++;
		e += ay;
		ay += a;
		e += ay;
		etst = e - 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x--;
			e = etst;
			bx -= b;
		}
	}

	/*
	 * Draw the first part in the second quadrant.
	 */
	while (ay < -bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y++;
		e += ay;
		ay += a;
		e += ay;
		etst = e + 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x++;
			e = etst;
			bx += b;
		}
	}

	/*
	 * Draw the second part in the second quadrant.
	 */
	while (x < 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x++;
		e += bx;
		bx += b;
		e += bx;
		etst = e + 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y++;
			e = etst;
			ay += a;
		}
	}

	/*
	 * Draw the first part in the first quadrant.
	 */
	while (ay > bx) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		x++;
		e += bx;
		bx += b;
		e += bx;
		etst = e - 2 * ay + a;
		if (ABS(etst) < ABS(e)) {
			y--;
			e = etst;
			ay -= a;
		}
	}

	/*
	 * Draw the second part in the first quadrant.
	 */
	while (y > 0) {
		Aaccwempty(statreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc + x, cmdreg);
		Awtcmd(yc + y, cmdreg);
		Awtcmd(dotcmd, cmdreg);

		y--;
		e -= ay;
		ay -= a;
		e -= ay;
		etst = e + 2 * bx + b;
		if (ABS(etst) < ABS(e)) {
			x++;
			e = etst;
			bx += b;
		}
	}

	return;
}	/* end of mcwe() */
