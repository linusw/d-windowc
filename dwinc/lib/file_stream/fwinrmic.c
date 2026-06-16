/* fwinrmic.c */

/*
 * Function used to remove all icons in a window through a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinrmic(fp)
FILE	*fp;		/* file pointer */
{
	if (winrmic(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinrmic() */
