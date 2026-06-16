/* wwincnt.c */

/*
 * Function used to obtain the number of open and created windows through a
 * window stream.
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
wwincnt(wp, wcp)
WINDOW		*wp;		/* window stream pointer */
struct	opnstat	*wcp;		/* pointer to where to put counts */
{
	if (wincnt(wfileno(wp), wcp) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwincnt() */
