/* fwinchbg.c */

/*
 * Function used to change the background pattern through a file stream.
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
fwinchbg(fp, bgp)
FILE		*fp;		/* file pointer */
struct	bgdata	*bgp;		/* pointer to window data */
{
	if (winchbg(fileno(fp), bgp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinchbg() */
