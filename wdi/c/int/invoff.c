/* invoff.c */

/* 1985-09-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * If an icon is inverted, restore to normal.
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_invoff()
{
	if (Gv_inv.inv_flg != OFF) {
		v_invicon();
		Gv_inv.inv_flg = OFF;
	}

	return;
}	/* end of v_invoff() */
