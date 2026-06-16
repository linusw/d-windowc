/* bmstat.c */

/*
 * This function returns the bitmap status (size and number of bits per pixel)
 * for the specified window or the whole screen.
 */

/* 1987-08-18, Peter Andersson, Diab Data AB */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_bmstat(wn, widthp, heightp, bppp)
int	wn;		/* window number */
int	*widthp;	/* where to put the width */
int	*heightp;	/* where to put the height */
int	*bppp;		/* where to put the number of bits per pixel */
{
	Register unsigned int	  cols;		/* number of colours */
	Register	  int	  bpp;		/* bits per pixel */
	Register	  iwindow *wsp;		/* pointer to internal window status */

	cols = Gv_hw.fg_usr.cf_colrs;
	bpp = 1;
	while (cols > 2) {
		bpp++;
		cols /= 2;
	}
	*bppp = bpp;
	if (wn == MAXWINS) {
		*widthp = Gv_hw.fg_usr.cf_scsz.s_x;
		*heightp = Gv_hw.fg_usr.cf_scsz.s_y;
	}
	else {
		if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
			return(V_NOTOPN);	/* no such window */
		}
		*widthp = wsp->iw_vir.r_s.s_x;
		*heightp = wsp->iw_vir.r_s.s_y;
	}

	return(wn);
}	/* end of v_bmstat() */
