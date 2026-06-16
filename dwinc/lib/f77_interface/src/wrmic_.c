/* wrmic_.c */

/*
 * F77 function used to remove all icons in a window.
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
wrmic_(fd, eno)
int	*fd;		/* file descriptor for the window */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern int	errno;

	if ((rstat = WINRMIC(*fd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wrmic_() */
