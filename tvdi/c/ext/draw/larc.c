/* larc.c */

/*
 * Draw an arc counter-clockwise with center in xc,yc, starting at xs, ys,
 * and of length len.
 * This function is much slower than v_arc() and is supplied for compatibility
 * reasons.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_larc()
 *	drawlarc()
 */

#include	<tvdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#define		Abs(x)		(((x) >= 0) ? (x) : -(x))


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
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}
	Accwempty();
	Wtcmd(Wpr(RN_PRC0));	/* current pattern pointer */
	Wtcmd(gt_ts.t_prc0);

	/*
	 * Draw the arc.
	 */
	drawlarc(xc, yc, xs, ys, len, xep, yep);

	return(DRW_OK);
}	/* end of v_larc() */



/*
 * Draw the arc.
 */

static
drawlarc(xc, yc, xs, ys, len, xep, yep)
int		xc;	/* x coordinate of origin of arc */
int		yc;	/* y coordinate of origin of arc */
int		xs;	/* x coordinate of starting point */
int		ys;	/* y coordinate of starting point */
Register int	len;	/* length of arc */
Register int	*xep;	/* where to put x coordinate of ending point */
Register int	*yep;	/* where to put y coordinate of ending point */
{
	Register volatile word	  *cmdreg;	/* pointer to the command register of the ACRTC */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  int	  x;		/* x distance from origin */
	Register	  int	  y;		/* y distance from origin */
	Register	  int	  l;
	Register	  int	  flags;	/* flags */

	tsp = &gt_ts;
	l = 0;
	x = xs - xc;
	y = yc - ys;
	cmdreg = Gcaddr();

	/*
	 * Draw the arc.
	 */
	while (len > 0) {
		*xep = xc + x;
		*yep = yc - y;
		if (tsp->t_stat & BPLANES) {
			Waitendcmd();	/* wait until all commands has terminated */
			Accrempty(flags);	/* empty the read FIFO */
			Awtcmd(Rpr(RN_PRC0), cmdreg);
			Accrready();
			flags = Rdfifo();	/* save current pattern pointer */
			Awtcmd(Wpr(RN_CL0), cmdreg);
			Awtcmd(tsp->t_ibmask, cmdreg);
			Awtcmd(Wpr(RN_CL1), cmdreg);
			Awtcmd(tsp->t_ibmask, cmdreg);
			Awtcmd(Amove(), cmdreg);
			Awtcmd(*xep, cmdreg);
			Awtcmd(*yep, cmdreg);
			Awtcmd(Dot(AR_DCON, tsp->t_andclr, 0), cmdreg);
			Accwempty();
			Awtcmd(Wpr(RN_CL0), cmdreg);
			Awtcmd(tsp->t_mtbcol, cmdreg);
			Awtcmd(Wpr(RN_CL1), cmdreg);
			Awtcmd(tsp->t_mtfcol, cmdreg);
			Awtcmd(Wpr(RN_PRC0), cmdreg);
			Awtcmd(flags, cmdreg);
		}
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(*xep, cmdreg);
		Awtcmd(*yep, cmdreg);
		Awtcmd(Dot(AR_DCON, tsp->t_opclr, 0), cmdreg);

		flags = 0;
		if (x < 0) {
			flags = 8;
		}
		if (y < 0) {
			flags |= 4;
		}
		if (Abs(y) < Abs(x)) {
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
