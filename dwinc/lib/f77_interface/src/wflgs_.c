/* wflgs_.c */

/*
 * F77 function used to alter the flags for a window.
 */

/* 1987-06-29, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
winflgs(fd, flags, eno)
int	*fd;		/* file descriptor for the window */
int	*flags;		/* new flags for the window */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	struct	flgdata	fld;		/* flags data structure */
	extern	int	errno;

	fld.fl_flags = *flags;
	if ((rstat = WINFLGS(*fd, &fld)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of wflgs_() */
