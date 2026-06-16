/* wwincfmt.c */

/*
 * Function used to change the font map table through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwincfmt(wp, fmapp)
WINDOW		*wp;		/* window stream pointer */
struct	fontmap	*fmapp;		/* pointer to font map table */
{
	if (wincfmt(wfileno(wp), fmapp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwincfmt() */
