/* wksig_.c */

/*
 * F77 function used to set up a keyboard signal for a window.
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
wksig_(fd, sig, eno)
int	*fd;		/* file descriptor of the window */
int	*sig;		/* keyboard signal */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINKSIG(*fd, sig)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of wksig_() */
