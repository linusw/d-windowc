/* sgincr.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function changes the x and y symbol increment (the increment after
 * writing one character) for the terminal.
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
v_sgincr(xincr, yincr)
pix_d	xincr;		/* increment in x direction */
pix_d	yincr;		/* increment in y direction */
{
	gt_ts.t_fincr.s_x = xincr;
	gt_ts.t_fincr.s_y = yincr;

	return(DRW_OK);
}	/* end of v_sgincr() */
