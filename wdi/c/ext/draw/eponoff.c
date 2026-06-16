/* eponoff.c */

/*
 * This file contains functions to disable and enable the drawing of the
 * last point when the v_arc(), v_earc(), v_line(), and v_polyl() functions
 * are used. When a new window is opened, the last point will be drawn by
 * default.
 */

/* 1986-01-30, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_onep()
 *	v_offep()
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



/*
 * Enable the drawing of the last point.
 */

int
v_onep()
{
	Gv_draw.ds_wsp->iw_stat &= ~OFFEP;

	return(DRW_OK);
}	/* end of v_onep() */



/*
 * Disable the drawing of the last point.
 */

int
v_offep()
{
	Gv_draw.ds_wsp->iw_stat |= OFFEP;

	return(DRW_OK);
}	/* end of v_offep() */
