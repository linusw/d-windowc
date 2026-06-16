/* wwopen.c */

/*
 * Function used to open and create a new window. This function returns a
 * window stream pointer for the window or NULL if failure.
 */

/* 1986-10-05, Peter Andersson, Dataindustrier DIAB AB */

#include	<dwinc.h>
#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


WINDOW *
wwopen(mfp, winp, bp, size)
char		*mfp;		/* pointer to window handler mount file */
struct	windat	*winp;		/* pointer to window data */
char		*bp;		/* pointer to window stream output buffer */
int		size;		/* size of output buffer */
{
	Register int	fd;	/* file descriptor for window */
	WINDOW		*wastream();

	if ((fd = open(mfp, 2)) >= 0) {
		if (wincreat(fd, winp) == 0) {
			return(wastream(fd, bp, size));
		}
		close(fd);
	}

	return((WINDOW *)NULL);
}	/* end of wwopen() */
