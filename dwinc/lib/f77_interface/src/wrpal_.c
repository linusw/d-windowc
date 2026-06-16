/* wrpal_.c */

/*
 * F77 function used to read the palette table for a window.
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
wrpal_(fd, paltbl, eno)
int		*fd;		/* file descriptor for window */
Register int	*paltbl;	/* palette table array */
int		*eno;		/* error number */
{
	Register	  int	cnt;		/* counter */
	Register unsigned char	*ptp;		/* used to copy palette table */
	int			rstat;		/* return status */
	unsigned	  char	buf[3*256];	/* used to obtain palette table */
	extern		  int	errno;

	ptp = &buf[0];
	if ((rstat = WINRPAL(*fd, ptp)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	cnt = 3 * 256;
	do {
		*paltbl++ = *ptp++;
	} while (--cnt > 0);

	return(0);
}	/* end of wrpal_() */
