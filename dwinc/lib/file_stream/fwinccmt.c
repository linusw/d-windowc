/* fwinccmt.c */

/*
 * Function used to change the colour map table through a file stream.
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
fwinccmt(fp, cmapp)
FILE		*fp;		/* file pointer */
struct	colmap	*cmapp;		/* pointer to colour map table */
{
	if (winccmt(fileno(fp), cmapp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinccmt() */
