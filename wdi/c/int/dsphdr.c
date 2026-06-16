/* dsphdr.c */

/* 1986-10-15, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Display or remove the window header for a window, if there is any.
 * If the border type does not allow a header or the header is too long to fit
 * in the current border, nothing is displayed.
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
v_dsphdr(wsp, cflag)
iwindow	*wsp;		/* pointer to internal window status */
int	cflag;		/* clear header flag (clear if OFF) */
{
	v_ldsphdr(wsp, cflag, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);

	return;
}	/* end of v_dsphdr() */
