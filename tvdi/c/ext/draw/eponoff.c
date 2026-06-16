/* eponoff.c */

/*
 * This file contains functions to disable and enable the drawing of the
 * last point when the v_arc(), v_earc(), v_line(), and v_polyl() functions
 * are used. The last point will be drawn by default.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_onep()
 *	v_offep()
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



/*
 * Enable the drawing of the last point.
 */

int
v_onep()
{
	gt_ts.t_stat &= ~OFFEP;

	return(DRW_OK);
}	/* end of v_onep() */



/*
 * Disable the drawing of the last point.
 */

int
v_offep()
{
	gt_ts.t_stat |= OFFEP;

	return(DRW_OK);
}	/* end of v_offep() */
