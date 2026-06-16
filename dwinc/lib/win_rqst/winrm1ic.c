/* winrm1ic.c */

/*
 * Function used to remove one icon from a window.
 */

/* 1986-08-30, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winrm1ic(fd, id)
int	fd;		/* file descriptor of the window */
int	id;		/* id of icon to remove */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINRM1IC(fd, &id)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winrm1ic() */
