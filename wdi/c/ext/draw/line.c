/* line.c */

/* 1985-10-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a line in a window from the point x1,y1 to the point x2,y2.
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
v_line(x1, y1, x2, y2)
int	x1;		/* x coordinate of starting point */
int	y1;		/* y coordinate of starting point */
int	x2;		/* x coordinate of ending point */
int	y2;		/* y coordinate of ending point */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, x1, x2, y1, y2) != NO) {

		/*
		 * We have to draw the line.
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
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(x1 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(y1 + busp->bm_offs.p_y, cmdreg);
				ACCWEMPTY();
				AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				AWTCMD(x2 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(y2 + busp->bm_offs.p_y, cmdreg);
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
			ACCWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x1 + busp->bm_offs.p_x, cmdreg);
			AWTCMD(y1 + busp->bm_offs.p_y, cmdreg);
			AWTCMD(Aline(AR_DCON, wsp->iw_opclr, 0), cmdreg);
			AWTCMD(x2 + busp->bm_offs.p_x, cmdreg);
			AWTCMD(y2 + busp->bm_offs.p_y, cmdreg);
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
}	/* end of v_line() */
