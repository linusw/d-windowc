/* mpdisble.c */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function disables the mouse pointer.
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

v_mpdisble()
{
	v_mpoff();
	gt_mpnt.pd_flags &= ~PD_ON;
	v_mpon();

	return;
}	/* end of mpdisble() */
