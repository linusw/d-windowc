/* fwinflgs.c */

/*
 * Function used to alter the flags for a window through a file stream.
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
fwinflgs(fp, flagp)
FILE		*fp;		/* file pointer */
struct	flgdata	*flagp;		/* pointer to new flags */
{
	if (winflgs(fileno(fp), flagp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinflgs() */
