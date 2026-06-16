/* scolrs.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the background and foreground colours for the window currently drawn
 * into.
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
v_scolrs(bcol, fcol)
Register col_t	bcol;	/* background colour */
Register col_t	fcol;	/* foreground colour */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	wsp->iw_cbcol = (*Gv_trcol)(bcol);
	wsp->iw_cfcol = (*Gv_trcol)(fcol);
	if (wsp->iw_stat & SPECOMOD) {
		wsp->iw_mcbcol = wsp->iw_cbcol;
		wsp->iw_mcfcol = wsp->iw_cfcol;
	}
	else {
		wsp->iw_mcbcol = (*Gv_trcol)(wsp->iw_cbcol & wsp->iw_bmask);
		wsp->iw_mcfcol = (*Gv_trcol)(wsp->iw_cfcol & wsp->iw_bmask);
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
}	/* end of v_scolrs() */
