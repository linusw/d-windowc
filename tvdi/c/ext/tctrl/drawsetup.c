/* drawsetup.c */

/*
 * This file contains functions to prepare for drawing on the terminal and to
 * restore when the drawing is completed.
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_pdraw()
 *	v_edraw()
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
 * Prepare for drawing in on the terminal.
 */

v_pdraw()
{
	char			 *m_find();

	gt_draw.ds_sgp = (symbgen *)m_find(MR_SGEN, gt_ts.t_symb);
	gt_draw.ds_flags = 0;

	return;
}	/* end of v_pdraw() */



/*
 * End drawing.
 */

v_edraw()
{
	if (gt_draw.ds_flags & DS_DRRDY) {
		v_curon();
		v_mpon();
#ifdef BLINK
		v_onblnk();
#endif BLINK
	}

	return;
}	/* end of v_edraw() */
