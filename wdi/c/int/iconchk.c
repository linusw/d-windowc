/* iconchk.c */

/* 1985-09-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Check if the mouse pointer points to an icon and if so invert the icon
 * (if the I_INVERT flag is set).
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_iconchk()
{
	Register iwindow *wsp;		/* pointer to internal window status */

	if ((wsp = v_pwinno()) != NULL) {
		v_invon(wsp);
	}

	return;
}	/* end of v_iconchk() */
