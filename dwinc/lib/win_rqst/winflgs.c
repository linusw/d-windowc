/* winflgs.c */

/*
 * Function used to alter the flags for a window.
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
winflgs(fd, flagp)
int		fd;		/* file descriptor for the window */
struct	flgdata	*flagp;		/* pointer to new flags */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINFLGS(fd, flagp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winflgs() */
