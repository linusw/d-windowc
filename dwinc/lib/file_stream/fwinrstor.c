/* fwinrstor.c */

/*
 * Function used to restore the screen through a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinrstor(fp)
FILE	*fp;		/* file pointer */
{
	if (winrstor(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinrstor() */
