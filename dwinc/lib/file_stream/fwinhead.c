/* fwinhead.c */

/*
 * Function used to change the header of a window through a file stream.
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
fwinhead(fp, headp)
FILE		*fp;		/* file pointer */
struct	headata	*headp;		/* pointer to header data */
{
	if (winhead(fileno(fp), headp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinhead() */
