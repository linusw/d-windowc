/* mpdisble.c */

/* 1985-10-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function disables the mouse pointer.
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
v_mpdisble()
{
	v_mpoff();
	Gv_mpnt.pd_flags &= ~PD_ON;
	v_mpon();

	return;
}	/* end of mpdisble() */
