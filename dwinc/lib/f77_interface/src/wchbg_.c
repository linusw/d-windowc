/* wchbg_.c */

/*
 * F77 function used to change the background pattern.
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
wchbg_(fd, bcol, fcol, ccol, ptn, eno)
int		*fd;		/* file descriptor for "super channel" */
int		*bcol;		/* background colour */
int		*fcol;		/* foreground colour */
int		*ccol;		/* contour colour */
int		*ptn;		/* pattern mask */
int		*eno;		/* error number */
{
	Register int	cnt;		/* counter */
	Register word	*pp;		/* used to copy pattern */
	int		rstat;		/* return status */
	struct	 bgdata	bgd;		/* background data structure */
	extern	 int	errno;

	bgd.bg_bcol = *bcol;
	bgd.bg_fcol = *fcol;
	bgd.bg_ccol = *ccol;
	cnt = 16;
	pp = &bgd.bg_ptn[0];
	do {
		*pp++ = *ptn++;
	} while (--cnt > 0);
	if ((rstat = WINCHBG(*fd, &bgd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of wchbg_() */
