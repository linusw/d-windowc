/* wempty.c */

/*
 * This function empties an input stream.
 */

/* 1986-11-09, Peter Andersson, Dataindustrier DIAB AB */

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wempty(wp)
WINDOW	*wp;		/* window input stream to empty */
{
	ioctl(wfileno(wp), TCFLSH, 0);
	wp->_wincnt = 0;

	return;
}	/* end of wempty() */
