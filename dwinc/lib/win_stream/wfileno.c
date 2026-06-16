/* wfileno.c */

/*
 * Return the file descriptor which corresponds to a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#undef	wfileno()

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wfileno(wp)
WINDOW	*wp;	/* window stream pointer */
{
	return(wp->_wfd);
}	/* end of wfileno() */
