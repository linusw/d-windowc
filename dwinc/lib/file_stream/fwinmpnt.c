/* fwinmpnt.c */

/*
 * Function used to set up a new mouse pointer through a file stream.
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
fwinmpnt(fp, mpp)
FILE		*fp;		/* file pointer */
struct	mousdat	*mpp;		/* pointer to mouse pointer data */
{
	if (winmpnt(fileno(fp), mpp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinmpnt() */
