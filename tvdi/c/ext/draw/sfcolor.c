/* sfcolor.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the foreground colour for the terminal.
 */

#include	<tvdi.h>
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
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	tsp->t_tfcol = (*gt_trcol)(fcol);
	if (tsp->t_stat & SPECOMOD) {
		tsp->t_mtfcol = tsp->t_tfcol;
	}
	else {
		tsp->t_mtfcol = (*gt_trcol)(tsp->t_tfcol & tsp->t_bmask);
	}
	if (gt_draw.ds_flags & DS_CPTN) {
		Accwempty();
		Wtcmd(Wpr(RN_CL1));
		Wtcmd(tsp->t_mtfcol);
	}

	return(DRW_OK);
}	/* end of v_sfcolr() */
