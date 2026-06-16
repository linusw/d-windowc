/* opncnt.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Get the number of currently open windows.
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

int
v_opncnt()
{
	return(Gv_nwin);
}	/* end of v_opncnt() */
