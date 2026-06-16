/* wputc.c */

/*
 * Put a character on a window output stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#undef	wputc()

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wputc(wp, c)
Register WINDOW	*wp;
int		c;		/* character to put on stream */
{
	*(wp->_wbcur)++ = c;
	if (wp->_wbcur >= wp->_wbend) {
		wflush(wp);
	}

	return;
}	/* end of wputc() */
