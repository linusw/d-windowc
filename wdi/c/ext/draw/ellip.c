/* ellip.c */

/*
 * Draw an ellipse with the center at xc,yc. The x radius is 'dx' and a/b
 * specifies the ratio between the squared x and y radiuses, i.e. (dx/dy)**2.
 */

/* 1985-10-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_ellip()
 *	gcd()
 *	bitlen()
 *	mccwe()
 *	mcwe()
 */

#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/macros.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	int	gcd(register int, register int);
static	int	bitlen(register int);
static	void	mccwe(int, int, int, int, int, word);
static	void	mcwe(int, int, int, int, int, word);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	int	gcd();
static	int	bitlen();
static	void	mccwe();
static	void	mcwe();

#endif /* __STDC__ */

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
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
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

	wsp = Gv_draw.ds_wsp;

	/*
	 * Compute an approximate value for the y radius.
	 */
	if (a >= b) {
		dy = dx;
	}
	else {
		dy = dx * dx * b + (a - 1);
		dy = v_isqrt(dy / a);
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, xc - dx, xc + dx, yc - dy, yc + dy) != NO) {

		/*
		 * We have to draw the ellipse.
		 */
		busp = &Gv_bmu;
		cmdreg = GCADDR();
		do {
			if (wsp->iw_stat & BPLANES) {
				ACCWEMPTY();
				AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
				AWTCMD(wsp->iw_prc0, cmdreg);
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				if (eflag != NO) {

					/*
					 * We must draw the ellipse manually
					 * to avoid a bug in the ACRTC.
					 */
					if (dir == C_CCW) {
						mccwe(xc + busp->bm_offs.p_x, yc + busp->bm_offs.p_y,
						      a, b, dx, Dot(AR_DCON, wsp->iw_andclr, 0));
					}
					else {
						mcwe(xc + busp->bm_offs.p_x, yc + busp->bm_offs.p_y,
						     a, b, dx, Dot(AR_DCON, wsp->iw_andclr, 0));
					}
					ACCWEMPTY();
				}
				else {
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
					AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
					ACCWEMPTY();
					AWTCMD(Elps(dir, AR_DCON, wsp->iw_andclr, 0), cmdreg);
					AWTCMD(a, cmdreg);
					AWTCMD(b, cmdreg);
					AWTCMD(dx, cmdreg);
				}
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_mcbcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_mcfcol, cmdreg);
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
			AWTCMD(wsp->iw_prc0, cmdreg);
			if (eflag != NO) {

				/*
				 * We must draw the ellipse manually
				 * to avoid a bug in the ACRTC.
				 */
				if (dir == C_CCW) {
					mccwe(xc + busp->bm_offs.p_x, yc + busp->bm_offs.p_y,
					      a, b, dx, Dot(AR_DCON, wsp->iw_opclr, 0));
				}
				else {
					mcwe(xc + busp->bm_offs.p_x, yc + busp->bm_offs.p_y,
					     a, b, dx, Dot(AR_DCON, wsp->iw_opclr, 0));
				}
			}
			else {
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
				AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
				AWTCMD(Elps(dir, AR_DCON, wsp->iw_opclr, 0), cmdreg);
				AWTCMD(a, cmdreg);
				AWTCMD(b, cmdreg);
				AWTCMD(dx, cmdreg);
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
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

static void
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

	cmdreg = GCADDR();
	statreg = GSADDR();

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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

static void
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

	cmdreg = GCADDR();
	statreg = GSADDR();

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
		AACCWEMPTY(statreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(xc + x, cmdreg);
		AWTCMD(yc + y, cmdreg);
		AWTCMD(dotcmd, cmdreg);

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
