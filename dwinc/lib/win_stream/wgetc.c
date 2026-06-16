/* wgetc.c */

/*
 * Read a character from a window input stream. Returns WEOF if end of file
 * or error, otherwise the read character.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wgetc(wp)
Register WINDOW	*wp;
{
	if (wp->_wincnt <= 0) {

		/*
		 * Flush the output stream if it is not empty.
		 */
		if (wp->_wbcur > wp->_wbbeg) {
			wflush(wp);
		}
		wp->_winbp = &wp->_winbuf[4];
		if ((wp->_wincnt = read(wp->_wfd, wp->_winbp, 16)) <= 0) {
			wp->_werr = WEOF;
			return(WEOF);
		}
	}
	wp->_wincnt--;

	return(*(wp->_winbp)++ & 0xff);
}	/* end of wgetc() */
