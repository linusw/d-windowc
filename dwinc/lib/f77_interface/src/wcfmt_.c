/* wcfmt_.c */

/*
 * F77 function used to change the font map table.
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
wcfmt_(fd, fmt, eno)
int		*fd;		/* file descriptor for window or "super channel" */
Register int	*fmt;		/* font map table array */
int		*eno;		/* error number */
{
	Register int	 cnt;		/* counter */
	Register short	 *ftp;		/* used to copy font map table */
	int		 rstat;		/* return status */
	struct	 fontmap fmtd;		/* font map table data structure */
	extern	 int	 errno;

	cnt = 2 * FMAPSZ;
	ftp = &fmtd.fm_tbl[0];
	do {
		*ftp++ = *fmt++;
	} while (--cnt > 0);
	if ((rstat = WINCFMT(*fd, &fmtd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of wcfmt_() */
