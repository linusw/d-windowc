/* winhead.c */

/*
 * Function used to change the header of a window.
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
winhead(fd, headp)
int		fd;		/* file descriptor */
struct	headata	*headp;		/* pointer to window header data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINHEAD(fd, headp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winhead() */
