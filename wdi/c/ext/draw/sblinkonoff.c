/* sblinkonoff.c */

/*
 * This file contains functions to turn the symbol cursor blink on or off in
 * the window currently drawn in.
 */

/* 1985-10-31, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_onscbl()
 *	v_offscbl()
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
 * Turn the symbol cursor blink on.
 */

int
v_onscbl()
{
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	Gv_draw.ds_wsp->iw_flags |= W_BLNKON;

	return(DRW_OK);
}	/* end of v_onscbl() */



/*
 * Turn the symbol cursor blink off.
 */

int
v_offscbl()
{
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	Gv_draw.ds_wsp->iw_flags &= ~W_BLNKON;

	return(DRW_OK);
}	/* end of v_offscbl() */
