/* scuronoff.c */

/*
 * This file contains functions to turn the symbol cursor on or off in the
 * window currently drawn in.
 */

/* 1985-10-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_scon()
 *	v_scoff()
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
 * Turn the symbol cursor on.
 */

int
v_scon()
{
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	Gv_draw.ds_wsp->iw_flags |= W_CURON;

	return(DRW_OK);
}	/* end of v_scon() */



/*
 * Turn the symbol cursor off.
 */

int
v_scoff()
{
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	Gv_draw.ds_wsp->iw_flags &= ~W_CURON;

	return(DRW_OK);
}	/* end of v_scoff() */
