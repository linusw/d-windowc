/* winksig.c */

/*
 * Function used to set up a keyboard signal for a window.
 */

/* 1986-09-21, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winksig(fd, sig)
int	fd;		/* file descriptor of the window */
int	sig;		/* keyboard signal */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINKSIG(fd, &sig)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winksig() */
