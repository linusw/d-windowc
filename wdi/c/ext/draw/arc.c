/* arc.c */

/* 1985-10-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw an arc with center in xc,yc, starting at xs, ys, and ending at xe,ye.
 * The arc is not drawn if the distance between the starting point and the
 * center differs more than a factor of two from the distance between the
 * ending point and the center.
 */

#include	<wdi.h>
#include	<wdidraw.h>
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
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of the ACRTC */
	Register	  int	  r1;		/* approximate radius of arc */
	Register	  int	  r2;		/* used to check for proper arc */
	int			  tmp;		/* temporary */

	wsp = Gv_draw.ds_wsp;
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

	/*
	 * Calculate an approximate value for the radius.
	 */
	if (r2 > r1) {
		r1 = r2;
	}
	r1 = v_isqrt(r1);

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, xc - r1, xc + r1, yc - r1, yc + r1) != NO) {

		/*
		 * We have to draw the arc.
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
				AWTCMD(Amove(), cmdreg);
				AWTCMD(xs + busp->bm_offs.p_x, cmdreg);
				ACCWEMPTY();
				AWTCMD(ys + busp->bm_offs.p_y, cmdreg);
				AWTCMD(Aarc(dir, AR_DCON, wsp->iw_andclr, 0), cmdreg);
				AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
				AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
				AWTCMD(xe + busp->bm_offs.p_x, cmdreg);
				AWTCMD(ye + busp->bm_offs.p_y, cmdreg);
				if ((wsp->iw_stat & OFFEP) == 0) {
					AWTCMD(Dot(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				}
				ACCWEMPTY();
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_mcbcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_mcfcol, cmdreg);
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
			AWTCMD(wsp->iw_prc0, cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(xs + busp->bm_offs.p_x, cmdreg);
			AWTCMD(ys + busp->bm_offs.p_y, cmdreg);
			ACCWEMPTY();
			AWTCMD(Aarc(dir, AR_DCON, wsp->iw_opclr, 0), cmdreg);
			AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
			AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
			AWTCMD(xe + busp->bm_offs.p_x, cmdreg);
			AWTCMD(ye + busp->bm_offs.p_y, cmdreg);
			if ((wsp->iw_stat & OFFEP) == 0) {
				AWTCMD(Dot(AR_DCON, wsp->iw_opclr, 0), cmdreg);
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_arc() */
