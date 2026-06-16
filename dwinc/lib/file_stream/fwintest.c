/* fwintest.c */

/*
 * Function used to test if window mode is enabled through a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwintest(fp)
FILE	*fp;		/* file pointer */
{
	if (wintest(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwintest() */
