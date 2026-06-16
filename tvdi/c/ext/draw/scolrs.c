/* scolrs.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the background and foreground colours for the terminal.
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
v_scolrs(bcol, fcol)
Register col_t	bcol;	/* background colour */
Register col_t	fcol;	/* foreground colour */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	tsp->t_tbcol = (*gt_trcol)(bcol);
	tsp->t_tfcol = (*gt_trcol)(fcol);
	if (tsp->t_stat & SPECOMOD) {
		tsp->t_mtbcol = tsp->t_tbcol;
		tsp->t_mtfcol = tsp->t_tfcol;
	}
	else {
		tsp->t_mtbcol = (*gt_trcol)(tsp->t_tbcol & tsp->t_bmask);
		tsp->t_mtfcol = (*gt_trcol)(tsp->t_tfcol & tsp->t_bmask);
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
}	/* end of v_scolrs() */
