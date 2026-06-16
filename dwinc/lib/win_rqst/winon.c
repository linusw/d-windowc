/* winon.c */

/*
 * Function used to enable window mode.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winon(fd)
int	fd;		/* file descriptor */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINON(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winon() */
