/* whtst_.c */

/*
 * F77 function used to test if a file descriptor refers to the window handler.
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
whtst_(fd, eno)
int	*fd;		/* file descriptor to test */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINHTST(*fd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of whtst_() */
