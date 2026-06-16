/* bplanes.c */

/* 1986-07-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is used to set the bitplanes which shall be affected by
 * drawing operations.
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
v_bplanes(mask)
col_t	mask;		/* bitplanes which have the corresponding bit set are affected */
{
	Register	  short	  opm;		/* operation mode */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register volatile word	  *cmdreg;	/* pointer to command register of the ACRTC */

	wsp = Gv_draw.ds_wsp;
	if (wsp->iw_flags & W_STEXT) {
		return(DRW_ERR);
	}
	wsp->iw_bmask = (*Gv_trcol)(mask);
	wsp->iw_ibmask = (*Gv_trcol)(~mask);
	wsp->iw_stat &= ~BPLANES;
	opm = wsp->iw_opm;
	if (wsp->iw_bmask != (col_t )~0 && opm == WD_ORPL) {	/* Cast pm 890914 */
		wsp->iw_stat |= BPLANES;	/* we must clear first */
		opm = WD_OOR;
	}
	wsp->iw_opclr &= ~WD_OMAX;
	wsp->iw_opclr |= opm;
	if (wsp->iw_bmask == (col_t )~0 || (wsp->iw_stat & SPECOMOD)) { /* Cast pm 890914 */
		wsp->iw_mcbcol = wsp->iw_cbcol;
		wsp->iw_mcfcol = wsp->iw_cfcol;
		wsp->iw_msbcol = wsp->iw_sbcol;
		wsp->iw_msfcol = wsp->iw_sfcol;
	}
	else {
		wsp->iw_mcbcol = (*Gv_trcol)(wsp->iw_cbcol & wsp->iw_bmask);
		wsp->iw_mcfcol = (*Gv_trcol)(wsp->iw_cfcol & wsp->iw_bmask);
		wsp->iw_msbcol = (*Gv_trcol)(wsp->iw_sbcol & wsp->iw_bmask);
		wsp->iw_msfcol = (*Gv_trcol)(wsp->iw_sfcol & wsp->iw_bmask);
	}
	if (Gv_draw.ds_flags & DS_CPTN) {
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);
		AWTCMD(wsp->iw_mcbcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);
		AWTCMD(wsp->iw_mcfcol, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_bplanes() */
