/* mvscur.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function moves the lower left corner of the symbol cursor to the
 * given position.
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
v_mvscur(x, y)
Register int	x;	/* x coordinate of lower left corner of cursor */
Register int	y;	/* y coordinate of lower left corner of cursor */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;
	if ((pix_d)x != tsp->t_scur.p_x || (pix_d)y != tsp->t_scur.p_y) {
		if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
			v_drwfix();
		}
		tsp->t_scur.p_x = x;
		tsp->t_scur.p_y = y;
	}

	return(DRW_OK);
}	/* end of v_mvscur() */
