/* symcol.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set new foreground and background colours to use when writing symbols.
 */

#include	<tvdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_symcol(bcol, fcol)
col_t	bcol;		/* background colour */
col_t	fcol;		/* foreground colour */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;
	tsp->t_sbcol = (*gt_trcol)(bcol);
	tsp->t_sfcol = (*gt_trcol)(fcol);
	if (tsp->t_stat & SPECOMOD) {
		tsp->t_msbcol = tsp->t_sbcol;
		tsp->t_msfcol = tsp->t_sfcol;
	}
	else {
		tsp->t_msbcol = (*gt_trcol)(tsp->t_sbcol & tsp->t_bmask);
		tsp->t_msfcol = (*gt_trcol)(tsp->t_sfcol & tsp->t_bmask);
	}

	return(DRW_OK);
}	/* end of v_symcol() */
