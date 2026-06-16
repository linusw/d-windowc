/* balloc.c */

/* 1985-09-24, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function allocates memory to save the bitmap contents of a virtual
 * screen.
 * Returns OK if we succeeded to allocate memory, else ERROR.
 */

#include	<mmr.h>
#include	<wdi.h>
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
v_balloc(wsp)
Register iwindow *wsp;		/* pointer to internal window status */
{
	Register word	*bmp;	/* pointer to allocated area */
	Register long	size;	/* number of words to allocate */
#ifndef ASM
	Register word	bcolw;	/* a word filled with background colour */
#endif  NOT ASM

	/*
	 * Compute the number of words needed to store the bitmap of the
	 * virtual screen.
	 */
	size = (wsp->iw_vir.r_s.s_x * Gv_hw.fg_usr.cf_bppix + sizeof(word) * 8 - 1) / (sizeof(word) * 8);
	wsp->iw_wordw = size;		/* save width in units of words of virtual screen */
	size *= wsp->iw_vir.r_s.s_y;

	/*
	 * Now allocate the space.
	 */
	if ((bmp = (word *)m_alloc(sizeof(word) * size, MR_BITMAP, wsp->iw_wn)) == NULL) {
		return(ERROR);
	}
	if ((wsp->iw_flags & W_OVRLP) || wsp->iw_vir.r_s.s_x != wsp->iw_win.r_s.s_x ||
	    wsp->iw_vir.r_s.s_y != wsp->iw_win.r_s.s_y) {

		/*
		 * Clear the whole bitmap storage area using the background
		 * pattern for the window.
		 */
#ifdef ASM
		v_memfill(bmp, (long)size, (word)wsp->iw_cbcol, ~0);
#else  NOT ASM
		bcolw = (word)wsp->iw_cbcol;
		do {
			*bmp++ = bcolw;
		} while (--size > 0);
#endif ASM
	}
	else {

		/*
		 * Set the whole bitmap to "dirty", i.e. the contents in the
		 * frame buffer must be copied to CPU memory when a change
		 * to the window occurs.
		 */
		wsp->iw_mod.r_o.p_x = 0;
		wsp->iw_mod.r_c.p_x = WHOLEWORD(wsp->iw_vir.r_s.s_x - 1) + Gv_hw.fg_ppw - 1;
		wsp->iw_mod.r_o.p_y = 0;
		wsp->iw_mod.r_c.p_y = wsp->iw_vir.r_s.s_y - 1;
		wsp->iw_stat |= BMNUPD;
	}

	return(OK);
}	/* end of v_balloc() */
