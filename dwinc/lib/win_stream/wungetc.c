/* wungetc.c */

/*
 * Put a character back on a window input stream. Returns WEOF if the
 * character cannot be put back, otherwise the character.
 */

/* 1986-10-05, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wungetc(c, wp)
int		c;		/* character to put back */
Register WINDOW	*wp;		/* pointer to window stream */
{
	if (wp->_winbp > &wp->_winbuf[0]) {
		*--(wp->_winbp) = c;
		wp->_wincnt++;
		return(c);
	}

	return(WEOF);
}	/* end of wungetc() */
