/* clrall.c */

/* 1985-10-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function clears the whole virtual screen (it overrides the clipping
 * area) using the current background colour for the window currently drawn
 * in.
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
v_clrall()
{
	return(v_clear(0, Gv_draw.ds_wsp->iw_vir.r_s.s_x - 1, 0, Gv_draw.ds_wsp->iw_vir.r_s.s_y - 1));
}	/* end of v_clrall() */
