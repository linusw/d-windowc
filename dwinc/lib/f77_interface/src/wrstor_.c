/* wrstor_.c */

/*
 * F77 function used to restore the screen.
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
wrstor_(fd, eno)
int	*fd;		/* file descriptor for "super channel" */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINRSTOR(*fd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of wrstor_() */
