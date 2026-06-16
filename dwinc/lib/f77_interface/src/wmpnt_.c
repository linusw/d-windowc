/* wmpnt_.c */

/*
 * F77 function used to set up a new mouse pointer.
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

#define		BITS16		0xffff		/* 16 bits mask */


int
wmpnt_(fd, xsz, ysz, xpnt, ypnt, bg, fg, bcol, fcol, eno)
int		*fd;		/* file descriptor for window or "super channel" */
int		*xsz;		/* width of mouse pointer */
int		*ysz;		/* height of mouse pointer */
int		*xpnt;		/* x coordinate, pointing pixel */
int		*ypnt;		/* y coordinate, pointing pixel */
Register int	*bg;		/* background colour mask */
Register int	*fg;		/* foreground colour mask */
int		*bcol;		/* background colour */
int		*fcol;		/* foreground colour */
int		*eno;		/* error number */
{
	Register dword	*bgp;		/* used to copy background mask */
	Register dword	*fgp;		/* used to copy foreground mask */
	Register int	cnt;		/* counter */
	int		rstat;		/* return status */
	struct	mousdat	md;
	extern	int	errno;

	md.md_xsz = *xsz;
	md.md_ysz = *ysz;
	md.md_xpnt = *xpnt;
	md.md_ypnt = *ypnt;
	cnt = 32;
	bgp = &md.md_bg[0];
	fgp = &md.md_fg[0];
	do {
		*bgp++ = (*bg & BITS16) | (((*bg + 32) & BITS16) << 16);
		*fgp++ = (*fg & BITS16) | (((*fg + 32) & BITS16) << 16);
		bg++;
		fg++;
	} while (--cnt > 0);
	md.md_bcol = *bcol;
	md.md_fcol = *fcol;
	if ((rstat = WINMPNT(*fd, &md)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of winmpnt() */
