/* winscroll.c */

/*
 * This file contains functions to scroll windows (normal and reverse scroll).
 */

/* 1986-02-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_scroll()
 *	scrsbmap()
 *	scrstext()
 *	scrwin()
 *	upscr()
 *	downscr()
 *	fndlower()
 *	fndupper()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	scrsbmap(register iwindow *, register int, int, register int);
static	void	scrstext(register iwindow *, register int, register int, int);
static	void	scrwin(register iwindow *, int, int, int);
static	void	upscr(register int, int, int, int, int, col_t);
static	void	downscr(register int, int, int, int, int, col_t);
static	int	fndlower(iwindow *, register int, int, int);
static	int	fndupper(iwindow *, register int, int, int);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	scrsbmap();
static	void	scrstext();
static	void	scrwin();
static	void	upscr();
static	void	downscr();
static	int	fndlower();
static	int	fndupper();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Scroll the window, which is set up for drawing, the specified number of
 * pixel lines. If the window is a text window, the upper and lower sides and
 * the amount to scroll is rounded to whole symbol boxes.
 * Reverse scroll is performed if 'step' is negative.
 */

int
v_scroll(down, up, step)
Register int	down;	/* lower pixel row of the area to scroll */
Register int	up;	/* upper pixel row of the area to scroll */
Register int	step;	/* number of pixel rows to scroll */
{
	Register iwindow *wsp;		/* pointer to internal window status */
	Register int	 rheight;	/* height in pixels of one text row */
	Register int	 step1;		/* no. of text rows to scroll */
	Register int	 flag;		/* flag */

	wsp = Gv_draw.ds_wsp;
	if (down < 0) {
		down = 0;
	}
	if (up >= wsp->iw_vir.r_s.s_y) {
		up = wsp->iw_vir.r_s.s_y - 1;
	}

	if (down > up || step == 0) {
		return(DRW_ERR);
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * There is something to scroll.
	 */
	flag = NO;
	if ((step1 = step) < 0) {
		step1 = -step1;
	}
	if (wsp->iw_flags & W_SBMAP) {

		/*
		 * Check if big scroll.
		 */
		if (step1 > up - down) {
			flag = YES;
		}
		else {
			scrsbmap(wsp, down, up, step);
		}
	}
	else if (wsp->iw_flags & W_STEXT) {

		/*
		 * Round to whole text rows.
		 */
		rheight = wsp->iw_scsiz.s_y + 1;
		step1 += (unsigned)rheight / 2;
		step1 /= rheight;
		up = wsp->iw_vir.r_s.s_y - 1 - up;
		up += (unsigned)rheight / 2;
		up /= rheight;
		down = wsp->iw_vir.r_s.s_y - 1 - wsp->iw_scsiz.s_y - down;
		down += (unsigned)rheight / 2;
		down /= rheight;
		if (down >= wsp->iw_tsiz.s_y) {
			down = wsp->iw_tsiz.s_y - 1;
		}
		if (down < up || step1 <= 0) {
			return(DRW_ERR);
		}
		if (step1 > down - up) {
			flag = YES;	/* big scroll */
		}
		if (step < 0) {
			step1 = -step1;
		}
		if (flag == NO) {
			scrstext(wsp, up, down, step1);
		}
		up = wsp->iw_vir.r_s.s_y - 1 - up * rheight;
		down = wsp->iw_vir.r_s.s_y - 1 - down * rheight - wsp->iw_scsiz.s_y;
		step = step1 * rheight;
	}
	else if (step1 > up - down) {
		flag = YES;		/* big scroll */
	}

	/*
	 * Finally scroll the window in the frame buffer, or clear if big
	 * scroll.
	 */
	if (flag == NO) {
		scrwin(wsp, down + wsp->iw_vir.r_o.p_y, up + wsp->iw_vir.r_o.p_y, step);
	}
	else {
		v_clear(0, wsp->iw_vir.r_s.s_x - 1, down, up);
	}

	return(DRW_OK);
}	/* end of v_scroll() */



/*
 * Scroll the saved bitmap for a window the specified number of pixel lines.
 * If 'step' is negative, a reverse scroll is performed.
 */

static void
scrsbmap(wsp, down, up, step)
Register iwindow *wsp;		/* pointer to internal window status */
Register int	 down;		/* lower side of area to scroll */
int		 up;		/* upper side of area to scroll */
Register int	 step;		/* number of pixel rows to scroll */
{
#ifndef ASM
	Register word	*srcp;	/* source pointer */
#endif  NOT ASM
	Register word	*dstp;	/* destination pointer */
	Register word	*wp;	/* pointer to saved bitmap */
#ifndef ASM
	Register int	size;	/* size */
	Register word	bcolw;	/* background colour to fill with */
	Register word	nmask;	/* bitplane mask (non-inverted) */
	Register word	imask;	/* bitplane mask (inverted) */
#endif  NOT ASM

	/*
	 * First copy the work area to the virtual bitmap if necessary.
	 */
	if (Gv_bmu.bm_wn == wsp->iw_wn) {
		v_bmuwa();
		Gv_bmu.bm_wn = NOTSETUP;
	}

	if ((wsp->iw_flags & W_OVRLP) == 0 && wsp->iw_win.r_s.s_x == wsp->iw_vir.r_s.s_x &&
	    wsp->iw_win.r_o.p_y <= down && wsp->iw_win.r_o.p_y + wsp->iw_win.r_s.s_y - 1 >= up) {

		/*
		 * We just have to scroll the contents in the frame buffer.
		 * The virtual bitmap can be updated later (when the window
		 * is changed).
		 */
		wsp->iw_mod.r_o.p_x = 0;
		wsp->iw_mod.r_c.p_x = WHOLEWORD(wsp->iw_vir.r_s.s_x - 1) + Gv_hw.fg_ppw - 1;
		if ((wsp->iw_stat & BMNUPD) == 0) {
			wsp->iw_mod.r_o.p_y = down;
			wsp->iw_mod.r_c.p_y = up;
			wsp->iw_stat |= BMNUPD;
		}
		else {
			if (wsp->iw_mod.r_o.p_y > down) {
				wsp->iw_mod.r_o.p_y = down;
			}
			if (wsp->iw_mod.r_c.p_y < up) {
				wsp->iw_mod.r_c.p_y = up;
			}
		}
	}
	else {

		/*
		 * First update the virtual bitmap using the contents of the
		 * frame buffer.
		 */
		v_bmupd1(wsp);

		wp = (word *)m_find(MR_BITMAP, wsp->iw_wn);
#ifndef ASM
		nmask = (word)wsp->iw_bmask;
		imask = (word)wsp->iw_ibmask;
#endif  ASM
		if (step > 0) {

			/*
			 * Normal scroll.
			 */
			dstp = wp + (wsp->iw_vir.r_s.s_y - 1 - up) * wsp->iw_wordw;
			if (up - down < step) {
				step = up - down + 1;
			}
			else {
#ifdef ASM
				v_cpinc(dstp + step * wsp->iw_wordw, dstp,
					(long)((up - down + 1 - step) * wsp->iw_wordw), (word)wsp->iw_bmask);
				dstp = wp + (wsp->iw_vir.r_s.s_y - down - step) * wsp->iw_wordw;
#else  NOT ASM
				srcp = dstp + step * wsp->iw_wordw;
				size = (up - down + 1 - step) * wsp->iw_wordw;
				if (imask == 0) {
					do {
						*dstp++ = *srcp++;
					} while (--size > 0);
				}
				else {
					do {
						*dstp &= imask;
						*dstp++ |= *srcp++ & nmask;
					} while (--size > 0);
				}
#endif ASM
			}
		}
		else {

			/*
			 * Reverse scroll.
			 */
			step = -step;
			dstp = wp + (wsp->iw_vir.r_s.s_y - down) * wsp->iw_wordw;
			if (up - down < step) {
				step = up - down + 1;
			}
			else {
#ifdef ASM
				v_cpdec(dstp - step * wsp->iw_wordw, dstp,
					(long)((up - down + 1 - step) * wsp->iw_wordw), (word)wsp->iw_bmask);
				dstp = wp + (wsp->iw_vir.r_s.s_y - 1 - up) * wsp->iw_wordw;
#else  NOT ASM
				srcp = dstp - step * wsp->iw_wordw;
				size = (up - down + 1 - step) * wsp->iw_wordw;
				if (imask == 0) {
					do {
						*--dstp = *--srcp;
					} while (--size > 0);
				}
				else {
					do {
						*--dstp &= imask;
						*dstp |= *--srcp & nmask;
					} while (--size > 0);
				}
#endif ASM
			}
#ifndef ASM
			dstp -= step * wsp->iw_wordw;
#endif  NOT ASM
		}

		/*
		 * Now clear the bottom or upper part using the current
		 * background colour for the window.
		 */
#ifdef ASM
		v_memfill(dstp, (long)(step * wsp->iw_wordw), (word)wsp->iw_mcbcol, (word)wsp->iw_bmask);
#else  NOT ASM
		step *= wsp->iw_wordw;
		bcolw = wsp->iw_mcbcol;
		if (imask == 0) {
			do {
				*dstp++ = bcolw;
			} while (--step > 0);
		}
		else {
			do {
				*dstp &= imask;
				*dstp++ |= bcolw;
			} while (--size > 0);
		}
#endif ASM
	}

	return;
}	/* end of scrsbmap() */



/*
 * This function scrolls the text contents of a window the specified number
 * of lines. If 'step' is negative a reverse scroll is performed.
 */

static void
scrstext(wsp, up, down, step)
Register iwindow *wsp;	/* pointer to internal window status */
Register int	 up;	/* uppermost text row to scroll (less than or equal to 'down') */
Register int	 down;	/* lowermost text row to scroll */
Register int	 step;	/* number of text rows to scroll */
{
	Register	int	*ip1;	/* used to scroll lines */
	Register struct	txtsav	*sp;	/* used to fill lines with spaces */
	Register	int	*ip;	/* pointer to index array for text rows */
	Register	int	cnt;	/* counter */
	Register	int	sindex;	/* index save */

	ip = (int *)m_find(MR_SAVTXT, wsp->iw_wn);
	if (step > 0) {

		/*
		 * Normal scroll.
		 */
		do {
			ip1 = ip + up;
			sindex = *ip1;
			cnt = down - up;
			while (--cnt >= 0) {
				*ip1 = *(ip1 + 1);
				ip1++;
			}
			*ip1 = sindex;
			sp = (struct txtsav *)((char *)ip + sindex);
			cnt = wsp->iw_tsiz.s_x;
			do {
				sp->ts_code = ' ';
				sp->ts_attr = 0;
				sp->ts_bcol = wsp->iw_cbcol;
				(sp++)->ts_fcol = wsp->iw_cfcol;
			} while (--cnt > 0);
		} while (--step > 0);
	}
	else {

		/*
		 * Reverse scroll.
		 */
		step = -step;
		do {
			ip1 = ip + down;
			sindex = *ip1;
			cnt = down - up;
			while (--cnt >= 0) {
				*ip1 = *(ip1 - 1);
				ip1--;
			}
			*ip1 = sindex;
			sp = (struct txtsav *)((char *)ip + sindex);
			cnt = wsp->iw_tsiz.s_x;
			do {
				sp->ts_code = ' ';
				sp->ts_attr = 0;
				sp->ts_bcol = wsp->iw_cbcol;
				(sp++)->ts_fcol = wsp->iw_cfcol;
			} while (--cnt > 0);
		} while (--step > 0);
	}

	return;
}	/* end of scrstext() */



/*
 * Scroll a window on the screen. If the text contents or the bitmap is saved
 * for the window, this must already have been scrolled.
 * If 'step' is positive a normal scroll is performed. Otherwise a reverse
 * scroll.
 */

static void
scrwin(wsp, down, up, step)
Register iwindow *wsp;	/* pointer to internal window status */
int		 down;	/* lower side of area to scroll */
int		 up;	/* upper side of area to scroll */
int		 step;	/* number of pixel rows to scroll (negative gives reverse scroll) */
{
	Register int	 n1;	/* window part count */
	int		 n;	/* window part count */
	Register winpart *wrp2;	/* pointer to next window part to scroll */
	Register winpart *wrp1;	/* pointer to window parts */
	Register winpart *wrp;	/* pointer to window parts */
	Register int	 left;	/* left side of part of window part to scroll (absolute coord.) */
	Register int	 right;	/* right side of part of window part to scroll */
	Register int	 down1;	/* lower side of part of window part to scroll */
	Register int	 up1;	/* upper side of part of window part to scroll */
	Register int	 step1;	/* amount missing of the area to copy */
	winpart		 fpart;	/* used to rewrite areas where source is missing */

	n1 = n = Gv_rcnt[wsp->iw_wn];
	wrp1 = wrp = Gv_wpp[wsp->iw_wn];

	/*
	 * Clear all flags saying that the window part has been scrolled.
	 */
	while (--n1 >= 0) {
		(wrp1++)->wp_flg &= ~B_SCROLL;
	}

	if (step > 0) {

		/*
		 * Normal scroll. Scroll the window parts one by one.
		 */
		for ( ; ; ) {

			/*
			 * Find the next window part to scroll.
			 */
			left = -1;
			wrp1 = wrp;
			n1 = n;
			wrp2 = NULL;
			while (--n1 >= 0) {
				if ((wrp1->wp_flg & B_NOTEMPTY) && (wrp1->wp_flg & B_SCROLL) == 0 &&
				    wrp1->wp_nb.r_o.p_y > left) {
					left = wrp1->wp_nb.r_o.p_y;
					wrp2 = wrp1;
				}
				wrp1++;
			}
			if (wrp2 == NULL) {
				break;	/* all window parts have been scrolled */
			}
			wrp2->wp_flg |= B_SCROLL;

			/*
			 * Limit the upper and lower sides to the scroll area.
			 */
			up1 = wrp2->wp_nb.r_c.p_y;
			if (up1 > up) {
				up1 = up;
			}
			down1 = wrp2->wp_nb.r_o.p_y;
			if (down1 <= down) {
				if (up1 - step >= down) {

					/*
					 * Scroll this part.
					 */
					upscr(wrp2->wp_nb.r_o.p_x, up1 - step, up1,
					      wrp2->wp_nb.r_c.p_x - wrp2->wp_nb.r_o.p_x,
					      up1 - down - step, wsp->iw_bmask);
				}
			}
			else if (up1 >= down1) {

				/*
				 * Those areas of the window part where enough
				 * of the area below is visible can be scrolled
				 * directly in the frame buffer.
				 * For the other areas the lower part is
				 * rewritten using the saved contents of the
				 * window.
				 */
				step1 = step;			/* compute number of missing */
				if (down1 < down + step) {	/* pixel lines */
					step1 = down1 - down;
				}
				left = wrp2->wp_nb.r_o.p_x;
				while (left <= wrp2->wp_nb.r_c.p_x) {
					if ((right = fndlower(wsp, down1, left, step1)) >= 0) {
						if (right > wrp2->wp_nb.r_c.p_x) {
							right = wrp2->wp_nb.r_c.p_x;
						}

						/*
						 * This part can be scrolled
						 * completely by using the
						 * contents of the frame
						 * buffer.
						 */
						upscr(left, up1 - step, up1, right - left,
						      up1 - step - (down1 - step1), wsp->iw_bmask);
					}
					else {

						/*
						 * The upper part of this
						 * window part can be scrolled.
						 * The lower part must be
						 * filled using the saved
						 * contents of the window.
						 */
						right = -right;
						if (right > wrp2->wp_nb.r_c.p_x) {
							right = wrp2->wp_nb.r_c.p_x;
						}
						if (up1 - down1 >= step) {

							/*
							 * The area to scroll
							 * is non-empty.
							 */
							upscr(left, up1 - step, up1,
							      right - left, up1 - down1 - step,
							      wsp->iw_bmask);
						}

						/*
						 * Rewrite the remaining part
						 * using the saved contents of
						 * the window.
						 */
						fpart.wp_flg = B_NOTEMPTY;
						fpart.wp_nb.r_o.p_x = left;
						fpart.wp_nb.r_c.p_x = right;
						if (down1 >= down + step) {
							fpart.wp_nb.r_o.p_y = down1;
						}
						else {
							fpart.wp_nb.r_o.p_y = down + step;
						}
						fpart.wp_nb.r_c.p_y = down1 + step - 1;
						if (fpart.wp_nb.r_c.p_y > up1) {
							fpart.wp_nb.r_c.p_y = up1;
						}
						if (fpart.wp_nb.r_c.p_y >= fpart.wp_nb.r_o.p_y) {
							if (wsp->iw_flags & W_SBMAP) {
								v_rewrit(wsp, &fpart);
							}
							else if (wsp->iw_flags & W_STEXT) {
								v_trewrit(wsp, &fpart);
							}
						}
					}

					/*
					 * Update left side.
					 */
					left = right + 1;
				}
			}
		}	/* for ( ; ; ) */

		/*
		 * Clear the bottom part of the scroll area.
		 */
		v_clrwin(wsp, wsp->iw_anb.r_o.p_x, wsp->iw_anb.r_c.p_x, down,
			 down + step - 1, wsp->iw_bmask);
	}
	else {

		/*
		 * Reverse scroll. Scroll the window parts one by one.
		 */
		step = -step;
		for ( ; ; ) {

			/*
			 * Find the next window part to scroll.
			 */
			left = wsp->iw_anb.r_c.p_y + 1;
			wrp1 = wrp;
			n1 = n;
			wrp2 = NULL;
			while (--n1 >= 0) {
				if ((wrp1->wp_flg & B_NOTEMPTY) && (wrp1->wp_flg & B_SCROLL) == 0 &&
				    wrp1->wp_nb.r_c.p_y < left) {
					left = wrp1->wp_nb.r_c.p_y;
					wrp2 = wrp1;
				}
				wrp1++;
			}
			if (wrp2 == NULL) {
				break;	/* all window parts have been scrolled */
			}
			wrp2->wp_flg |= B_SCROLL;

			/*
			 * Limit the upper and lower sides to the scroll area.
			 */
			down1 = wrp2->wp_nb.r_o.p_y;
			if (down1 < down) {
				down1 = down;
			}
			up1 = wrp2->wp_nb.r_c.p_y;
			if (up1 >= up) {
				if (up - step >= down1) {

					/*
					 * Scroll this part.
					 */
					downscr(wrp2->wp_nb.r_o.p_x, down1 + step, down1,
						wrp2->wp_nb.r_c.p_x - wrp2->wp_nb.r_o.p_x,
						up - down1 - step, wsp->iw_bmask);
				}
			}
			else if (down1 <= up1) {

				/*
				 * Those areas of the window part where enough
				 * of the area above is visible can be scrolled
				 * directly in the frame buffer.
				 * For the other areas the upper part is
				 * rewritten using the saved contents of the
				 * window.
				 */
				step1 = step;			/* compute number of missing */
				if (up1 > up - step) {		/* pixel lines */
					step1 = up - up1;
				}
				left = wrp2->wp_nb.r_o.p_x;
				while (left <= wrp2->wp_nb.r_c.p_x) {
					if ((right = fndupper(wsp, up1, left, step1)) >= 0) {
						if (right > wrp2->wp_nb.r_c.p_x) {
							right = wrp2->wp_nb.r_c.p_x;
						}

						/*
						 * This part can be scrolled
						 * completely by using the
						 * contents of the frame
						 * buffer.
						 */
						downscr(left, down1 + step, down1, right - left,
							up1 + step1 - (down1 + step), wsp->iw_bmask);
					}
					else {

						/*
						 * The lower part of this
						 * window part can be scrolled.
						 * The upper part must be
						 * filled using the saved
						 * contents of the window.
						 */
						right = -right;
						if (right > wrp2->wp_nb.r_c.p_x) {
							right = wrp2->wp_nb.r_c.p_x;
						}
						if (up1 - down1 >= step) {

							/*
							 * The area to scroll
							 * is non-empty.
							 */
							downscr(left, down1 + step, down1,
								right - left, up1 - down1 - step,
								wsp->iw_bmask);
						}

						/*
						 * Rewrite the remaining part
						 * using the saved contents of
						 * the window.
						 */
						fpart.wp_flg = B_NOTEMPTY;
						fpart.wp_nb.r_o.p_x = left;
						fpart.wp_nb.r_c.p_x = right;
						fpart.wp_nb.r_o.p_y = up1 - step + 1;
						if (fpart.wp_nb.r_o.p_y < down1) {
							fpart.wp_nb.r_o.p_y = down1;
						}
						if (up1 <= up - step) {
							fpart.wp_nb.r_c.p_y = up1;
						}
						else {
							fpart.wp_nb.r_c.p_y = up - step;
						}
						if (fpart.wp_nb.r_c.p_y >= fpart.wp_nb.r_o.p_y) {
							if (wsp->iw_flags & W_SBMAP) {
								v_rewrit(wsp, &fpart);
							}
							else if (wsp->iw_flags & W_STEXT) {
								v_trewrit(wsp, &fpart);
							}
						}
					}

					/*
					 * Update left side.
					 */
					left = right + 1;
				}
			}
		}	/* for ( ; ; ) */

		/*
		 * Clear the upper part of the scroll area.
		 */
		v_clrwin(wsp, wsp->iw_anb.r_o.p_x, wsp->iw_anb.r_c.p_x, up - step + 1, up, wsp->iw_bmask);
	}

	/*
	 * Colours and pattern are not set up.
	 */
	Gv_draw.ds_flags &= ~DS_CPTN;

	return;
}	/* end of scrwin() */



/*
 * This function scrolls a rectangle in the frame buffer upwards (normal
 * scroll).
 */

static void
upscr(left, sup, dup, xsiz, ysiz, mask)
Register int	left;		/* left side of area to scroll */
int		sup;		/* upper side of source area */
int		dup;		/* upper side of destination area */
int		xsiz;		/* x size minus one */
int		ysiz;		/* y size minus one */
col_t		mask;		/* mask indicating which bitplanes that shall be scrolled */
{
	Register	  long	saddr;		/* frame buffer address of source area */
	Register	  long	daddr;		/* frame buffer address of destination area */
	Register	  int	right;		/* right side of area */
	Register	  int	aleft;		/* left side (aligned) */
	Register	  int	aright;		/* right side (aligned) */
	int			tmp;		/* temporary */
	col_t			tmpmask;	/* temporary mask */
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */

	/*
	 * Compute left and right word aligned sides.
	 */
	aleft = WHOLEWORD(left + Gv_hw.fg_ppw - 1);
	right = left + xsiz;
	aright = WHOLEWORD(right + 1) - 1;
	cmdreg = GCADDR();

	if (aleft > aright) {
		aright = left - 1;
	}
	else {

		/*
		 * Copy the big part.
		 */
		daddr = Gv_hw.fg_usr.cf_corg + aleft / Gv_hw.fg_ppw;
		saddr = (Gv_hw.fg_usr.cf_rorg - sup) * Gv_hw.fg_usr.cf_mwidth + daddr;
		daddr += (Gv_hw.fg_usr.cf_rorg - dup) * Gv_hw.fg_usr.cf_mwidth;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((daddr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(daddr << 4, cmdreg);
		ACCWEMPTY();
		if (mask == (col_t )~0) {	/* New cast pm 890914 */
			AWTCMD(Cpy(SSM_ROW, DSD_RD), cmdreg);
		}
		else {
			AWTCMD(Wpr(RN_MASK), cmdreg);
			AWTCMD(mask, cmdreg);
			AWTCMD(Scpy(SSM_ROW, DSD_RD, MM_RPLC), cmdreg);
		}
		AWTCMD(saddr >> 12, cmdreg);
		AWTCMD(saddr << 4, cmdreg);
		AWTCMD((aright + 1 - aleft) / Gv_hw.fg_ppw - 1, cmdreg);
		AWTCMD(-ysiz, cmdreg);

		/*
		 * Copy the remaining pixels on the left side. The pixels not
		 * to be copied are excluded using the MASK register.
		 */
		if (aleft != left) {
			daddr--;
			saddr--;
			tmpmask = mask;
			if ((tmp = left - WHOLEWORD(left)) > 0) {
				tmpmask &= ~((1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1);
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_RWP0), cmdreg);
			AWTCMD((daddr >> 12) | DN_BS, cmdreg);
			AWTCMD(Wpr(RN_RWP1), cmdreg);
			AWTCMD(daddr << 4, cmdreg);
			AWTCMD(Wpr(RN_MASK), cmdreg);
			AWTCMD(tmpmask, cmdreg);
			ACCWEMPTY();
			AWTCMD(Scpy(SSM_ROW, DSD_RD, MM_RPLC), cmdreg);
			AWTCMD(saddr >> 12, cmdreg);
			AWTCMD(saddr << 4, cmdreg);
			AWTCMD(0, cmdreg);
			AWTCMD(-ysiz, cmdreg);
		}
	}

	/*
	 * Copy the remaining pixels on the right side. The pixels not to be
	 * copied are excluded using the MASK register.
	 */
	if (aright != right) {
		aright++;
		daddr = Gv_hw.fg_usr.cf_corg + aright / Gv_hw.fg_ppw;
		saddr = (Gv_hw.fg_usr.cf_rorg - sup) * Gv_hw.fg_usr.cf_mwidth + daddr;
		daddr += (Gv_hw.fg_usr.cf_rorg - dup) * Gv_hw.fg_usr.cf_mwidth;
		if ((tmp = aright - WHOLEWORD(aright)) > 0) {
			mask &= ~((1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1);
		}
		if ((tmp = right + 1 - WHOLEWORD(right + 1)) > 0) {
			mask &= (1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1;
		}
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((daddr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(daddr << 4, cmdreg);
		AWTCMD(Wpr(RN_MASK), cmdreg);
		AWTCMD(mask, cmdreg);
		ACCWEMPTY()
		AWTCMD(Scpy(SSM_ROW, DSD_RD, MM_RPLC), cmdreg);
		AWTCMD(saddr >> 12, cmdreg);
		AWTCMD(saddr << 4, cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(-ysiz, cmdreg);
	}

	return;
}	/* end of upscr() */



/*
 * This function scrolls a rectangle in the frame buffer downwards (reverse
 * scroll).
 */

static void
downscr(left, sdown, ddown, xsiz, ysiz, mask)
Register int	left;		/* left side of area to scroll */
int		sdown;		/* lower side of source area */
int		ddown;		/* lower side of destination area */
int		xsiz;		/* x size minus one */
int		ysiz;		/* y size minus one */
col_t		mask;		/* mask indicating which bitplanes that shall be scrolled */
{
	Register	  long	saddr;		/* frame buffer address of source area */
	Register	  long	daddr;		/* frame buffer address of destination area */
	Register	  int	right;		/* right side of area */
	Register	  int	aleft;		/* left side (aligned) */
	Register	  int	aright;		/* right side (aligned) */
	int			tmp;		/* temporary */
	col_t			tmpmask;	/* temporary mask */
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */

	/*
	 * Compute left and right word aligned sides.
	 */
	aleft = WHOLEWORD(left + Gv_hw.fg_ppw - 1);
	right = left + xsiz;
	aright = WHOLEWORD(right + 1) - 1;
	cmdreg = GCADDR();

	if (aleft > aright) {
		aright = left - 1;
	}
	else {

		/*
		 * Copy the big part.
		 */
		daddr = Gv_hw.fg_usr.cf_corg + aleft / Gv_hw.fg_ppw;
		saddr = (Gv_hw.fg_usr.cf_rorg - sdown) * Gv_hw.fg_usr.cf_mwidth + daddr;
		daddr += (Gv_hw.fg_usr.cf_rorg - ddown) * Gv_hw.fg_usr.cf_mwidth;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((daddr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(daddr << 4, cmdreg);
		ACCWEMPTY();
		if (mask == (col_t )~0) {	/* New cast pm 890914 */
			AWTCMD(Cpy(SSM_ROW, DSD_RU), cmdreg);
		}
		else {
			AWTCMD(Wpr(RN_MASK), cmdreg);
			AWTCMD(mask, cmdreg);
			AWTCMD(Scpy(SSM_ROW, DSD_RU, MM_RPLC), cmdreg);
		}
		AWTCMD(saddr >> 12, cmdreg);
		AWTCMD(saddr << 4, cmdreg);
		AWTCMD((aright + 1 - aleft) / Gv_hw.fg_ppw - 1, cmdreg);
		AWTCMD(ysiz, cmdreg);

		/*
		 * Copy the remaining pixels on the left side. The pixels not
		 * to be copied are excluded using the MASK register.
		 */
		if (aleft != left) {
			daddr--;
			saddr--;
			tmpmask = mask;
			if ((tmp = left - WHOLEWORD(left)) > 0) {
				tmpmask &= ~((1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1);
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_RWP0), cmdreg);
			AWTCMD((daddr >> 12) | DN_BS, cmdreg);
			AWTCMD(Wpr(RN_RWP1), cmdreg);
			AWTCMD(daddr << 4, cmdreg);
			AWTCMD(Wpr(RN_MASK), cmdreg);
			AWTCMD(tmpmask, cmdreg);
			ACCWEMPTY();
			AWTCMD(Scpy(SSM_ROW, DSD_RU, MM_RPLC), cmdreg);
			AWTCMD(saddr >> 12, cmdreg);
			AWTCMD(saddr << 4, cmdreg);
			AWTCMD(0, cmdreg);
			AWTCMD(ysiz, cmdreg);
		}
	}

	/*
	 * Copy the remaining pixels on the right side. The pixels not to be
	 * copied are excluded using the MASK register.
	 */
	if (aright != right) {
		aright++;
		daddr = Gv_hw.fg_usr.cf_corg + aright / Gv_hw.fg_ppw;
		saddr = (Gv_hw.fg_usr.cf_rorg - sdown) * Gv_hw.fg_usr.cf_mwidth + daddr;
		daddr += (Gv_hw.fg_usr.cf_rorg - ddown) * Gv_hw.fg_usr.cf_mwidth;
		if ((tmp = aright - WHOLEWORD(aright)) > 0) {
			mask &= ~((1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1);
		}
		if ((tmp = right + 1 - WHOLEWORD(right + 1)) > 0) {
			mask &= (1 << (tmp * Gv_hw.fg_usr.cf_bppix)) - 1;
		}
		ACCWEMPTY();
		AWTCMD(Wpr(RN_RWP0), cmdreg);
		AWTCMD((daddr >> 12) | DN_BS, cmdreg);
		AWTCMD(Wpr(RN_RWP1), cmdreg);
		AWTCMD(daddr << 4, cmdreg);
		AWTCMD(Wpr(RN_MASK), cmdreg);
		AWTCMD(mask, cmdreg);
		ACCWEMPTY();
		AWTCMD(Scpy(SSM_ROW, DSD_RU, MM_RPLC), cmdreg);
		AWTCMD(saddr >> 12, cmdreg);
		AWTCMD(saddr << 4, cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(ysiz, cmdreg);
	}

	return;
}	/* end of downscr() */



/*
 * This function is used when scroll normal to try to find a part below a
 * rectangle which can be used when doing a copy in the window.
 * A positive value is returned if such a part exist and the value indicates
 * the right side of that part.
 * A negative value is returned if no such part exist and the absolute value
 * indicates the right side of the area where no such part exist.
 */

static int
fndlower(wsp, down, left, step)
iwindow		*wsp;		/* pointer to internal window status */
Register int	down;		/* lower side of rectangle */
int		left;		/* left side of area to find rightmost side of */
int		step;		/* number of pixels to scroll */
{
	Register int	 n1;		/* rectangle count */
	Register int	 n;		/* rectangle count */
	Register int	 endvis;	/* end of area where a part below exist */
	Register int	 startvis;	/* end of area where no such part exist */
	Register winpart *wrp1;		/* pointer to window parts */
	Register winpart *wrp;		/* pointer to window parts */

	endvis = left;
	startvis = wsp->iw_anb.r_c.p_x;
	n1 = wsp->iw_wn;
	wrp1 = wrp = Gv_wpp[n1];
	n1 = n = Gv_rcnt[n1];

	while (--n1 >= 0) {
		if ((wrp1->wp_flg & B_NOTEMPTY) && down - 1 == wrp1->wp_nb.r_c.p_y) {
			if (down - step >= wrp1->wp_nb.r_o.p_y &&
			    endvis >= wrp1->wp_nb.r_o.p_x && endvis <= wrp1->wp_nb.r_c.p_x) {

				/*
				 * Found a part below.
				 */
				endvis = wrp1->wp_nb.r_c.p_x + 1;
				wrp1 = wrp;
				n1 = n;
				continue;	/* try to find more */
			}
			if (endvis < wrp1->wp_nb.r_o.p_x && startvis >= wrp1->wp_nb.r_o.p_x) {

				/*
				 * Make the area where no part below exist
				 * smaller.
				 */
				startvis = wrp1->wp_nb.r_o.p_x - 1;
				wrp1 = wrp;
				n1 = n;
				continue;
			}
		}

		/*
		 * Next window part.
		 */
		wrp1++;
	}

	if (endvis > left) {
		return(endvis - 1);
	}
	return(-startvis);
}	/* end of fndlower() */



/*
 * This function is used when scroll reverse to try to find a part above a
 * rectangle which can be used when doing a copy in the window.
 * A positive value is returned if such a part exist and the value indicates
 * the right side of that part.
 * A negative value is returned if no such part exist and the absolute value
 * indicates the right side of the area where no such part exist.
 */

static int
fndupper(wsp, up, left, step)
iwindow		*wsp;		/* pointer to internal window status */
Register int	up;		/* upper side of rectangle */
int		left;		/* left side of area to find rightmost side of */
int		step;		/* number of pixels to scroll */
{
	Register int	 n1;		/* rectangle count */
	Register int	 n;		/* rectangle count */
	Register int	 endvis;	/* end of area where a part above exist */
	Register int	 startvis;	/* end of area where no such part exist */
	Register winpart *wrp1;		/* pointer to window parts */
	Register winpart *wrp;		/* pointer to window parts */

	endvis = left;
	startvis = wsp->iw_anb.r_c.p_x;
	n1 = wsp->iw_wn;
	wrp1 = wrp = Gv_wpp[n1];
	n1 = n = Gv_rcnt[n1];

	while (--n1 >= 0) {
		if ((wrp1->wp_flg & B_NOTEMPTY) && up + 1 == wrp1->wp_nb.r_o.p_y) {
			if (up + step <= wrp1->wp_nb.r_c.p_y &&
			    endvis >= wrp1->wp_nb.r_o.p_x && endvis <= wrp1->wp_nb.r_c.p_x) {

				/*
				 * Found a part above.
				 */
				endvis = wrp1->wp_nb.r_c.p_x + 1;
				wrp1 = wrp;
				n1 = n;
				continue;	/* try to find more */
			}
			if (endvis < wrp1->wp_nb.r_o.p_x && startvis >= wrp1->wp_nb.r_o.p_x) {

				/*
				 * Make the area where no part above exist
				 * smaller.
				 */
				startvis = wrp1->wp_nb.r_o.p_x - 1;
				wrp1 = wrp;
				n1 = n;
				continue;
			}
		}

		/*
		 * Next window part.
		 */
		wrp1++;
	}

	if (endvis > left) {
		return(endvis - 1);
	}
	return(-startvis);
}	/* end of fndupper() */
