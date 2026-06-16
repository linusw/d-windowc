/* winszrel.c */

/*
 * Function used to set the "size hint" for a window.
 */

/* 1987-10-14, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winszrel(fd, wszp)
int		fd;		/* file descriptor */
struct	wszrel	*wszp;		/* window "hint size" data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINSZREL(fd, wszp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winszrel() */
