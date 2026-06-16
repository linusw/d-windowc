/* wwinrm1ic.c */

/*
 * Function used to remove one icon from a window through a window stream.
 */

/* 1986-10-03, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wwinrm1ic(wp, id)
WINDOW	*wp;		/* window stream pointer */
int	id;		/* id. of icon to remove */
{
	if (winrm1ic(wfileno(wp), id) < 0) {
		return(WEOF);
	}
	return(0);
}	/* end of wwinrm1ic() */
