/* sgchange.c */

/* 1985-10-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function changes the symbol generator for the window currently drawn
 * into.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_sgchange(sgn)
Register int	sgn;	/* the number of the new signal generator */
{
	Register symbgen *sgp;	/* pointer to symbol generator header */
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	if ((wsp->iw_flags & W_STEXT) || (sgp = (symbgen *)m_find(MR_SGEN, sgn)) == NULL) {
		return(DRW_ERR);	/* cannot change symbol generator */
	}

	/*
	 * This is not a text window and the symbol generator is defined.
	 */
	Gv_draw.ds_sgp = sgp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Update the internal window data structure.
	 */
	wsp->iw_symb = sgn;
	wsp->iw_scsiz.s_x = sgp->sg_fbs.s_x - 1;
	wsp->iw_scsiz.s_y = sgp->sg_fbs.s_y - 1;
	wsp->iw_fincr.s_x = sgp->sg_fbs.s_x;
	wsp->iw_fincr.s_y = 0;

	/*
	 * Adjust things so we can compute which area will be occupied by
	 * symbols and how to underline symbols.
	 */
	switch (wsp->iw_sdptn) {

	case SD_RU:			/* 0 degrees rotation */
		wsp->iw_lsso = 0;
		wsp->iw_rsso = wsp->iw_scsiz.s_x;
		wsp->iw_dsso = 0;
		wsp->iw_usso = wsp->iw_scsiz.s_y;
		wsp->iw_ulin.s_x = wsp->iw_scsiz.s_x + 1;
		wsp->iw_ulin.s_y = 0;
		break;

	case SD_UL:			/* 90 degrees rotation */
		wsp->iw_lsso = -wsp->iw_scsiz.s_y;
		wsp->iw_rsso = 0;
		wsp->iw_dsso = 0;
		wsp->iw_usso = wsp->iw_scsiz.s_x;
		wsp->iw_ulin.s_x = 0;
		wsp->iw_ulin.s_y = wsp->iw_scsiz.s_x + 1;
		break;

	case SD_LD:			/* 180 degrees rotation */
		wsp->iw_lsso = -wsp->iw_scsiz.s_x;
		wsp->iw_rsso = 0;
		wsp->iw_dsso = -wsp->iw_scsiz.s_y;
		wsp->iw_usso = 0;
		wsp->iw_ulin.s_x = -(wsp->iw_scsiz.s_x + 1);
		wsp->iw_ulin.s_y = 0;
		break;

	case SD_DR:			/* 270 degrees rotation */
		wsp->iw_lsso = 0;
		wsp->iw_rsso = wsp->iw_scsiz.s_y;
		wsp->iw_dsso = -wsp->iw_scsiz.s_x;
		wsp->iw_usso = 0;
		wsp->iw_ulin.s_x = 0;
		wsp->iw_ulin.s_y = -(wsp->iw_scsiz.s_x + 1);
		break;
	}

	return(DRW_OK);
}	/* end of v_sgchange() */
