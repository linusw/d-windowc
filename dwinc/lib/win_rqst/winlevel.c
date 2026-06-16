/* winlevel.c */

/*
 * Function used to move a window to the top level.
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
winlevel(fd)
int	fd;		/* file descriptor */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINLEVEL(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winlevel() */
