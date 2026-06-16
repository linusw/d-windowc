/* cputoframe.c */

/* 1985-09-25, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function copies data from the bitmap save area for a window to the
 * specified area in the frame buffer.
 * Although the coordinates are given in pixels, the following rules must be
 * followed:
 *   'sleft' and 'dleft' must be the first pixel in a word.
 *   'sright' must be the last pixel in a word.
 */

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

void
v_cputoframe(wsp, sleft, sright, sdown, sup, dleft, ddown)
Register iwindow *wsp;		/* pointer to internal window status */
int		 sleft;		/* left side of source area */
int		 sright;	/* right side of source area */
int		 sdown;		/* lower side of source area */
int		 sup;		/* upper side of source area */
int		 dleft;		/* left side of destination area */
int		 ddown;		/* lower side of destination area */
{
#ifndef ASM
	Register	  word	*sp1;		/* used when copying memory */
#endif  ASM
	Register volatile word	*cmdreg;	/* pointer to the command register of the ACRTC */
#ifndef ASM
	Register	  word	*sp2;		/* used when copying memory */
	Register	  int	cnt;		/* used as counter when copying */
#endif  ASM
	Register	  int	wrdprow;	/* number of words/row minus 1 */
	Register	  int	rows;		/* number of pixel rows minus one */
	Register	  long	addr;		/* frame buffer address */
	Register	  word	regval;		/* ACRTC register value */

	rows = sup - sdown;
	wrdprow = (sright - sleft + 1) / Gv_hw.fg_ppw - 1;
#ifndef ASM
	sp1 = sp2 = (word *)m_find(MR_BITMAP, wsp->iw_wn) + (wsp->iw_vir.r_s.s_y - 1 - sdown) *
		    wsp->iw_wordw + sleft / Gv_hw.fg_ppw;
#endif  ASM

	/*
	 * Set up the Read Write Pointer Register (RWP).
	 */
	addr = (Gv_hw.fg_usr.cf_rorg - ddown) * Gv_hw.fg_usr.cf_mwidth + Gv_hw.fg_usr.cf_corg +
	       dleft / Gv_hw.fg_ppw;
	cmdreg = GCADDR();
	ACCWEMPTY();
	AWTCMD(Wpr(RN_RWP0), cmdreg);
	AWTCMD((addr >> 12) | DN_BS, cmdreg);
	AWTCMD(Wpr(RN_RWP1), cmdreg);
	AWTCMD(addr << 4, cmdreg);

	/*
	 * Clear the DDM bit of the CCR register.
	 */
	ADDRREG(R_CCR);
	regval = RDACRTC();
	regval &= ~CCR_DDM;
	AWTACRTC(regval, cmdreg);
	ADDRREG(R_FE);

	/*
	 * Write the bitmap to the frame buffer.
	 */
	ACCWEMPTY();
	AWTCMD(Dwt(), cmdreg);
	AWTCMD(wrdprow, cmdreg);
	AWTCMD(rows, cmdreg);
#ifdef ASM
	v_ctof((word *)m_find(MR_BITMAP, wsp->iw_wn) + (wsp->iw_vir.r_s.s_y - 1 - sdown) *
	       wsp->iw_wordw + sleft / Gv_hw.fg_ppw, wrdprow, rows, wsp->iw_wordw, cmdreg);
#else  NOT ASM
	do {
		cnt = wrdprow;
		do {
			AWTCMD(*sp1++, cmdreg);
		} while (--cnt >= 0);
		sp1 = sp2 -= wsp->iw_wordw;
	} while (--rows >= 0);
#endif ASM

	return;
}	/* end of v_cputoframe() */
