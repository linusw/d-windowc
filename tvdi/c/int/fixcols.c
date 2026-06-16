/* fixcols.c */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function adjusts the values of all colours when the graphic operation
 * mode has changed.
 */

#include	<tvdi.h>
#include	<tvdidraw.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_fixcols(opm)
Register int	opm;	/* new graphic operation mode */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;
	tsp->t_stat &= ~BPLANES;
	if (tsp->t_bmask != (col_t )~0 && opm == WD_ORPL) {	/* New cast pm  890914 */
		tsp->t_stat |= BPLANES;		/* we must clear first */
	}
	tsp->t_stat &= ~SPECOMOD;
	if (opm == WD_OCEQ || opm == WD_OCNE || opm == WD_OCLT || opm == WD_OCGT) {
		tsp->t_stat |= SPECOMOD;	/* special graphic operation mode */
	}
	if (tsp->t_bmask == (col_t )~0 || (tsp->t_stat & SPECOMOD)) { /* New cast pm 890914 */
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

	return;
}	/* end of v_fixcols() */
