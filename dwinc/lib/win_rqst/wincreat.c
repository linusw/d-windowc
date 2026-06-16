/* wincreat.c */

/*
 * Function used to create a new window.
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
wincreat(fd, winp)
int		fd;		/* file descriptor */
struct	windat	*winp;		/* pointer to window data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINCREAT(fd, winp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wincreat() */
