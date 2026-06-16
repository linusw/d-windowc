/* fwinlevel.c */

/*
 * Function used to move a window to the top level through a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinlevel(fp)
FILE	*fp;		/* file pointer */
{
	if (winlevel(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinlevel() */
