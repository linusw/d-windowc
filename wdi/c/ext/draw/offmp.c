/* offmp.c */

/*
 * Make the mouse pointer invisible in the window currently drawn into.
 */

/* 1987-10-07, Peter Andersson, Diab Data AB */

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
v_offmp()
{
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	Gv_draw.ds_wsp->iw_stat |= MPOFF;

	return(DRW_OK);
}	/* end of v_offmp() */
