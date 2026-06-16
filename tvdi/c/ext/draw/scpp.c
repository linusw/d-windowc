/* scpp.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the current pattern pointer for the terminal.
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
v_scpp(ppx, ppy)
Register int	ppx;	/* current pattern pointer - x */
Register int	ppy;	/* current pattern pointer - y */
{
	Register trmstat *tsp;		/* pointer to internal terminal status */

	tsp = &gt_ts;

	/*
	 * Check if the given point is legal.
	 */
	if ((pix_d)ppx < tsp->t_psp.p_x || (pix_d)ppx > tsp->t_pep.p_x ||
	    (pix_d)ppy < tsp->t_psp.p_y || (pix_d)ppy > tsp->t_pep.p_y) {
		return(DRW_ERR);
	}

	/*
	 * The point is ok.
	 */
	tsp->t_cpp.p_x = ppx;
	tsp->t_cpp.p_y = ppy;
	tsp->t_prc0 = Ptncoord(ppx, ppy);

	return(DRW_OK);
}	/* end of v_scpp() */
