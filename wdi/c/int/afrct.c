/* afrct.c */

/*
 * This function fills a rectangle in the frame buffer with the specified
 * colour.
 * It is a faster version of the AFRCT command of the ACRTC.
 * It uses the SCLR and CLR commands.
 */

/* 1986-02-07, Peter Andersson, Dataindustrier DIAB AB */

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
v_afrct(left, right, down, up, bcolw, mask)
Register int	left;		/* left side of area to clear */
Register int	right;		/* right side of area to clear */
int		down;		/* lower side of area to clear */
Register int	up;		/* upper side of area to clear */
word		bcolw;		/* colour used to fill with */
col_t		mask;		/* mask indicating which bitplanes to clear */
{
	Register	  long	addr;		/* frame buffer address */
	Register	  int	aleft;		/* left side (aligned) */
	Register	  int	aright;		/* right side (aligned) */
	int			tmp;		/* temporary */
	col_t			tmpmask;	/* temporary mask */
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */

	/*
	 * Compute left and right word aligned sides.
	 */
	aleft = WHOLEWORD(left + Gv_hw.fg_ppw - 1);
	aright = WHOLEWORD(right + 1) - 1;
	cmdreg = GCADDR();

	/*
	 * Clear the remaining pixels on the left side. The MASK register is
	 * used to exclude pixels which shall not be affected.
	 */
	if (aleft > left) {
		addr = (Gv_hw.fg_usr.cf_rorg - up) * Gv_hw.fg_usr.cf_mwidth +
		       Gv_hw.fg_usr.cf_corg + left / Gv_hw.fg_ppw;
		if (right < aleft) {
			if ((tmp = right + 1 - WHOLEWORD(right + 1)) > 0) {
				mask &= (1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1;
			}
		}
		tmpmask = mask;
		if ((tmp = left - WHOLEWORD(left)) > 0) {
			tmpmask &= ~((1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1);
		}
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((addr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(addr << 4, cmdreg);
		ACCWEMPTY();
		AWTCMD(Wpr(RN_MASK), cmdreg);
		AWTCMD(tmpmask, cmdreg);
		AWTCMD(Sclr(MM_RPLC), cmdreg);
		AWTCMD(bcolw, cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(down - up, cmdreg);
	}

	/*
	 * Clear the remaining pixels on the right side. Pixel which shall not
	 * be affected are excluded using the MASK register.
	 */
	if (aright < right && right >= aleft) {
		addr = (Gv_hw.fg_usr.cf_rorg - up) * Gv_hw.fg_usr.cf_mwidth +
		       Gv_hw.fg_usr.cf_corg + (aright + 1) / Gv_hw.fg_ppw;
		tmpmask = mask;
		if ((tmp = right + 1 - WHOLEWORD(right + 1)) > 0) {
			tmpmask &= (1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1;
		}
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((addr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(addr << 4, cmdreg);
		ACCWEMPTY();
		AWTCMD(Wpr(RN_MASK), cmdreg);
		AWTCMD(tmpmask, cmdreg);
		AWTCMD(Sclr(MM_RPLC), cmdreg);
		AWTCMD(bcolw, cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(down - up, cmdreg);
	}

	/*
	 * Clear the big part.
	 */
	if (aleft <= aright) {
		addr = (Gv_hw.fg_usr.cf_rorg - up) * Gv_hw.fg_usr.cf_mwidth +
		       Gv_hw.fg_usr.cf_corg + aleft / Gv_hw.fg_ppw;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((addr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(addr << 4, cmdreg);
		if (mask == (col_t )~0) { /* Cast pm 890914 */
			AWTCMD(Clr(), cmdreg);
		}
		else {
			ACCWEMPTY();
			AWTCMD(Wpr(RN_MASK), cmdreg);
			AWTCMD(mask, cmdreg);
			AWTCMD(Sclr(MM_RPLC), cmdreg);
		}
		AWTCMD(bcolw, cmdreg);
		AWTCMD((aright + 1 - aleft) / Gv_hw.fg_ppw - 1, cmdreg);
		AWTCMD(down - up, cmdreg);
	}

	return;
}	/* end of v_afrct() */
