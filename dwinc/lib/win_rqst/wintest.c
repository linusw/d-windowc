/* wintest.c */

/*
 * Function used to test if window mode is enabled.
 */

/* 1986-08-30, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wintest(fd)
int	fd;		/* file descriptor for window */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINTEST(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wintest() */
