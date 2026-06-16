/* sgchange.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function changes the symbol generator for the terminal.
 */

#include	<tvdi.h>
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
	Register trmstat *tsp;	/* pointer to internal terminal status */
	char		 *m_find();

	tsp = &gt_ts;
	if ((sgp = (symbgen *)m_find(MR_SGEN, sgn)) == NULL) {
		return(DRW_ERR);	/* cannot change symbol generator */
	}

	/*
	 * The symbol generator is defined.
	 */
	gt_draw.ds_sgp = sgp;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Update the internal window data structure.
	 */
	tsp->t_stat &= ~NOSYMB;
	tsp->t_symb = sgn;
	tsp->t_scsiz.s_x = sgp->sg_fbs.s_x - 1;
	tsp->t_scsiz.s_y = sgp->sg_fbs.s_y - 1;
	tsp->t_fincr.s_x = sgp->sg_fbs.s_x;
	tsp->t_fincr.s_y = 0;

	/*
	 * Adjust things so we can compute which area will be occupied by
	 * symbols.
	 */
	switch (tsp->t_sdptn) {

	case SD_RU:			/* 0 degrees rotation */
		tsp->t_lsso = 0;
		tsp->t_rsso = tsp->t_scsiz.s_x;
		tsp->t_dsso = 0;
		tsp->t_usso = tsp->t_scsiz.s_y;
		break;

	case SD_UL:			/* 90 degrees rotation */
		tsp->t_lsso = -tsp->t_scsiz.s_y;
		tsp->t_rsso = 0;
		tsp->t_dsso = 0;
		tsp->t_usso = tsp->t_scsiz.s_x;
		break;

	case SD_LD:			/* 180 degrees rotation */
		tsp->t_lsso = -tsp->t_scsiz.s_x;
		tsp->t_rsso = 0;
		tsp->t_dsso = -tsp->t_scsiz.s_y;
		tsp->t_usso = 0;
		break;

	case SD_DR:			/* 270 degrees rotation */
		tsp->t_lsso = 0;
		tsp->t_rsso = tsp->t_scsiz.s_y;
		tsp->t_dsso = -tsp->t_scsiz.s_x;
		tsp->t_usso = 0;
		break;
	}

	return(DRW_OK);
}	/* end of v_sgchange() */
