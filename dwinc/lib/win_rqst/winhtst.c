/* winhtst.c */

/*
 * Function used to test if a file descriptor refers to the window handler.
 */

/* 1987-01-13, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winhtst(fd)
int	fd;		/* file descriptor to test */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINHTST(fd)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winhtst() */
