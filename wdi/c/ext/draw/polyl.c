/* polyl.c */

/* 1985-10-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a polyline in a window through all specified points.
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
v_polyl(n, bp)
int	n;		/* number of coordinate pairs in polyline */
pix_d	*bp;		/* coordinate pairs in polyline */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register	  pix_d	  *bptmp;	/* tempory pointer to corners */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  ntmp;		/* temporary corner count */
	Register	  int	  cnt;		/* counter */
	Register	  pix_d	  xmin;		/* left side of area occupied by polyline */
	Register	  pix_d	  xmax;		/* right side */
	Register	  pix_d	  ymin;		/* lower side */
	Register	  pix_d	  ymax;		/* upper side */

	wsp = Gv_draw.ds_wsp;
	bptmp = bp;
	if ((ntmp = --n) <= 0) {
		return(DRW_ERR);	/* illegal parameter */
	}

	/*
	 * Find the area occupied by the polyline.
	 */
	xmin = xmax = *bptmp++;
	ymin = ymax = *bptmp;
	do {
		bptmp++;
		if (*bptmp < xmin) {
			xmin = *bptmp;
		}
		else if (*bptmp > xmax) {
			xmax = *bptmp;
		}
		bptmp++;
		if (*bptmp < ymin) {
			ymin = *bptmp;
		}
		else if (*bptmp > ymax) {
			ymax = *bptmp;
		}
	} while (--ntmp > 0);

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, xmin, xmax, ymin, ymax) != NO) {

		/*
		 * We have to draw the polyline.
		 */
		busp = &Gv_bmu;
		cmdreg = GCADDR();
		do {
			if (wsp->iw_stat & BPLANES) {
				ntmp = n;
				bptmp = bp;
				ACCWEMPTY();
				AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
				AWTCMD(wsp->iw_prc0, cmdreg);
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(*bptmp++ + busp->bm_offs.p_x, cmdreg);
				AWTCMD(*bptmp + busp->bm_offs.p_y, cmdreg);
				AWTCMD(Apll(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				AWTCMD(ntmp, cmdreg);
				do {
					ACCWEMPTY();
					cnt = FIFOSIZE / 2;
					if (cnt > ntmp) {
						cnt = ntmp;
					}
					ntmp -= cnt;
					do {
						AWTCMD(*++bptmp + busp->bm_offs.p_x, cmdreg);
						AWTCMD(*++bptmp + busp->bm_offs.p_y, cmdreg);
					} while (--cnt > 0);
				} while (ntmp > 0);
				ACCWEMPTY();
				if ((wsp->iw_stat & OFFEP) == 0) {
					AWTCMD(Dot(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				}
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_mcbcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_mcfcol, cmdreg);
			}
			ntmp = n;
			bptmp = bp;
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
			AWTCMD(wsp->iw_prc0, cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(*bptmp++ + busp->bm_offs.p_x, cmdreg);
			AWTCMD(*bptmp + busp->bm_offs.p_y, cmdreg);
			AWTCMD(Apll(AR_DCON, wsp->iw_opclr, 0), cmdreg);
			AWTCMD(ntmp, cmdreg);
			do {
				ACCWEMPTY();
				cnt = FIFOSIZE / 2;
				if (cnt > ntmp) {
					cnt = ntmp;
				}
				ntmp -= cnt;
				do {
					AWTCMD(*++bptmp + busp->bm_offs.p_x, cmdreg);
					AWTCMD(*++bptmp + busp->bm_offs.p_y, cmdreg);
				} while (--cnt > 0);
			} while (ntmp > 0);
			if ((wsp->iw_stat & OFFEP) == 0) {
				WTWCMD(Dot(AR_DCON, wsp->iw_opclr, 0));
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_polyl() */
