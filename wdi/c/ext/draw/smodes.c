/* smodes.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the operation mode and colour mode for the window currently drawn into.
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
v_smodes(opm, col)
Register int	opm;	/* operation mode */
Register int	col;	/* colour mode */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register volatile word	  *cmdreg;	/* pointer to command register of the ACRTC */

	/*
	 * Check that the parameters are Ok.
	 */
	if (opm < WD_OMIN || opm > WD_OMAX || col < WD_CMIN || col > WD_CMAX) {
		return(DRW_ERR);
	}

	/*
	 * The parameters are Ok.
	 */
	v_fixcols(opm);
	wsp = Gv_draw.ds_wsp;
	wsp->iw_opm = opm;
	if (wsp->iw_stat & BPLANES) {
		opm = WD_OOR;
	}
	col <<= 3;
	wsp->iw_opclr = opm | col;
	wsp->iw_andclr = WD_OAND | col;
	if (Gv_draw.ds_flags & DS_CPTN) {
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);
		AWTCMD(wsp->iw_mcbcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);
		AWTCMD(wsp->iw_mcfcol, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_smodes() */
