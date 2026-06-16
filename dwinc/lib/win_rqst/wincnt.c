/* wincnt.c */

/*
 * Function used to obtain the number of open and created windows.
 */

/* 1986-08-30, Peter Andersson, Dataindustrier DIAB AB */

#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wincnt(fd, wcp)
int		fd;		/* file descriptor of the "super channel" */
struct	opnstat	*wcp;		/* pointer to where to put counts */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINCNT(fd, wcp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wincnt() */
