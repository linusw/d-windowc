/* wincfmt.c */

/*
 * Function used to change the font map table.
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
wincfmt(fd, fmapp)
int		fd;		/* file descriptor for window or "super channel" */
struct	fontmap	*fmapp;		/* pointer to font map table */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = WINCFMT(fd, fmapp)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of wincfmt() */
