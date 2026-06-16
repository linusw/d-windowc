/* wtest_.c */

/*
 * F77 function used to test if window mode is enabled.
 */

/* 1987-06-29, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wtest_(fd, eno)
int	*fd;		/* file descriptor for window */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINTEST(*fd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wtest_() */
