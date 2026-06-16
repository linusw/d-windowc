/* cdot.c */

/* 1986-06-19, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a dot in a window at the specified coordinate and with the specified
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
v_cdot(x, y, col)
Register int	x;		/* x coordinate of dot */
Register int	y;		/* y coordinate of dot */
Register col_t	col;		/* colour of dot */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	if (v_bmfirst(wsp, x, x, y, y) != NO) {

		/*
		 * We have to draw the dot.
		 */
		busp = &Gv_bmu;
		x += busp->bm_offs.p_x;
		y += busp->bm_offs.p_y;
		cmdreg = GCADDR();
		if ((wsp->iw_stat & SPECOMOD) == 0) {
			col &= wsp->iw_bmask;
		}
		col = (*Gv_trcol)(col);
		if (wsp->iw_stat & BPLANES) {
			ACCWEMPTY();
			AWTCMD(Wpr(RN_CL0), cmdreg);	/* background colour */
			AWTCMD(wsp->iw_ibmask, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);	/* foreground colour */
			AWTCMD(wsp->iw_ibmask, cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x, cmdreg);
			AWTCMD(y, cmdreg);
			AWTCMD(Dot(AR_DCON, OPM_AND, COL_01), cmdreg);
		}
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);	/* background colour */
		AWTCMD(col, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);	/* foreground colour */
		AWTCMD(col, cmdreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(x, cmdreg);
		AWTCMD(y, cmdreg);
		AWTCMD(Dot(AR_DCON, wsp->iw_opclr & ~(WD_CMAX << 3), COL_01), cmdreg);

		/*
		 * Update the window on the screen.
		 */
		v_bmuscr(wsp);

		/*
		 * Colours and pattern are not set up.
		 */
		Gv_draw.ds_flags &= ~DS_CPTN;
	}

	return(DRW_OK);
}	/* end of v_cdot() */
