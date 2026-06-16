/* fwinfnkey.c */

/*
 * Function used to program a top row funtion key for a window through a
 * file stream.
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
fwinfnkey(fp, wfkp, size)
FILE		*fp;		/* file pointer */
struct	waltdat	*wfkp;		/* pointer to function key data */
int		size;		/* size of data */
{
	if (winfnkey(fileno(fp), wfkp, size) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinfnkey() */
