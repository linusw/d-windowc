/* biodump.c */

/*
 * Function used to do a bitmap dump.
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
biodump(fd, bparp, bsize)
int		fd;		/* file descriptor */
struct	bmappar	*bparp;		/* pointer to dump parameter structure */
long		bsize;		/* size of bitmap dump area */
{
	int		rstat;		/* return status */
	extern	int	errno;

	if ((rstat = dnix(F_IOCR, fd, bparp, sizeof(struct bmappar) + bsize, BIODUMP, 0, 0, 0)) != 0) {
		errno = -rstat;
		return(-1);
	}
	return(0);
}	/* end of biodump() */
