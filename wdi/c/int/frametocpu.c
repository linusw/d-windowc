/* frametocpu.c */

/* 1985-09-25, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function copies data from the frame buffer to the specified area in
 * the bitmap save area for a window.
 * Although the coordinates are given in pixels, the following rules must be
 * followed:
 *   'dleft' and 'sleft' must be the first pixel in a word.
 *   'dright' must be the last pixel in a word.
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
v_frametocpu(wsp, dleft, dright, ddown, dup, sleft, sdown)
Register iwindow *wsp;		/* pointer to internal window status */
int		 dleft;		/* left side of destination area */
int		 dright;	/* right side of destination area */
int		 ddown;		/* lower side of destination area */
int		 dup;		/* upper side of destination area */
int		 sleft;		/* left side of source area */
int		 sdown;		/* lower side of source area */
{
#ifndef ASM
	Register	  word	*sp1;		/* used when copying memory */
#endif  ASM
	Register volatile word	*cmdreg;	/* pointer to the command register of the ACRTC */
#ifndef ASM
	Register	  word	*sp2;		/* used when copying memory */
	Register	  int	cnt;		/* used as counter when copying */
#endif  ASM
	Register	  int	wrdprow;	/* number of words/row */
	Register	  int	rows;		/* number of pixel rows minus one */
	Register	  dword	addr;		/* frame buffer address */
	Register	  word	regval;		/* ACRTC register value */

	rows = dup - ddown;
	wrdprow = (dright - dleft + 1) / Gv_hw.fg_ppw - 1;
#ifndef ASM
	sp1 = sp2 = (word *)m_find(MR_BITMAP, wsp->iw_wn) + (wsp->iw_vir.r_s.s_y - 1 - ddown) *
		    wsp->iw_wordw + dleft / Gv_hw.fg_ppw;
#endif  ASM

	/*
	 * Set up the Read Write Pointer Register (RWP).
	 */
	addr = (Gv_hw.fg_usr.cf_rorg - sdown) * Gv_hw.fg_usr.cf_mwidth + Gv_hw.fg_usr.cf_corg +
	       sleft / Gv_hw.fg_ppw;
	cmdreg = GCADDR();
	ACCWEMPTY();
	AWTCMD(Wpr(RN_RWP0), cmdreg);
	AWTCMD((addr >> 12) | DN_BS, cmdreg);
	AWTCMD(Wpr(RN_RWP1), cmdreg);
	AWTCMD(addr << 4, cmdreg);

	/*
	 * Make sure the read FIFO is empty.
	 */
	ACCREMPTY(regval);

	/*
	 * Set the DDM bit of the CCR register.
	 */
	ADDRREG(R_CCR);
	regval = RDACRTC();
	regval |= CCR_DDM;
	WTACRTC(regval);
	ADDRREG(R_FE);

	/*
	 * Read the bitmap from the frame buffer.
	 */
	ACCWEMPTY();
	AWTCMD(Drd(), cmdreg);
	AWTCMD(wrdprow, cmdreg);
	AWTCMD(rows, cmdreg);
	WTDMA();
#ifdef ASM
	v_ftoc((word *)m_find(MR_BITMAP, wsp->iw_wn) + (wsp->iw_vir.r_s.s_y - 1 - ddown) *
	       wsp->iw_wordw + dleft / Gv_hw.fg_ppw, wrdprow, rows, wsp->iw_wordw,
	       GDRADDR());
#else  NOT ASM
	cmdreg = GDRADDR();
	do {
		cnt = wrdprow;
		do {
			*sp1++ = ARDDMA(cmdreg);
		} while (--cnt >= 0);
		sp1 = sp2 -= wsp->iw_wordw;
	} while (--rows >= 0);
#endif ASM

	/*
	 * Set and clear the ABT flag in the CCR register. Also clear the
	 * DDM flag.
	 */
	ADDRREG(R_CCR);
	regval = RDACRTC();
	regval |= CCR_ABT;
	WTACRTC(regval);
	regval &= ~(CCR_ABT | CCR_DDM);
	WTACRTC(regval);
	ADDRREG(R_FE);

	return;
}	/* end of v_frametocpu() */
