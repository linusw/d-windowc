/* fwincnt.c */

/*
 * Function used to obtain the number of open and created windows through a
 * file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwincnt(fp, wcp)
FILE		*fp;		/* file pointer */
struct	opnstat	*wcp;		/* pointer to where to put counts */
{
	if (wincnt(fileno(fp), wcp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwincnt() */
