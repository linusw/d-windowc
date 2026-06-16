/* fwinszrel.c */

/*
 * Function used to set the "size hint" for a window through a file stream.
 */

/* 1987-10-14, Peter Andersson, Diab Data AB */

#include	<stdio.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinszrel(fp, wszp)
FILE		*fp;		/* file pointer */
struct	wszrel	*wszp;		/* pointer to "size hint" data */
{
	if (winszrel(fileno(fp), wszp) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinszrel() */
