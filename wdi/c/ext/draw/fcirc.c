/* fcirc.c */

/* 1986-05-21, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a filled circle with the center at the given point and with the given
 * radius.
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
v_fcirc(xc, yc, r)
int	xc;		/* x coordinate of center */
int	yc;		/* y coordinate of center */
int	r;		/* circle radius */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register	  int	  x;		/* x coordinate relative center */
	Register	  int	  y;		/* y coordinate relative center */
	Register	  int	  tmp1;		/* temporary when computing next point of circle */
	Register	  int	  tmp2;		/* temporary when computing next point of circle */
	Register	  int	  cppx;		/* current pattern pointer x */
	Register	  int	  cppyd;	/* current pattern pointer y (down direction) */
	Register	  int	  cppyu;	/* current pattern pointer y (up direction) */
	int			  pxsz;		/* width of pattern area */
	int			  pysz;		/* height of pattern area */
	int			  r2;		/* the radius to the power of 2 */
	word			  lincmd;	/* the ACRTC line command */

	if (r < 0) {
		return(DRW_ERR);	/* illegal parameter */
	}
	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, xc - r, xc + r, yc - r, yc + r) != NO) {

		/*
		 * We have to draw the filled circle.
		 */
		busp = &Gv_bmu;
		lincmd = Aline(AR_DCON, wsp->iw_opclr, 0);
		r2 = r * r;
		pxsz = wsp->iw_pep.p_x - wsp->iw_psp.p_x + 1;
		pysz = wsp->iw_pep.p_y - wsp->iw_psp.p_y + 1;
		cmdreg = GCADDR();
		do {

			/*
			 * Do some initializations.
			 */
			x = r;
			y = 0;
			if ((cppx = wsp->iw_cpp.p_x - x % pxsz) < wsp->iw_psp.p_x) {
				cppx += pxsz;
			}
			cppyu = cppyd = wsp->iw_cpp.p_y;

			/*
			 * Draw the middle part (in the y direction) of the
			 * filled circle.
			 */
			while (y < x) {
				if (wsp->iw_stat & BPLANES) {

					/*
					 * Draw the lower line.
					 */
					ACCWEMPTY();
					AWTCMD(Wpr(RN_PRC0), cmdreg);
					AWTCMD(Ptncoord(cppx, cppyd), cmdreg);
					AWTCMD(Wpr(RN_CL0), cmdreg);
					AWTCMD(wsp->iw_ibmask, cmdreg);
					AWTCMD(Wpr(RN_CL1), cmdreg);
					AWTCMD(wsp->iw_ibmask, cmdreg);
					AWTCMD(Amove(), cmdreg);
					AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
					ACCWEMPTY();
					AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
					AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
					AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
					AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
					if (y != 0) {

						/*
						 * Draw the upper line.
						 */
						AWTCMD(Wpr(RN_PRC0), cmdreg);
						AWTCMD(Ptncoord(cppx, cppyu), cmdreg);
						AWTCMD(Amove(), cmdreg);
						AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
						ACCWEMPTY();
						AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
						AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
						AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
						AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
					}
					AWTCMD(Wpr(RN_CL0), cmdreg);
					AWTCMD(wsp->iw_mcbcol, cmdreg);
					AWTCMD(Wpr(RN_CL1), cmdreg);
					AWTCMD(wsp->iw_mcfcol, cmdreg);
				}

				/*
				 * Draw the lower line.
				 */
				ACCWEMPTY();
				AWTCMD(Wpr(RN_PRC0), cmdreg);
				AWTCMD(Ptncoord(cppx, cppyd), cmdreg);
				AWTCMD(Amove(), cmdreg);
				AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
				AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
				AWTCMD(lincmd, cmdreg);
				AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
				if (y != 0) {

					/*
					 * Draw the upper line.
					 */
					ACCWEMPTY();
					AWTCMD(Wpr(RN_PRC0), cmdreg);
					AWTCMD(Ptncoord(cppx, cppyu), cmdreg);
					AWTCMD(Amove(), cmdreg);
					AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
					AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
					AWTCMD(lincmd, cmdreg);
					AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
					AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
				}

				/*
				 * Compute the next point on the circle.
				 */
				y++;
				if (++cppyu > wsp->iw_pep.p_y) {
					cppyu -= pysz;
				}
				if (--cppyd < wsp->iw_psp.p_y) {
					cppyd += pysz;
				}
				if ((tmp1 = x * x + y * y - r2) < 0) {
					tmp1 = -tmp1;
				}
				if ((tmp2 = (x - 1) * (x - 1) + y * y - r2) < 0) {
					tmp2 = -tmp2;
				}
				if (tmp2 < tmp1) {

					/*
					 * It is a better approximation if we
					 * decrement x.
					 */
					x--;
					if (++cppx > wsp->iw_pep.p_x) {
						cppx -= pxsz;
					}
				}
			}

			/*
			 * Draw the upper and lower parts of the filled circle.
			 */
			tmp1 = YES;	/* draw lines flag */
			while (x >= 0) {
				if (tmp1 != NO) {
					if (wsp->iw_stat & BPLANES) {

						/*
						 * Draw the lower line.
						 */
						ACCWEMPTY();
						AWTCMD(Wpr(RN_PRC0), cmdreg);
						AWTCMD(Ptncoord(cppx, cppyd), cmdreg);
						AWTCMD(Wpr(RN_CL0), cmdreg);
						AWTCMD(wsp->iw_ibmask, cmdreg);
						AWTCMD(Wpr(RN_CL1), cmdreg);
						AWTCMD(wsp->iw_ibmask, cmdreg);
						AWTCMD(Amove(), cmdreg);
						AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
						ACCWEMPTY();
						AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
						AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
						AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
						AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
						if (y != 0) {

							/*
							 * Draw the upper line.
							 */
							AWTCMD(Wpr(RN_PRC0), cmdreg);
							AWTCMD(Ptncoord(cppx, cppyu), cmdreg);
							AWTCMD(Amove(), cmdreg);
							AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
							ACCWEMPTY();
							AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
							AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
							AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
							AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
						}
						AWTCMD(Wpr(RN_CL0), cmdreg);
						AWTCMD(wsp->iw_mcbcol, cmdreg);
						AWTCMD(Wpr(RN_CL1), cmdreg);
						AWTCMD(wsp->iw_mcfcol, cmdreg);
					}

					/*
					 * Draw the lower line.
					 */
					ACCWEMPTY();
					AWTCMD(Wpr(RN_PRC0), cmdreg);
					AWTCMD(Ptncoord(cppx, cppyd), cmdreg);
					AWTCMD(Amove(), cmdreg);
					AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
					AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
					AWTCMD(lincmd, cmdreg);
					AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
					AWTCMD(yc - y + busp->bm_offs.p_y, cmdreg);
					if (y != 0) {

						/*
						 * Draw the upper line.
						 */
						ACCWEMPTY();
						AWTCMD(Wpr(RN_PRC0), cmdreg);
						AWTCMD(Ptncoord(cppx, cppyu), cmdreg);
						AWTCMD(Amove(), cmdreg);
						AWTCMD(xc - x + busp->bm_offs.p_x, cmdreg);
						AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
						AWTCMD(lincmd, cmdreg);
						AWTCMD(xc + x + 1 + busp->bm_offs.p_x, cmdreg);
						AWTCMD(yc + y + busp->bm_offs.p_y, cmdreg);
					}
				}

				/*
				 * Compute the next point on the circle.
				 */
				x--;
				if (++cppx > wsp->iw_pep.p_x) {
					cppx -= pxsz;
				}
				if ((tmp1 = x * x + y * y - r2) < 0) {
					tmp1 = -tmp1;
				}
				if ((tmp2 = x * x + (y + 1) * (y + 1) - r2) < 0) {
					tmp2 = -tmp2;
				}
				if (tmp2 >= tmp1) {
					tmp1 = NO;
				}
				else {

					/*
					 * It is a better approximation if we
					 * increment y.
					 */
					y++;
					if (++cppyu > wsp->iw_pep.p_y) {
						cppyu -= pysz;
					}
					if (--cppyd < wsp->iw_psp.p_y) {
						cppyd += pysz;
					}
					tmp1 = YES;
				}
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_fcirc() */
