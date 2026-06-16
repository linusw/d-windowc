/* fwincfmt.c */

/*
 * Function used to change the font map table through a file stream.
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
fwincfmt(fp, fmapp)
FILE		*fp;		/* file pointer */
struct	fontmap	*fmapp;		/* pointer to font map table */
{
	if (wincfmt(fileno(fp), fmapp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwincfmt() */
