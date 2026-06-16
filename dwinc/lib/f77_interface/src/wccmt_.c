/* wccmt_.c */

/*
 * F77 function used to change the colour map table.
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
wccmt_(fd, cmap, eno)
int		*fd;		/* file descriptor for the window or the "super channel" */
Register int	*cmap;		/* colour map array */
int		*eno;		/* error number */
{
	Register int	cnt;		/* counter */
	Register col_t	*cmp;		/* used to copy colour map */
	int		rstat;		/* return status */
	struct	 colmap	cmd;		/* colour map data structure */
	extern	int	errno;

	cnt = CMAPSZ;
	cmp = &cmd.cm_tbl[0];
	do {
		*cmp++ = *cmap++;
	} while (--cnt > 0);
	if ((rstat = WINCCMT(*fd, &cmd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of wccmt_() */
