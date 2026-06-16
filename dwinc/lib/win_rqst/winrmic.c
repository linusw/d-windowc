/* winrmic.c */

/*
 * Function used to remove all icons in a window.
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
winrmic(fd)
int	fd;		/* file descriptor for the window */
{
	int		rstat;		/* return status */
	extern int	errno;

	if ((rstat = WINRMIC(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winrmic() */
