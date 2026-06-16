/* sccmp.c */

/* 1986-03-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the colour comparision register for the window currently drawn into.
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
v_sccmp(ccmp)
Register col_t	ccmp;	/* colour comparision register */
{
	Gv_draw.ds_wsp->iw_ccmp = (*Gv_trcol)(ccmp);
	if (Gv_draw.ds_flags & DS_CPTN) {
		ACCWEMPTY();
		WTCMD(Wpr(RN_CCMP));
		WTCMD(Gv_draw.ds_wsp->iw_ccmp);
	}

	return(DRW_OK);
}	/* end of v_sccmp() */
