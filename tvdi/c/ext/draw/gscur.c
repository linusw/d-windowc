/* gscur.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function returns the current position of the symbol cursor.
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
v_gscur(xp, yp)
int	*xp;	/* where to put the x coordinate */
int	*yp;	/* where to put the y coordinate */
{
	*xp = gt_ts.t_scur.p_x;
	*yp = gt_ts.t_scur.p_y;

	return(DRW_OK);
}	/* end of v_gscur() */
