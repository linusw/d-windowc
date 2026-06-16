/* scroll.c */

/*
 * This file contains functions to scroll the screen (normal and reverse
 * scroll).
 */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_scroll()
 *	upscr()
 *	downscr()
 */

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



/*
 * Scroll the terminal the specified number of pixel lines.
 * Reverse scroll is performed if 'step' is negative.
 */

int
v_scroll(down, up, step)
Register int	down;	/* lower pixel row of the area to scroll */
Register int	up;	/* upper pixel row of the area to scroll */
Register int	step;	/* number of pixel rows to scroll */
{
	Register	trmstat	*tsp;	/* pointer to internal terminal status */
	Register struct	iconfig	*hwp;	/* pointer to hardware-dependent things */

	tsp = &gt_ts;
	hwp = &gt_hw;
	if (down < 0) {
		down = 0;
	}
	if (up > hwp->fg_scm1.s_y) {
		up = hwp->fg_scm1.s_y;
	}
	if (down > up || step == 0) {
		return(DRW_ERR);
	}

	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Scroll the window in the frame buffer, or clear if big scroll.
	 */
	if (step > 0) {

		/*
		 * Normal scroll.
		 */
		if (step > up - down) {
			step = up - down + 1;
		}
		else {
			upscr(up - step, up, up - down - step, tsp->t_bmask);
		}

		/*
		 * Clear the 'step' last pixel rows of the scroll area.
		 */
		v_afrct(0, hwp->fg_scm1.s_x, down, down + step - 1, tsp->t_tbcol, tsp->t_bmask);
	}
	else {

		/*
		 * Reverse scroll.
		 */
		step = -step;
		if (step > up - down) {
			step = up - down + 1;
		}
		else {
			downscr(down + step, down, up - down - step, tsp->t_bmask);
		}

		/*
		 * Clear the first 'step' pixel rows of the scroll area.
		 */
		v_afrct(0, hwp->fg_scm1.s_x, up - step + 1, up, tsp->t_tbcol, tsp->t_bmask);
	}

	return(DRW_OK);
}	/* end of v_scroll() */



/*
 * This function scrolls the screen upwards (normal scroll).
 */

static
upscr(sup, dup, ysiz, mask)
int		sup;		/* upper side of source area */
int		dup;		/* upper side of destination area */
int		ysiz;		/* y size minus one */
col_t		mask;		/* mask indicating which bitplanes that shall be scrolled */
{
	Register	  long	  saddr;	/* frame buffer address of source area */
	Register	  long	  daddr;	/* frame buffer address of destination area */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register struct	  iconfig *hwp;		/* pointer to hardware-dependent things */

	cmdreg = Gcaddr();
	hwp = &gt_hw;
	daddr = hwp->fg_usr.cf_corg;
	saddr = (hwp->fg_usr.cf_rorg - sup) * hwp->fg_usr.cf_mwidth + daddr;
	daddr += (hwp->fg_usr.cf_rorg - dup) * hwp->fg_usr.cf_mwidth;
	Accwempty();
	Awtcmd(Wpr(RN_RWP0), cmdreg);
	Awtcmd((daddr >> 12) | DN_BS, cmdreg);
	Awtcmd(Wpr(RN_RWP1), cmdreg);
	Awtcmd(daddr << 4, cmdreg);
	Accwempty();
	if (mask == (col_t )~0) {	/* New cast PM 890914 */
		Awtcmd(Cpy(SSM_ROW, DSD_RD), cmdreg);
	}
	else {
		Awtcmd(Wpr(RN_MASK), cmdreg);
		Awtcmd(mask, cmdreg);
		Awtcmd(Scpy(SSM_ROW, DSD_RD, MM_RPLC), cmdreg);
	}
	Awtcmd(saddr >> 12, cmdreg);
	Awtcmd(saddr << 4, cmdreg);
	Awtcmd(hwp->fg_usr.cf_scsz.s_x / hwp->fg_ppw - 1, cmdreg);
	Awtcmd(-ysiz, cmdreg);

	return;
}	/* end of upscr() */



/*
 * This function scrolls the screen downwards (reverse scroll).
 */

static
downscr(sdown, ddown, ysiz, mask)
int		sdown;		/* lower side of source area */
int		ddown;		/* lower side of destination area */
int		ysiz;		/* y size minus one */
col_t		mask;		/* mask indicating which bitplanes that shall be scrolled */
{
	Register	  long	  saddr;	/* frame buffer address of source area */
	Register	  long	  daddr;	/* frame buffer address of destination area */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register struct	  iconfig *hwp;		/* pointer to hardware-dependent things */

	cmdreg = Gcaddr();
	hwp = &gt_hw;
	daddr = hwp->fg_usr.cf_corg;
	saddr = (hwp->fg_usr.cf_rorg - sdown) * hwp->fg_usr.cf_mwidth + daddr;
	daddr += (hwp->fg_usr.cf_rorg - ddown) * hwp->fg_usr.cf_mwidth;
	Accwempty();
	Awtcmd(Wpr(RN_RWP0), cmdreg);
	Awtcmd((daddr >> 12) | DN_BS, cmdreg);
	Awtcmd(Wpr(RN_RWP1), cmdreg);
	Awtcmd(daddr << 4, cmdreg);
	Accwempty();
	if (mask == (col_t )~0) {	/* New cast PM 890914 */
		Awtcmd(Cpy(SSM_ROW, DSD_RU), cmdreg);
	}
	else {
		Awtcmd(Wpr(RN_MASK), cmdreg);
		Awtcmd(mask, cmdreg);
		Awtcmd(Scpy(SSM_ROW, DSD_RU, MM_RPLC), cmdreg);
	}
	Awtcmd(saddr >> 12, cmdreg);
	Awtcmd(saddr << 4, cmdreg);
	Awtcmd(hwp->fg_usr.cf_scsz.s_x / hwp->fg_ppw - 1, cmdreg);
	Awtcmd(ysiz, cmdreg);

	return;
}	/* end of downscr() */
