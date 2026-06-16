/* winccmt.c */

/*
 * Function used to change the colour map table.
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
winccmt(fd, cmapp)
int		fd;		/* file descriptor for the window or the "super channel" */
struct	colmap	*cmapp;		/* pointer to colour map table */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINCCMT(fd, cmapp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of winccmt() */
