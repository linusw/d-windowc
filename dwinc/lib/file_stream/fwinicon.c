/* fwinicon.c */

/*
 * Function used to set up an icon in a window on a file stream.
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
fwinicon(fp, iconp)
FILE		*fp;		/* file pointer */
struct	icondat	*iconp;		/* pointer to icon data */
{
	if (winicon(fileno(fp), iconp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinicon() */
