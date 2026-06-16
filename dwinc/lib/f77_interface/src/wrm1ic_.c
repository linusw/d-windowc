/* wrm1ic_.c */

/*
 * F77 function used to remove one icon from a window.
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
wrm1ic_(fd, id, eno)
int	*fd;		/* file descriptor of the window */
int	*id;		/* id of icon to remove */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINRM1IC(*fd, id)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wrm1ic_() */
