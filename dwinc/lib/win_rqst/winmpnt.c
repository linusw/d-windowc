/* winmpnt.c */

/*
 * Function used to set up a new mouse pointer.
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
winmpnt(fd, mpp)
int		fd;		/* file descriptor for window or "super channel" */
struct	mousdat	*mpp;		/* pointer to mouse pointer data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINMPNT(fd, mpp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winmpnt() */
