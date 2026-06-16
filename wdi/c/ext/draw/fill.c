/* fill.c */

/* 1985-10-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a filled rectangle in a window with one corner at x1,y1 and the
 * opposite corner at x2,y2.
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
v_fill(x1, y1, x2, y2)
int	x1;		/* x coordinate of first corner */
int	y1;		/* y coordinate of first corner */
int	x2;		/* x coordinate of opposite corner */
int	y2;		/* y coordinate of opposite corner */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  x1tmp;	/* used when filling using lines (start point) */
	Register	  int	  x2tmp;	/* used when filling using lines (end point) */
	Register	  int	  ytmp;		/* used when filling using lines (coordinate of line) */
	Register	  pix_d	  ppy;		/* current pattern pointer - y */
	Register	  int	  step;		/* what to add to 'ytmp' when drawing next line */
	Register	  int	  cnt;		/* counter */
	col_t			  col;		/* colour */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, x1, x2, y1, y2) != NO) {

		/*
		 * We have to draw the filled rectangle.
		 */
		busp = &Gv_bmu;
		cmdreg = GCADDR();
		do {
			if (wsp->iw_opm == WD_ORPL && (wsp->iw_stat & (PTNCLR | PTNSET))) {

				/*
				 * The pattern has all its bits cleared or set
				 * which means that we can do the fill much
				 * faster if we does not use the AFRCT command
				 * of the ACRTC.
				 */
				if (wsp->iw_stat & PTNCLR) {
					col = wsp->iw_mcbcol;
				}
				else {
					col = wsp->iw_mcfcol;
				}
				v_afrct(busp->bm_cliparea.r_o.p_x, busp->bm_cliparea.r_c.p_x,
					busp->bm_cliparea.r_o.p_y, busp->bm_cliparea.r_c.p_y,
					(word)col, (word)wsp->iw_bmask);
			}
			else {
				if ((wsp->iw_stat & BPLANES) == 0) {
					ACCWEMPTY();
					AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
					AWTCMD(wsp->iw_prc0, cmdreg);
					AWTCMD(Amove(), cmdreg);
					AWTCMD(x1 + busp->bm_offs.p_x, cmdreg);
					AWTCMD(y1 + busp->bm_offs.p_y, cmdreg);
					AWTCMD(Afrct(AR_DCON, wsp->iw_opclr, 0), cmdreg);
					AWTCMD(x2 + busp->bm_offs.p_x, cmdreg);
					AWTCMD(y2 + busp->bm_offs.p_y, cmdreg);
				}
				else {

					/*
					 * We must do replace in some of the
					 * bitplanes. This means the we first
					 * have to clear the area occupied by
					 * the rectangle using the AND drawing
					 * operation and then fill the area
					 * using the OR drawing operation. To
					 * make this look smoother, the
					 * rectangle is drawn using lines.
					 */
					x1tmp = busp->bm_offs.p_x;
					x2tmp = x2 + x1tmp;
					x1tmp += x1;
					ytmp = y1 + busp->bm_offs.p_y;
					step = 1;
					if ((cnt = y2 - y1) < 0) {
						cnt = -cnt;
						step = -1;
					}
					ppy = wsp->iw_cpp.p_y;
					do {
						ACCWEMPTY();
						AWTCMD(Wpr(RN_CL0), cmdreg);
						AWTCMD(wsp->iw_ibmask, cmdreg);
						AWTCMD(Wpr(RN_CL1), cmdreg);
						AWTCMD(wsp->iw_ibmask, cmdreg);
						AWTCMD(Amove(), cmdreg);
						AWTCMD(x1tmp, cmdreg);
						AWTCMD(ytmp, cmdreg);
						AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
						ACCWEMPTY();
						AWTCMD(x2tmp, cmdreg);
						AWTCMD(ytmp, cmdreg);
						AWTCMD(Dot(AR_DCON, wsp->iw_andclr, 0), cmdreg);
						AWTCMD(Wpr(RN_PRC0), cmdreg);
						AWTCMD(Ptncoord(wsp->iw_cpp.p_x, ppy), cmdreg);
						AWTCMD(Wpr(RN_CL0), cmdreg);
						AWTCMD(wsp->iw_mcbcol, cmdreg);
						AWTCMD(Wpr(RN_CL1), cmdreg);
						if (++ppy > wsp->iw_pep.p_y) {
							ppy = wsp->iw_psp.p_y;
						}
						ACCWEMPTY();
						AWTCMD(wsp->iw_mcfcol, cmdreg);
						AWTCMD(Amove(), cmdreg);
						AWTCMD(x1tmp, cmdreg);
						AWTCMD(ytmp, cmdreg);
						AWTCMD(Aline(AR_DCON, wsp->iw_opclr, 0), cmdreg);
						AWTCMD(x2tmp, cmdreg);
						AWTCMD(ytmp, cmdreg);
						AWTCMD(Dot(AR_DCON, wsp->iw_opclr, 0), cmdreg);
						ytmp += step;
					} while (--cnt >= 0);
				}
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_fill() */
