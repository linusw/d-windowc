/* wopen.c */

/*
 * Function used to open and create a new window. This function returns the
 * file descriptor for the window or -1 if failure.
 */

/* 1986-10-05, Peter Andersson, Dataindustrier DIAB AB */

#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wopen(mfp, winp)
char		*mfp;		/* pointer to window handler mount file */
struct	windat	*winp;		/* pointer to window data */
{
	Register int	fd;	/* file descriptor for window */

	if ((fd = open(mfp, 2)) >= 0) {
		if (wincreat(fd, winp) == 0) {
			return(fd);
		}
		close(fd);
	}

	return(-1);
}	/* end of wopen() */
