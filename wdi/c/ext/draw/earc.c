/* earc.c */

/* 1985-10-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw an ellipse arc starting at xs,ys and ending at xe,ye. The center of
 * the arc is at xc,yc and a/b specifies the ratio between the squared x and y
 * radiuses.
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
v_earc(a, b, xc, yc, xs, ys, xe, ye, dir)
int	a;
int	b;
int	xc;		/* x coordinate of center of arc */
int	yc;		/* y coordinate of center of arc */
int	xs;		/* x coordinate of starting point */
int	ys;		/* y coordinate of starting point */
int	xe;		/* x coordinate of ending point */
int	ye;		/* y coordinate of ending point */
int	dir;		/* drawing direction */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	wsp = Gv_draw.ds_wsp;
	if (dir == 0) {
		dir = C_CCW;
	}
	else {
		dir = C_CW;
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	/*
	 * It is difficult to compute the area occupied by the ellipse arc
	 * so specify the whole clipping area.
	 * THIS SHOULD BE IMPROVED.
	 */
	if (v_bmfirst(wsp, wsp->iw_clar.r_o.p_x, wsp->iw_clar.r_c.p_x,
	    wsp->iw_clar.r_o.p_y, wsp->iw_clar.r_c.p_y) != NO) {

		/*
		 * We have to draw the ellipse arc.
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
				AWTCMD(Aearc(dir, AR_DCON, wsp->iw_andclr, 0), cmdreg);
				AWTCMD(a, cmdreg);
				AWTCMD(b, cmdreg);
				AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
				AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
				AWTCMD(xe + busp->bm_offs.p_x, cmdreg);
				AWTCMD(ye + busp->bm_offs.p_y, cmdreg);
				ACCWEMPTY();
				if ((wsp->iw_stat & OFFEP) == 0) {
					AWTCMD(Dot(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				}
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
			AWTCMD(Aearc(dir, AR_DCON, wsp->iw_opclr, 0), cmdreg);
			AWTCMD(a, cmdreg);
			AWTCMD(b, cmdreg);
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
}	/* end of v_earc() */
