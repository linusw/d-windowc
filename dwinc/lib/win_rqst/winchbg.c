/* winchbg.c */

/*
 * Function used to change the background pattern.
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
winchbg(fd, bgp)
int		fd;		/* file descriptor for "super channel" */
struct	bgdata	*bgp;		/* pointer to background data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINCHBG(fd, bgp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winchbg() */
