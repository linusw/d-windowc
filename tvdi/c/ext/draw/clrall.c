/* clrall.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function clears the whole terminal using the current background
 * colour.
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
v_clrall()
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;
	return(v_clear(tsp->t_clar.r_o.p_x, tsp->t_clar.r_c.p_x,
		       tsp->t_clar.r_o.p_y, tsp->t_clar.r_c.p_y));
}	/* end of v_clrall() */
