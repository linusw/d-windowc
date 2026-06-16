/* winrstor.c */

/*
 * Function used to restore the screen.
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
winrstor(fd)
int	fd;		/* file descriptor for "super channel" */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINRSTOR(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winrstor() */
