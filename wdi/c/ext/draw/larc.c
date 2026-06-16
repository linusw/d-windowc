/* larc.c */

/* 1986-05-29, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw an arc with center in xc,yc, starting at xs, ys, and of length the
 * absolute value of 'len'. The arc is drawn counter-clockwise if 'len' is
 * greater than zero and clockwise if 'len' is less than zero.
 * This function is much slower than v_arc() and is supplied for compatibility
 * with other window managers.
 */

/*
 * Functions in this file:
 *	v_larc()
 *	drawlarc()
 */

#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/macros.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	drawlarc(int, int, int, int, register int, register int *, register int *, int);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	drawlarc();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_larc(xc, yc, xs, ys, len, xep, yep)
Register int	xc;		/* x coordinate of center of arc */
Register int	yc;		/* y coordinate of center of arc */
Register int	xs;		/* x coordinate of starting point */
Register int	ys;		/* y coordinate of starting point */
int		len;		/* length of arc */
Register int	*xep;		/* where to put the x coordinate of the ending point */
Register int	*yep;		/* where to put the y coordinate of the ending point */
{
	Register	iwindow	*wsp;	/* pointer to internal window status */
	Register struct	bmustat	*busp;	/* pointer to drawing status */
	Register	int	r1;	/* approximate radius of arc */
	Register	int	tmp;	/* temporary */

	wsp = Gv_draw.ds_wsp;

	/*
	 * Compute an approximate value of the area occupied by the arc.
	 */
	r1 = xs - xc;
	r1 *= r1;
	tmp = ys - yc;
	r1 += tmp * tmp;

	/*
	 * Calculate an approximate value for the radius.
	 */
	r1 = v_isqrt(r1);

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

#ifdef SCA
	if (v_bmfirst(wsp, xc - r1, xc + r1, (yc - r1) / 2 - 1, (yc + r1) / 2 + 1) == NO) {
#else
	if (v_bmfirst(wsp, xc - r1, xc + r1, yc - r1, yc + r1) == NO) {
#endif /* SCA */

		/*
		 * If there is nothing to draw, simulate a drawing in order
		 * to find the ending point.
		 */
		drawlarc(xc, yc, xs, ys, len, xep, yep, NO);
	}
	else {

		/*
		 * We have to draw the arc.
		 */
		busp = &Gv_bmu;
		do {
			ACCWEMPTY();
			WTCMD(Wpr(RN_PRC0));	/* current pattern pointer */
			WTCMD(wsp->iw_prc0);

			/*
			 * Draw the arc.
			 */
			drawlarc(xc + busp->bm_offs.p_x, yc + busp->bm_offs.p_y,
				 xs + busp->bm_offs.p_x, ys + busp->bm_offs.p_y,
				 len, xep, yep, YES);
			*xep -= busp->bm_offs.p_x;
			*yep -= busp->bm_offs.p_y;

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_larc() */



/*
 * Draw the arc.
 */

static void
drawlarc(xc, yc, xs, ys, len, xep, yep, dflag)
int		xc;	/* x coordinate of origin of arc */
int		yc;	/* y coordinate of origin of arc */
int		xs;	/* x coordinate of starting point */
int		ys;	/* y coordinate of starting point */
Register int	len;	/* length of arc */
Register int	*xep;	/* where to put x coordinate of ending point */
Register int	*yep;	/* where to put y coordinate of ending point */
int		dflag;	/* draw flag */
{
	Register volatile word	  *cmdreg;	/* pointer to the command register of the ACRTC */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  int	  x;		/* x distance from origin */
	Register	  int	  y;		/* y distance from origin */
	Register	  int	  l;
	Register	  int	  flags;	/* flags */
	int			  dir;		/* drawing direction flag */

	wsp = Gv_draw.ds_wsp;
	dir = 0;
	if (len < 0) {
		dir = 1;
		len = -len;
	}
	l = 0;
	x = xs - xc;
	if (dir == 0) {
		y = yc - ys;
	}
	else {
		y = ys - yc;
	}
	cmdreg = GCADDR();

	/*
	 * Draw the arc.
	 */
	while (len > 0) {
		*xep = xc + x;
		if (dir == 0) {
			*yep = yc - y;
		}
		else {
			*yep = yc + y;
		}
		if (dflag != NO) {
			if (wsp->iw_stat & BPLANES) {
				WAITENDCMD();	/* wait until all commands has terminated */
				ACCREMPTY(flags);	/* empty the read FIFO */
				AWTCMD(Rpr(RN_PRC0), cmdreg);
				ACCRREADY();
				flags = RDFIFO();	/* save current pattern pointer */
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Amove(), cmdreg);
				AWTCMD(*xep, cmdreg);
				AWTCMD(*yep, cmdreg);
				AWTCMD(Dot(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				ACCWEMPTY();
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_mcbcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_mcfcol, cmdreg);
				AWTCMD(Wpr(RN_PRC0), cmdreg);
				AWTCMD(flags, cmdreg);
			}
			ACCWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(*xep, cmdreg);
#ifdef SCA
			AWTCMD(*yep / 2, cmdreg);
#else
			AWTCMD(*yep, cmdreg);
#endif /* SCA */
			AWTCMD(Dot(AR_DCON, wsp->iw_opclr, 0), cmdreg);
		}

		flags = 0;
		if (x < 0) {
			flags = 8;
		}
		if (y < 0) {
			flags |= 4;
		}
		if (ABS(y) < ABS(x)) {
			flags |= 2;
		}

		switch ((unsigned int)flags / 2) {
		case 0:
			if (l + x + x <= y) {
				flags++;
			}
			break;
		case 1:
			if (l + x + 1 < y + y) {
				flags++;
			}
			break;
		case 3:
			if (l + 1 < x + y + y) {
				flags++;
			}
			break;
		case 2:
			if (l + 1 < x + x + y) {
				flags++;
			}
			break;
		case 6:

			if (l + y + 1 < x + x) {
				flags++;
			}
			break;
		case 7:
			if (l + y + y + 1 < x) {
				flags++;
			}
			break;
		case 5:
			if (l + x + 1 + y + y < 0) {
				flags++;
			}
			break;
		case 4:
			if (l + x + x + 1 + y < 0) {
				flags++;
			}
			break;
		}

		switch (flags) {
		case 0:
		case 3:
			x++;
			l += x + x - y - y;
			y--;
			len -= 2;
			break;
		case 1:
		case 8:
			l += x + x + 1;
			x++;
			len--;
			break;
		case 2:
		case 7:
			l -= y + y - 1;
			y--;
			len--;
			break;
		case 5:
		case 6:
			x--;
			l -= x + x + y + y;
			y--;
			len -= 2;
			break;
		case 4:
		case 13:
			l -= x + x - 1;
			x--;
			len--;
			break;
		case 12:
		case 15:
			y++;
			l += y + y - x - x;
			x--;
			len -= 2;
			break;
		case 11:
		case 14:
			l += y + y + 1;
			y++;
			len--;
			break;
		case 9:
		case 10:
			x++;
			l += x + x + y + y;
			y++;
			len -= 2;
			break;
		}
	}	/* while (len > 0) */

	return;
}	/* end of drawlarc() */
