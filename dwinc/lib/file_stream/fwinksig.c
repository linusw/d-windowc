/* fwinksig.c */

/*
 * Function used to set up a keyboard signal for a window through a file
 * stream.
 */

/* 1986-09-21, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinksig(fp, sig)
FILE	*fp;		/* file pointer */
int	sig;		/* keyboard signal */
{
	if (winksig(fileno(fp), sig) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinksig() */
