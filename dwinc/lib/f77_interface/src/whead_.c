/* whead_.c */

/*
 * F77 function used to change the header of a window.
 */

/* 1986-06-29, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
whead_(fd, str, sgn, flags, eno, slen)
int		*fd;		/* file descriptor */
Register char	*str;		/* header string */
int		*sgn;		/* symbol generator number */
int		*flags;		/* flags */
int		*eno;		/* error number */
int		slen;		/* length of 'str' (not visible in F77) */
{
	int			  rstat;	/* return status */
	Register	  int	  cnt;		/* counter */
	Register unsigned char	  *cp;		/* used to copy header string */
	struct	 	  headata hd;		/* header data structure */
	extern	 	  int	  errno;

	cnt = slen;
	if (cnt > HDRSIZE) {
		cnt = HDRSIZE;
	}
	cp = &hd.hd_str[0];
	while (--cnt >= 0) {
		*cp++ = *str++;
	}
	if (slen < HDRSIZE) {
		*cp = '\0';
	}
	hd.hd_sgn = *sgn;
	hd.hd_flags = *flags;
	if ((rstat = WINHEAD(*fd, &hd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of whead_() */
