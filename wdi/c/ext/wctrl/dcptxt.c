/* dcptxt.c */

/* 1986-09-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is called to inform the WDI that the text copy buffer for
 * the specified destination window is not needed any longer.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_dcptxt(wn)
int	wn;	/* window number of the destination window */
{
	m_free(MR_CPTXT, wn);

	return;
}	/* end of v_dcptxt() */
