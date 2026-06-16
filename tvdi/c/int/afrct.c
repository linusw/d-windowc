/* afrct.c */

/*
 * This function fills a rectangle in the frame buffer with the specified
 * colour.
 * It is a faster version of the AFRCT command of the ACRTC.
 * It uses the SCLR and CLR commands.
 */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

#include	<tvdi.h>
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


v_afrct(left, right, down, up, bcolw, mask)
Register int	left;		/* left side of area to clear */
Register int	right;		/* right side of area to clear */
int		down;		/* lower side of area to clear */
Register int	up;		/* upper side of area to clear */
word		bcolw;		/* colour used to fill with */
col_t		mask;		/* mask indicating which bitplanes to clear */
{
	Register	  long	  addr;		/* frame buffer address */
	Register	  int	  aleft;	/* left side (aligned) */
	Register	  int	  aright;	/* right side (aligned) */
	int			  tmp;		/* temporary */
	col_t			  tmpmask;	/* temporary mask */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register struct	  iconfig *hwp;		/* pointer to hardware-dependent things */

	hwp = &gt_hw;

	/*
	 * Compute left and right word aligned sides.
	 */
	aleft = Wholeword(left + hwp->fg_ppw - 1);
	aright = Wholeword(right + 1) - 1;
	cmdreg = Gcaddr();

	/*
	 * Clear the remaining pixels on the left side. The MASK register is
	 * used to exclude pixels which shall not be affected.
	 */
	if (aleft > left) {
		addr = (hwp->fg_usr.cf_rorg - up) * hwp->fg_usr.cf_mwidth +
		       hwp->fg_usr.cf_corg + left / hwp->fg_ppw;
		if (right < aleft) {
			if ((tmp = right + 1 - Wholeword(right + 1)) > 0) {
				mask &= (1 << (tmp * hwp->fg_usr.cf_bppix)) - 1;
			}
		}
		tmpmask = mask;
		if ((tmp = left - Wholeword(left)) > 0) {
			tmpmask &= ~((1 << (tmp * hwp->fg_usr.cf_bppix)) - 1);
		}
		Accwempty();
		Awtcmd(Wpr(RN_RWP0), cmdreg);
		Awtcmd((addr >> 12) | DN_BS, cmdreg);
		Awtcmd(Wpr(RN_RWP1), cmdreg);
		Awtcmd(addr << 4, cmdreg);
		Accwempty();
		Awtcmd(Wpr(RN_MASK), cmdreg);
		Awtcmd(tmpmask, cmdreg);
		Awtcmd(Sclr(MM_RPLC), cmdreg);
		Awtcmd(bcolw, cmdreg);
		Awtcmd(0, cmdreg);
		Awtcmd(down - up, cmdreg);
	}

	/*
	 * Clear the remaining pixels on the right side. Pixel which shall not
	 * be affected are excluded using the MASK register.
	 */
	if (aright < right && right >= aleft) {
		addr = (hwp->fg_usr.cf_rorg - up) * hwp->fg_usr.cf_mwidth +
		       hwp->fg_usr.cf_corg + (aright + 1) / hwp->fg_ppw;
		tmpmask = mask;
		if ((tmp = right + 1 - Wholeword(right + 1)) > 0) {
			tmpmask &= (1 << (tmp * hwp->fg_usr.cf_bppix)) - 1;
		}
		Accwempty();
		Awtcmd(Wpr(RN_RWP0), cmdreg);
		Awtcmd((addr >> 12) | DN_BS, cmdreg);
		Awtcmd(Wpr(RN_RWP1), cmdreg);
		Awtcmd(addr << 4, cmdreg);
		Accwempty();
		Awtcmd(Wpr(RN_MASK), cmdreg);
		Awtcmd(tmpmask, cmdreg);
		Awtcmd(Sclr(MM_RPLC), cmdreg);
		Awtcmd(bcolw, cmdreg);
		Awtcmd(0, cmdreg);
		Awtcmd(down - up, cmdreg);
	}

	/*
	 * Clear the big part.
	 */
	if (aleft <= aright) {
		addr = (hwp->fg_usr.cf_rorg - up) * hwp->fg_usr.cf_mwidth +
		       hwp->fg_usr.cf_corg + aleft / hwp->fg_ppw;
		Accwempty();
		Awtcmd(Wpr(RN_RWP0), cmdreg);
		Awtcmd((addr >> 12) | DN_BS, cmdreg);
		Awtcmd(Wpr(RN_RWP1), cmdreg);
		Awtcmd(addr << 4, cmdreg);
		if (mask == (col_t )~0) {	/* New cast pm 890914 */
			Awtcmd(Clr(), cmdreg);
		}
		else {
			Accwempty();
			Awtcmd(Wpr(RN_MASK), cmdreg);
			Awtcmd(mask, cmdreg);
			Awtcmd(Sclr(MM_RPLC), cmdreg);
		}
		Awtcmd(bcolw, cmdreg);
		Awtcmd((aright + 1 - aleft) / hwp->fg_ppw - 1, cmdreg);
		Awtcmd(down - up, cmdreg);
	}

	return;
}	/* end of v_afrct() */
