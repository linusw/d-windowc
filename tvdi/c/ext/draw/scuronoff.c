/* scuronoff.c */

/*
 * This file contains functions to turn the symbol cursor on or off.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_scon()
 *	v_scoff()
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
 * Turn the symbol cursor on.
 */

int
v_scon()
{
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	gt_ts.t_stat |= CURON;

	return(DRW_OK);
}	/* end of v_scon() */



/*
 * Turn the symbol cursor off.
 */

int
v_scoff()
{
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	gt_ts.t_stat &= ~CURON;

	return(DRW_OK);
}	/* end of v_scoff() */
