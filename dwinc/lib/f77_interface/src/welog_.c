/* welog_.c */

/*
 * F77 function used to enable a window as log window.
 */

/* 1987-09-30, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
welog_(fd, eno)
int	*fd;		/* file descriptor */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINELOG(*fd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of welog_() */
