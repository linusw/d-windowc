/* gmouse.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function returns the current position of the mouse pointer.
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
v_gmouse(xp, yp)
int	*xp;	/* pointer to x position */
int	*yp;	/* pointer to y position */
{
	*xp = gt_mpnt.pd_mpos.p_x;
	*yp = gt_mpnt.pd_mpos.p_y;

	return(DRW_OK);
}	/* end of v_gmouse() */
