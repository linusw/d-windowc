/* windlog.c */

/*
 * Function used to disable a window as a log window.
 */

/* 1987-09-30, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
windlog(fd)
int	fd;		/* file descriptor for window */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINDLOG(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of windlog() */
