/* bground.c */

/* 1985-09-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Change the background pattern.
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_bground(bpp, bcol, fcol, ccol)
Register word	*bpp;		/* pointer to new bit pattern */
Register col_t	bcol;		/* colour to be used when pattern bit cleared */
Register col_t	fcol;		/* colour to be used when pattern bit set */
Register col_t	ccol;		/* colour used to draw window contours in background */
{
	Register struct	bgdstruc *bgdp;	/* pointer to background data */
	Register	word	 *pp;	/* pointer to pattern (destination) */
	Register	int	 i;	/* counter */

	/*
	 * Copy the bit pattern.
	 */
	i = 16;
	bgdp = &Gv_bgd;
	pp = &bgdp->bd_ptn[0];
	do {
		*pp++ = *bpp++;
	} while (--i > 0);

	bgdp->bd_bcol = (*Gv_trcol)(bcol);
	bgdp->bd_fcol = (*Gv_trcol)(fcol);
	bgdp->bd_ccol = (*Gv_trcol)(ccol);

	/*
	 * Now redraw the background using the new pattern.
	 */
	v_drawbg();

	return;
}	/* end of v_bground() */
