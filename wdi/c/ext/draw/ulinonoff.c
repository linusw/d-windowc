/* ulinonoff.c */

/*
 * This file contains functions to turn the underline symbol attribute on or
 * off in the window currently drawn in.
 */

/* 1986-10-14, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_ulon()
 *	v_uloff()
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
 * Turn the underline symbol attribute on.
 */

int
v_ulon()
{
	Gv_draw.ds_wsp->iw_stat |= UNDLINE;

	return(DRW_OK);
}	/* end of v_ulon() */



/*
 * Turn the underline symbol attribute off.
 */

int
v_uloff()
{
	Gv_draw.ds_wsp->iw_stat &= ~UNDLINE;

	return(DRW_OK);
}	/* end of v_uloff() */
