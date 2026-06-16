/* circ.c */

/* 1985-10-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a circle with the center at the given point and with the given radius.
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
v_circ(xc, yc, r)
int		xc;		/* x coordinate of center */
int		yc;		/* y coordinate of center */
Register int	r;		/* circle radius */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  dir;		/* drawing direction */

	wsp = Gv_draw.ds_wsp;
	if (r == 0) {
		return(DRW_ERR);	/* illegal parameter */
	}
	if (r > 0) {
		dir = C_CW;	/* draw clockwise */
	}
	else {
		dir = C_CCW;	/* draw counterclockwise */
		r = -r;
	}
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	if (v_bmfirst(wsp, xc - r, xc + r, yc - r, yc + r) != NO) {

		/*
		 * We have to draw the circle.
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
				AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
				ACCWEMPTY();
				AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
				AWTCMD(Crcl(dir, AR_DCON, wsp->iw_andclr, 0), cmdreg);
				AWTCMD(r, cmdreg);
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_mcbcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_mcfcol, cmdreg);
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
			AWTCMD(wsp->iw_prc0, cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(xc + busp->bm_offs.p_x, cmdreg);
			AWTCMD(yc + busp->bm_offs.p_y, cmdreg);
			AWTCMD(Crcl(dir, AR_DCON, wsp->iw_opclr, 0), cmdreg);
			AWTCMD(r, cmdreg);

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_circ() */
