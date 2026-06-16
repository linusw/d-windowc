/* sfcolor.c */

/* 1986-04-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the foreground colour for the window currently drawn into.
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
v_sfcolr(fcol)
col_t	fcol;	/* foreground colour */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	wsp->iw_cfcol = (*Gv_trcol)(fcol);
	if (wsp->iw_stat & SPECOMOD) {
		wsp->iw_mcfcol = wsp->iw_cfcol;
	}
	else {
		wsp->iw_mcfcol = (*Gv_trcol)(wsp->iw_cfcol & wsp->iw_bmask);
	}
	if (Gv_draw.ds_flags & DS_CPTN) {
		ACCWEMPTY();
		WTCMD(Wpr(RN_CL1));
		WTCMD(wsp->iw_mcfcol);
	}

	return(DRW_OK);
}	/* end of v_sfcolr() */
