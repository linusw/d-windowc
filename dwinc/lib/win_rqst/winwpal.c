/* winwpal.c */

/*
 * Function used to set up a new palette table for a window.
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
winwpal(fd, palp)
int		fd;		/* file descriptor of window */
unsigned char	*palp;		/* pointer to palette table */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINWPAL(fd, palp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winwpal() */
