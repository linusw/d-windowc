/* bplanes.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is used to set the bitplanes which shall be affected by
 * drawing operations.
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
v_bplanes(mask)
col_t	mask;		/* bitplanes which have the corresponding bit set are affected */
{
	Register	  short	  opm;		/* operation mode */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of the ACRTC */

	tsp = &gt_ts;
	tsp->t_bmask = (*gt_trcol)(mask);
	tsp->t_ibmask = (*gt_trcol)(~mask);
	tsp->t_stat &= ~BPLANES;
	opm = tsp->t_opm;
	if (tsp->t_bmask != (col_t )~0 && opm == WD_ORPL) { /* New cast pm 890914 */
		tsp->t_stat |= BPLANES;		/* we must clear first */
		opm = WD_OOR;
	}
	tsp->t_opclr &= ~WD_OMAX;
	tsp->t_opclr |= opm;
	if (tsp->t_bmask == (col_t )~0 || (tsp->t_stat & SPECOMOD)) {	/* New cast pm 890914 */
		tsp->t_mtbcol = tsp->t_tbcol;
		tsp->t_mtfcol = tsp->t_tfcol;
		tsp->t_msbcol = tsp->t_sbcol;
		tsp->t_msfcol = tsp->t_sfcol;
	}
	else {
		tsp->t_mtbcol = (*gt_trcol)(tsp->t_tbcol & tsp->t_bmask);
		tsp->t_mtfcol = (*gt_trcol)(tsp->t_tfcol & tsp->t_bmask);
		tsp->t_msbcol = (*gt_trcol)(tsp->t_sbcol & tsp->t_bmask);
		tsp->t_msfcol = (*gt_trcol)(tsp->t_sfcol & tsp->t_bmask);
	}
	if (gt_draw.ds_flags & DS_CPTN) {
		cmdreg = Gcaddr();
		Accwempty();
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_bplanes() */
