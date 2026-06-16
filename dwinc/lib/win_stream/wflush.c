/* wflush.c */

/*
 * Flush a window output stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wflush(wp)
Register WINDOW	*wp;
{
	if (wp->_wbcur > wp->_wbbeg) {
		if (write(wp->_wfd, wp->_wbbeg, wp->_wbcur - wp->_wbbeg) < 0) {
			wp->_werr = WEOF;	/* error */
		}
		wp->_wbcur = wp->_wbbeg;
	}

	return;
}	/* end of wflush() */
