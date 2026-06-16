/* sbcolor.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the background colour for the terminal.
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
v_sbcolr(bcol)
col_t	bcol;	/* background colour */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	tsp->t_tbcol = (*gt_trcol)(bcol);
	if (tsp->t_stat & SPECOMOD) {
		tsp->t_mtbcol = tsp->t_tbcol;
	}
	else {
		tsp->t_mtbcol = (*gt_trcol)(tsp->t_tbcol & tsp->t_bmask);
	}
	if (gt_draw.ds_flags & DS_CPTN) {
		Accwempty();
		Wtcmd(Wpr(RN_CL0));
		Wtcmd(tsp->t_mtbcol);
	}

	return(DRW_OK);
}	/* end of v_sbcolr() */
