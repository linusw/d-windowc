/* fwinstat.c */

/*
 * Function used to get the status of a window through a file stream.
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
fwinstat(fp, winp)
FILE		*fp;		/* file pointer */
struct	windat	*winp;		/* pointer to window data */
{
	if (winstat(fileno(fp), winp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinstat() */
