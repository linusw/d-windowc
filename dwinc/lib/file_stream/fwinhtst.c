/* fwinhtst.c */

/*
 * Function used to test if a file pointer refers to the window handler.
 */

/* 1987-01-13, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinhtst(fp)
FILE	*fp;		/* file pointer */
{
	if (winhtst(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinhtst() */
