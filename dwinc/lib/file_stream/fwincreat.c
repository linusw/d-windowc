/* fwincreat.c */

/*
 * Function used to create a new window on a file stream.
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
fwincreat(fp, winp)
FILE		*fp;		/* file pointer */
struct	windat	*winp;		/* pointer to window data */
{
	if (wincreat(fileno(fp), winp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwincreat() */
