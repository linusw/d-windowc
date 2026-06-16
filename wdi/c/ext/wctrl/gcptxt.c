/* gcptxt.c */

/* 1986-09-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is called when a pointer to a text buffer containing text to
 * be copied between windows is desired. If no such buffer exist for the
 * specified window, a null pointer is returned.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

unsigned char *
v_gcptxt(wn)
int	wn;	/* window number of the destination window */
{
	return((unsigned char *)m_find(MR_CPTXT, wn));
}	/* end of v_gcptxt() */
