/* winicon.c */

/*
 * Function used to set up an icon in a window.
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
winicon(fd, iconp)
int		fd;		/* file descriptor for window */
struct	icondat	*iconp;		/* pointer to icon data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINICON(fd, iconp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winicon() */
