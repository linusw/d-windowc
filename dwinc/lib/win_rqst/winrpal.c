/* winrpal.c */

/*
 * Function used to read the palette table for a window.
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
winrpal(fd, palp)
int		fd;		/* file descriptor for window */
unsigned char	*palp;		/* pointer to where to put palette table */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINRPAL(fd, palp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winrpal() */
