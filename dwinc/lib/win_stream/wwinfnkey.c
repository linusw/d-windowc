/* wwinfnkey.c */

/*
 * Function used to program a top row funtion key for a window through a
 * window stream.
 */

/* 1987-10-14, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinfnkey(wp, wfkp, size)
WINDOW		*wp;		/* window stream pointer */
struct	waltdat	*wfkp;		/* pointer to function key data */
int		size;		/* size of data */
{
	if (winfnkey(wfileno(wp), wfkp, size) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinfnkey() */
