/* wwpal_.c */

/*
 * F77 function used to set up a new palette table for a window.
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
wwpal_(fd, paltbl, eno)
int		*fd;		/* file descriptor of window */
Register int	*paltbl;	/* pointer to palette table */
int		*eno;		/* error number */
{
	Register	  int	cnt;		/* counter */
	Register unsigned char	*ptp;		/* used to copy palette table */
	int			rstat;		/* return status */
	unsigned	  char	buf[3*256];	/* palette data */
	extern		  int	errno;

	cnt = 3 * 256;
	ptp = &buf[0];
	do {
		*ptp++ = *paltbl++;
	} while (--cnt > 0);
	if ((rstat = WINWPAL(*fd, &buf[0])) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of winwpal() */
