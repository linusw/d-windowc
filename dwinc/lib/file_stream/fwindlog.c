/* fwindlog.c */

/*
 * Function used to disable a window as log window.
 */

/* 1987-09-30, Peter Andersson, Diab Data AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwindlog(fp)
FILE	*fp;		/* file pointer */
{
	if (windlog(fileno(fp)) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwindlog() */
