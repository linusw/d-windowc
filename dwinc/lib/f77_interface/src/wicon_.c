/* wicon_.c */

/*
 * F77 function used to set up an icon in a window.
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
wicon_(fd, xorg, yorg, xsz, ysz, seq, imsk, flags, id, eno, slen)
int		*fd;		/* file descriptor for window */
int		*xorg;		/* x coordinate for icon */
int		*yorg;		/* y coordinate for icon */
int		*xsz;		/* width of icon */
int		*ysz;		/* height of icon */
Register char	*seq;		/* icon sequence */
int		*imsk;		/* invert mask */
int		*flags;		/* icon flags */
int		*id;		/* where to return icon id. */
int		*eno;		/* error number */
int		slen;		/* length of 'seq' (not visible in F77) */
{
	Register int	 cnt;		/* counter */
	Register char	 *cp;		/* used to copy icon sequence */
	int		 rstat;		/* return status */
	struct	 icondat icd;		/* icon data structure */
	extern	 int	 errno;

	icd.id_xorg = *xorg;
	icd.id_yorg = *yorg;
	icd.id_xsz = *xsz;
	icd.id_ysz = *ysz;
	cnt = slen;
	if (cnt > ISEQLEN) {
		cnt = ISEQLEN;
	}
	cp = &icd.id_seq[0];
	while (--cnt >= 0) {
		*cp++ = *seq++;
	}
	if (slen < ISEQLEN) {
		*cp = '\0';
	}
	icd.id_imsk = *imsk;
	icd.id_flags = *flags;
	if ((rstat = WINICON(*fd, &icd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	*id = icd.id_id;

	return(0);
}	/* end of wicon_() */
