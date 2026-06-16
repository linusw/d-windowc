/* pxwrite.c */

/* 1986-08-19, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function fills the pixels of a part of a pixel row with the supplied
 * colours.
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
v_pxwrt(xs, xe, y, colp)
int	xs;	/* x coordinate of first pixel */
int	xe;	/* x coordinate of last pixel */
int	y;	/* coordinate for pixel row */
col_t	*colp;	/* pointer to array containing colour data */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  col_t	  *colp2;	/* pointer into colour data array */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register	  col_t	  oldcol;	/* used to remember previous colour */
	Register	  word	  lincmd;	/* ACRTC relative line command */
	Register	  int	  offs;		/* relative line length (2 or -2) */
	Register	  int	  n;		/* pixel counter */
	Register	  int	  axs;		/* absolute coordinate of start point */
	Register	  int	  ay;		/* absolute coordinate of pixel row */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	if (v_bmfirst(wsp, xs, xe, y, y) != NO) {

		/*
		 * We have to draw the pixels.
		 */
		lincmd = Rline(AR_DCON, COL_01, wsp->iw_opclr & ~(WD_CMAX << 3));
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wptn(0), cmdreg);
		AWTCMD(1, cmdreg);
		AWTCMD(~0, cmdreg);
		AWTCMD(Wpr(RN_PRC0), cmdreg);
		AWTCMD(Ptncoord(0, 0), cmdreg);
		AWTCMD(Wpr(RN_PRC1), cmdreg);
		AWTCMD(Ptncoord(0, 0), cmdreg);
		ACCWEMPTY();
		AWTCMD(Wpr(RN_PRC2), cmdreg);
		AWTCMD(Ptncoord(PRAMWIDTH - 1, 0), cmdreg);

		/*
		 * Now do the pixel drawing.
		 */
		busp = &Gv_bmu;
		do {
			axs = busp->bm_offs.p_x + xs;
			ay = busp->bm_offs.p_y + y;
			ACCWEMPTY();
			if (wsp->iw_stat & BPLANES) {
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Amove(), cmdreg);
				AWTCMD(axs, cmdreg);
				AWTCMD(ay, cmdreg);
				ACCWEMPTY();
				AWTCMD(Aline(AR_DCON, OPM_AND, COL_01), cmdreg);
				AWTCMD(xe + busp->bm_offs.p_x, cmdreg);
				AWTCMD(ay, cmdreg);
				AWTCMD(Dot(AR_DCON, OPM_AND, COL_01), cmdreg);
			}
			if (xs <= xe) {
				n = xe - xs;
				offs = 1;
			}
			else {
				n = xs - xe;
				offs = -1;
			}
			colp2 = colp;
			oldcol = *colp2;
			AWTCMD(Amove(), cmdreg);
			AWTCMD(axs, cmdreg);
			AWTCMD(ay, cmdreg);
			axs = 0;		/* use as line length */
			do {
				if (*colp2 == oldcol) {
					axs += offs;
				}
				else {
					ACCWEMPTY();
					AWTCMD(Wpr(RN_CL1), cmdreg);
					if ((wsp->iw_stat & SPECOMOD) == 0) {
						AWTCMD((*Gv_trcol)(oldcol & wsp->iw_bmask), cmdreg);
					}
					else {
						AWTCMD((*Gv_trcol)(oldcol), cmdreg);
					}
					AWTCMD(lincmd, cmdreg);
					AWTCMD(axs, cmdreg);
					AWTCMD(0, cmdreg);
					oldcol = *colp2;
					axs = offs;
				}
				colp2++;
			} while (--n >= 0);
			ACCWEMPTY();
			AWTCMD(Wpr(RN_CL1), cmdreg);
			if ((wsp->iw_stat & SPECOMOD) == 0) {
				AWTCMD((*Gv_trcol)(oldcol & wsp->iw_bmask), cmdreg);
			}
			else {
				AWTCMD((*Gv_trcol)(oldcol), cmdreg);
			}
			AWTCMD(lincmd, cmdreg);
			AWTCMD(axs, cmdreg);
			AWTCMD(0, cmdreg);

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);

		/*
		 * Colours and pattern are not set up.
		 */
		Gv_draw.ds_flags &= ~DS_CPTN;
	}

	return(DRW_OK);
}	/* end of v_pxwrt() */
