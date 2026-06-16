/* sblinkonoff.c */

/*
 * This file contains functions to turn the symbol cursor blink on or off.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_onscbl()
 *	v_offscbl()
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
 * Turn the symbol cursor blink on.
 */

int
v_onscbl()
{
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	gt_ts.t_stat |= BLNKON;

	return(DRW_OK);
}	/* end of v_onscbl() */



/*
 * Turn the symbol cursor blink off.
 */

int
v_offscbl()
{
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	gt_ts.t_stat &= ~BLNKON;

	return(DRW_OK);
}	/* end of v_offscbl() */
