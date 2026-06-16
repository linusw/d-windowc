/* cline.c */

/* 1986-06-23, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a line from the point x1,y1 to the point x2,y2 using the specified
 * colour.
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
v_cline(x1, y1, x2, y2, col)
int		x1;		/* x coordinate of first point */
int		y1;		/* y coordinate of first point */
int		x2;		/* x coordinate of second point */
int		y2;		/* y coordinate of second point */
Register col_t	col;		/* colour of the line */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  opm;		/* operation mode */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	if (v_bmfirst(wsp, x1, x2, y1, y2) != NO) {

		/*
		 * We have to draw the line.
		 */
		if ((wsp->iw_stat & SPECOMOD) == 0) {
			col &= wsp->iw_bmask;
		}
		col = (*Gv_trcol)(col);
		opm = wsp->iw_opclr & ~(WD_CMAX << 3);

		/*
		 * Now perform the line drawing.
		 */
		busp = &Gv_bmu;
		cmdreg = GCADDR();
		do {
			if (wsp->iw_stat & BPLANES) {
				ACCWEMPTY();
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(x1 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(y1 + busp->bm_offs.p_y, cmdreg);
				AWTCMD(Aline(AR_DCON, OPM_AND, COL_01), cmdreg);
				AWTCMD(x2 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(y2 + busp->bm_offs.p_y, cmdreg);
				if ((wsp->iw_stat & OFFEP) == 0) {
					AWTCMD(Dot(AR_DCON, OPM_AND, COL_01), cmdreg);
				}
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(col, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(col, cmdreg);
			ACCWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x1 + busp->bm_offs.p_x, cmdreg);
			AWTCMD(y1 + busp->bm_offs.p_y, cmdreg);
			AWTCMD(Aline(AR_DCON, opm, COL_01), cmdreg);
			AWTCMD(x2 + busp->bm_offs.p_x, cmdreg);
			AWTCMD(y2 + busp->bm_offs.p_y, cmdreg);
			if ((wsp->iw_stat & OFFEP) == 0) {
				AWTCMD(Dot(AR_DCON, opm, COL_01), cmdreg);
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);

		/*
		 * Colours and pattern are no set up.
		 */
		Gv_draw.ds_flags &= ~DS_CPTN;
	}

	return(DRW_OK);
}	/* end of v_cline() */
