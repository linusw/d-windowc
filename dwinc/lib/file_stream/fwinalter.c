/* fwinalter.c */

/*
 * Function used to alter a window through a file stream.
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
fwinalter(fp, waltp)
FILE		*fp;		/* file pointer */
struct	waltdat	*waltp;		/* pointer to window alter data */
{
	if (winalter(fileno(fp), waltp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinalter() */
