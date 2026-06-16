/* arc.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw an arc with center in xc,yc, starting at xs, ys, and ending at xe,ye.
 * The arc is not drawn if the distance between the starting point and the
 * center differs more than a factor of two from the distance between the
 * ending point and the center.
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

int
v_arc(xc, yc, xs, ys, xe, ye, dir)
Register int	xc;		/* x coordinate of center of arc */
Register int	yc;		/* y coordinate of center of arc */
int		xs;		/* x coordinate of starting point */
int		ys;		/* y coordinate of starting point */
int		xe;		/* x coordinate of ending point */
int		ye;		/* y coordinate of ending point */
int		dir;		/* drawing direction */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of the ACRTC */
	Register	  int	  r1;		/* approximate radius of arc */
	Register	  int	  r2;		/* used to check for proper arc */
	int			  tmp;		/* temporary */

	tsp = &gt_ts;
	if (dir == 0) {
		dir = C_CCW;
	}
	else {
		dir = C_CW;
	}

	/*
	 * Compute an approximate value of the area occupied by the arc.
	 */
	r1 = xe - xc;
	r1 *= r1;
	tmp = ye - yc;
	r1 += tmp * tmp;
	r2 = xs - xc;
	r2 *= r2;
	tmp = ys - yc;
	r2 += tmp * tmp;
	if (r1 > 4 * r2 || r2 > 4 * r1) {

		/*
		 * The given points are far from representing an arc.
		 */
		return(DRW_ERR);
	}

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
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xs, cmdreg);
		Accwempty();
		Awtcmd(ys, cmdreg);
		Awtcmd(Aarc(dir, AR_DCON, tsp->t_andclr, 0), cmdreg);
		Awtcmd(xc, cmdreg);
		Awtcmd(yc, cmdreg);
		Awtcmd(xe, cmdreg);
		Awtcmd(ye, cmdreg);
		if ((tsp->t_stat & OFFEP) == 0) {
			Awtcmd(Dot(AR_DCON, tsp->t_andclr, 0), cmdreg);
		}
		Accwempty();
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}
	Accwempty();
	Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
	Awtcmd(tsp->t_prc0, cmdreg);
	Awtcmd(Amove(), cmdreg);
	Awtcmd(xs, cmdreg);
	Awtcmd(ys, cmdreg);
	Accwempty();
	Awtcmd(Aarc(dir, AR_DCON, tsp->t_opclr, 0), cmdreg);
	Awtcmd(xc, cmdreg);
	Awtcmd(yc, cmdreg);
	Awtcmd(xe, cmdreg);
	Awtcmd(ye, cmdreg);
	if ((tsp->t_stat & OFFEP) == 0) {
		Awtcmd(Dot(AR_DCON, tsp->t_opclr, 0), cmdreg);
	}

	return(DRW_OK);
}	/* end of v_arc() */
