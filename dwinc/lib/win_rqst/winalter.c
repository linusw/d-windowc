/* winalter.c */

/*
 * Function used to alter a window.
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
winalter(fd, waltp)
int		fd;		/* file descriptor */
struct	waltdat	*waltp;		/* pointer to window alter data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINALTER(fd, waltp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winalter() */
