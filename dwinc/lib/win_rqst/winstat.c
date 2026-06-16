/* winstat.c */

/*
 * Function used to get the status of a window.
 */

/* 1986-08-30, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winstat(fd, winp)
int		fd;		/* file descriptor */
struct	windat	*winp;		/* pointer to where to put window data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINSTAT(fd, winp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winstat() */
