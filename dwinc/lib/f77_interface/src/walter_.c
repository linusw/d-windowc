/* walter_.c */

/*
 * F77 function used to alter a window.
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
walter_(fd, vxorg, vyorg, wxorg, wyorg, wxsz, wysz, eno)
int	*fd;		/* file descriptor */
int	*vxorg;		/* x coordinate of virtual screen origin */
int	*vyorg;		/* y coordinate of virtual screen origin */
int	*wxorg;		/* x coordinate of window origin */
int	*wyorg;		/* y coordinate of window origin */
int	*wxsz;		/* width of window */
int	*wysz;		/* height of window */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	struct	waltdat	ad;		/* alter data structure */
	extern	int	errno;

	ad.ad_vxorg = *vxorg;
	ad.ad_vyorg = *vyorg;
	ad.ad_wxorg = *wxorg;
	ad.ad_wyorg = *wyorg;
	ad.ad_wxsz = *wxsz;
	ad.ad_wysz = *wysz;
	if ((rstat = WINALTER(*fd, &ad)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}

	return(0);
}	/* end of walter_() */
