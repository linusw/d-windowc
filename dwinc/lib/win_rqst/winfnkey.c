/* winfnkey.c */

/*
 * Function used to program one of the top row funtion keys.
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
winfnkey(fd, wfnkp, size)
int		fd;		/* file descriptor */
struct	wfnkey	*wfnkp;		/* pointer to function key header data */
int		size;		/* total size of data */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINFNKEY(fd, wfnkp, size)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winfnkey() */
