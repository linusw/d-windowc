/* dot.c */

/* 1985-10-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a dot in a window at the specified coordinate.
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
v_dot(x, y)
Register int	x;		/* x coordinate of dot */
Register int	y;		/* y coordinate of dot */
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

	if (v_bmfirst(wsp, x, x, y, y) != NO) {

		/*
		 * We have to draw the dot.
		 */
		busp = &Gv_bmu;
		x += busp->bm_offs.p_x;
		y += busp->bm_offs.p_y;
		cmdreg = GCADDR();
		ACCWEMPTY();
		if (wsp->iw_stat & BPLANES) {
			AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
			AWTCMD(wsp->iw_prc0, cmdreg);
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(wsp->iw_ibmask, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(wsp->iw_ibmask, cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x, cmdreg);
			ACCWEMPTY();
			AWTCMD(y, cmdreg);
			AWTCMD(Dot(AR_DCON, wsp->iw_andclr, 0), cmdreg);
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(wsp->iw_mcbcol, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(wsp->iw_mcfcol, cmdreg);
		}
		AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		AWTCMD(wsp->iw_prc0, cmdreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(x, cmdreg);
		AWTCMD(y, cmdreg);
		AWTCMD(Dot(AR_DCON, wsp->iw_opclr, 0), cmdreg);

		/*
		 * Update the window on the screen.
		 */
		v_bmuscr(wsp);
	}

	return(DRW_OK);
}	/* end of v_dot() */
