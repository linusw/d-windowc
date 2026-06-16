/* fwinoff.c */

/*
 * Function used to disable window mode on a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinoff(fp)
FILE	*fp;		/* file pointer */
{
	if (winoff(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinoff() */
