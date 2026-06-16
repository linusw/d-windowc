/* smodes.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the operation mode and colour mode for the terminal.
 */

#include	<tvdi.h>
#include	<tvdidraw.h>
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
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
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
	tsp = &gt_ts;
	tsp->t_opm = opm;
	if (tsp->t_stat & BPLANES) {
		opm = WD_OOR;
	}
	col <<= 3;
	tsp->t_opclr = opm | col;
	tsp->t_andclr = WD_OAND | col;
	if (gt_draw.ds_flags & DS_CPTN) {
		cmdreg = Gcaddr();
		Accwempty();
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_smodes() */
