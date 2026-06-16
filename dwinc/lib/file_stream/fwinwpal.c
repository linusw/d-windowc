/* fwinwpal.c */

/*
 * Function used to set up a new palette table for a window through a file
 * stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinwpal(fp, palp)
FILE		*fp;		/* file pointer */
unsigned char	*palp;		/* pointer to palette table */
{
	if (winwpal(fileno(fp), palp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinwpal() */
