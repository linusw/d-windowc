/* wpattern.c */

/*
 * Put a character on a window output stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#undef	wpattern()

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wpattern(wp, pno)
WINDOW	*wp;		/* window stream pointer */
int	pno;		/* new pattern number */
{
	wp->_wpno = pno;

	return;
}	/* end of wpattern() */
