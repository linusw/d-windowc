/* fwopen.c */

/*
 * Function used to open and create a new window. This function returns a
 * file pointer for the window or NULL if failure.
 */

/* 1986-10-05, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


FILE *
fwopen(mfp, type, winp)
char		*mfp;		/* pointer to window handler mount file */
char		*type;		/* type of open (as in fopen()) */
struct	windat	*winp;		/* pointer to window data */
{
	Register FILE	*fp;	/* file pointer for window */
	FILE		*fopen();

	if ((fp = fopen(mfp, type)) != NULL) {
		if (fwincreat(fp, winp) == 0) {
			return(fp);
		}
		fclose(fp);
	}

	return((FILE *)NULL);
}	/* end of fwopen() */
