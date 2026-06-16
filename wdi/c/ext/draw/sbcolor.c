/* sbcolor.c */

/* 1986-04-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the background colour for the window currently drawn into.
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
v_sbcolr(bcol)
col_t	bcol;	/* background colour */
{
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	wsp->iw_cbcol = (*Gv_trcol)(bcol);
	if (wsp->iw_stat & SPECOMOD) {
		wsp->iw_mcbcol = wsp->iw_cbcol;
	}
	else {
		wsp->iw_mcbcol = (*Gv_trcol)(wsp->iw_cbcol & wsp->iw_bmask);
	}
	if (Gv_draw.ds_flags & DS_CPTN) {
		ACCWEMPTY();
		WTCMD(Wpr(RN_CL0));
		WTCMD(wsp->iw_mcbcol);
	}

	return(DRW_OK);
}	/* end of v_sbcolr() */
