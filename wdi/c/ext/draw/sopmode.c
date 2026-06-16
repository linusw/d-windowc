/* sopmode.c */

/* 1986-04-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the operation mode for the window currently drawn into.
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
v_sopmod(opm)
Register int	opm;	/* operation mode */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	/*
	 * Check that the parameter is Ok.
	 */
	if (opm < WD_OMIN || opm > WD_OMAX) {
		return(DRW_ERR);
	}

	/*
	 * The parameter is Ok.
	 */
	v_fixcols(opm);
	wsp = Gv_draw.ds_wsp;
	wsp->iw_opm = opm;
	if (wsp->iw_stat & BPLANES) {
		opm = WD_OOR;
	}
	wsp->iw_opclr &= ~WD_OMAX;
	wsp->iw_opclr |= opm;
	if (Gv_draw.ds_flags & DS_CPTN) {
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);
		AWTCMD(wsp->iw_mcbcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);
		AWTCMD(wsp->iw_mcfcol, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_sopmod() */
