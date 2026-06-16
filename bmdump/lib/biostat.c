/* biostat.c */

/*
 * Function used to obtain the bitmap status.
 */

/* 1987-08-20, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<bmapdump.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
biostat(fd, bstatp)
int		 fd;		/* file descriptor */
struct	bmapstat *bstatp;	/* pointer to bitmap status structure */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = dnix(F_IOCR, fd, bstatp, sizeof(struct bmapstat), BIOSTAT, 0, 0, 0)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of biostat() */
