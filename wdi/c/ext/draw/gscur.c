/* gscur.c */

/* 1986-06-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function returns the current position of the symbol cursor.
 */

#include	<wdi.h>
#include	<wdidraw.h>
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
	*xp = Gv_draw.ds_wsp->iw_scur.p_x;
	*yp = Gv_draw.ds_wsp->iw_scur.p_y;

	return(DRW_OK);
}	/* end of v_gscur() */
