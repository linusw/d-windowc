/* fwinrpal.c */

/*
 * Function used to read the palette table for a window through a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinrpal(fp, palp)
FILE		*fp;		/* file pointer */
unsigned char	*palp;		/* pointer to where to put palette table */
{
	if (winrpal(fileno(fp), palp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinrpal() */
