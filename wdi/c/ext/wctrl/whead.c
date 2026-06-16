/* whead.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Insert a header in a window border.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_whead(wn, cp, sgn, flags)
Register int	wn;		/* window number */
unsigned char	*cp;		/* pointer to header string */
int		sgn;		/* symbol generator number */
word		flags;		/* flags */
{
	Register 	  iwindow *wsp;		/* pointer to internal window status */
	Register unsigned char	   *cp2;	/* used to copy the header string */
	Register unsigned char	   *cpbeg;	/* pointer to start of header string */
	Register	  symbgen  *sgp;	/* pointer to symbol generator header */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* window is not open */
	}
	if ((sgp = (symbgen *)m_find(MR_SGEN, sgn)) == NULL) {
		return(V_NOSYMB);	/* symbol generator not defined */
	}
	if (sgp->sg_fbs.s_y > Gv_hw.fg_dinbln - DOUTBLINE - 1) {
		return(V_FIT);		/* height of symbols to large */
	}

	/*
	 * First remove an old header if present.
	 */
#ifdef BLINK
	v_offblnk();
#endif BLINK
	v_mpoff();
	v_dsphdr(wsp, OFF);

	/*
	 * Copy the header string to the internal window structure.
	 */
	cpbeg = cp2 = &wsp->iw_head[0];
	while (cp2 - cpbeg < HDRSIZE && *cp != '\0') {
		*cp2++ = *cp++;
	}
	wsp->iw_hdrlen = cp2 - cpbeg;
	wsp->iw_hdsg = sgn;

	/*
	 * Now copy the flags.
	 */
	wsp->iw_stat &= ~(INVHEAD | INVTOP);
	if (flags & H_INVHD) {
		wsp->iw_stat |= INVHEAD;
	}
	if (flags & H_INVTOP) {
		wsp->iw_stat |= INVTOP;
	}

	/*
	 * Now display the new header.
	 */
	v_dsphdr(wsp, ON);
	v_mpon();
#ifdef BLINK
	v_onblnk();
#endif BLINK

	return(wn);
}	/* end of v_whead() */
