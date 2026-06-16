/* paint.c */

/* 1986-04-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Paint starting at the specified position.
 * Note that this function has some limitations. Should be improved.
 */

#include	<wdi.h>
#include	<wdidraw.h>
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
v_paint(x, y, edgc, eflg)
Register int	x;	/* x coordinate of starting point */
Register int	y;	/* y coordinate of starting point */
col_t		edgc;	/* edge colour */
int		eflg;	/* edge colour flag */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  n;		/* various uses */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register	  pix_d	  left;		/* left side of allowed painting area */
	Register	  pix_d	  right;		/* right side of allowed painting area */
	Register	  pix_d	  down;		/* lower side of allowed painting area */
	Register	  pix_d	  up;		/* upper side of allowed painting area */
	short			  fullflag;	/* paint FIFO full flag */
	word			  stat;		/* ACRTC status flags */
	Register	  word	  *pfp;		/* pointer to next paint FIFO entry */
	word			  *pflastp;	/* pointer beyond last paint data item in FIFO */
/*****************************/
	static	 volatile int	  delay;
/*****************************/

	wsp = Gv_draw.ds_wsp;

	/*
	 * Find the rectangle which the starting point is inside (if any).
	 */
	wrp = Gv_wpp[wsp->iw_wn];
	n = Gv_rcnt[wsp->iw_wn];
	x += wsp->iw_vir.r_o.p_x;
	y += wsp->iw_vir.r_o.p_y;
	while (--n >= 0) {
		if ((wrp->wp_flg & B_NOTEMPTY) &&
		    (pix_d)x >= wrp->wp_nb.r_o.p_x && (pix_d)x <= wrp->wp_nb.r_c.p_x &&
		    (pix_d)y >= wrp->wp_nb.r_o.p_y && (pix_d)y <= wrp->wp_nb.r_c.p_y) {
			break;
		}
		wrp++;
	}

	if (n >= 0) {

		/*
		 * Just the clipping area part of the rectangle is allowed
		 * to be painted.
		 */
		left = wsp->iw_vir.r_o.p_x + wsp->iw_clar.r_o.p_x;
		if (wrp->wp_nb.r_o.p_x > left) {
			left = wrp->wp_nb.r_o.p_x;
		}
		down = wsp->iw_vir.r_o.p_y + wsp->iw_clar.r_o.p_y;
		if (wrp->wp_nb.r_o.p_y > down) {
			down = wrp->wp_nb.r_o.p_y;
		}
		right = wsp->iw_vir.r_o.p_x + wsp->iw_clar.r_c.p_x;
		if (wrp->wp_nb.r_c.p_x < right) {
			right = wrp->wp_nb.r_c.p_x;
		}
		up = wsp->iw_vir.r_o.p_y + wsp->iw_clar.r_c.p_y;
		if (wrp->wp_nb.r_c.p_y < up) {
			up = wrp->wp_nb.r_c.p_y;
		}

		if (left <= right && down <= up && x >= left && x <= right &&
		    y >= down && y <= up) {

			/*
			 * The area to paint is not zero and the specified
			 * point is inside the area.
			 */
			if (wsp->iw_flags & W_SBMAP) {
				if (wsp->iw_stat & W_OVRLP) {

					/*
					 * Save the contents of the frame
					 * buffer to the virtual bitmap.
					 */
					v_bmupd1(wsp);
				}
				left -= wsp->iw_vir.r_o.p_x;
				down -= wsp->iw_vir.r_o.p_y;
				right -= wsp->iw_vir.r_o.p_x;
				up -= wsp->iw_vir.r_o.p_y;
				if ((wsp->iw_stat & BMNUPD) == 0) {
					wsp->iw_mod.r_o.p_x = left;
					wsp->iw_mod.r_o.p_y = down;
					wsp->iw_mod.r_c.p_x = right;
					wsp->iw_mod.r_c.p_y = up;
					wsp->iw_stat |= BMNUPD;
				}
				else {
					if (left < wsp->iw_mod.r_o.p_x) {
						wsp->iw_mod.r_o.p_x = left;
					}
					if (down < wsp->iw_mod.r_o.p_y) {
						wsp->iw_mod.r_o.p_y = down;
					}
					if (right > wsp->iw_mod.r_c.p_x) {
						wsp->iw_mod.r_c.p_x = right;
					}
					if (up > wsp->iw_mod.r_c.p_y) {
						wsp->iw_mod.r_c.p_y = up;
					}
				}
				left += wsp->iw_vir.r_o.p_x;
				down += wsp->iw_vir.r_o.p_y;
				right += wsp->iw_vir.r_o.p_x;
				up += wsp->iw_vir.r_o.p_y;

				/*
				 * The modified area limits must be on word
				 * boundaries.
				 */
				wsp->iw_mod.r_o.p_x = WHOLEWORD(wsp->iw_mod.r_o.p_x);
				wsp->iw_mod.r_c.p_x = WHOLEWORD(wsp->iw_mod.r_c.p_x) + Gv_hw.fg_ppw - 1;
			}

			/*
			 * Set up parameters.
			 */
			if (eflg == 0) {
				eflg = E_EDG;
			}
			else {
				eflg = E_NEDG;
			}

			if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
				v_drwfix();
			}
			if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
				v_fixcp();
			}

			/*
			 * Set up the ACRTC.
			 */
			cmdreg = GCADDR();
			ACCWEMPTY();
			AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
			AWTCMD(left, cmdreg);
			AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
			AWTCMD(down, cmdreg);
			AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
			AWTCMD(right, cmdreg);
			AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
			AWTCMD(up, cmdreg);
			ACCWEMPTY();
			AWTCMD(Wpr(RN_EDG), cmdreg);		/* edge colour */
			AWTCMD((*Gv_trcol)(edgc), cmdreg);
			FACWEMPTY();
			ACCREMPTY(n);		/* empty the read FIFO */

			/*
			 * Paint overrides the bitplane mask. Use the
			 * unmasked colours.
			 */
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(wsp->iw_cbcol, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(wsp->iw_cfcol, cmdreg);

			/*
			 * This loop paints an area completely.
			 */
			fullflag = NO;
			pfp = &Gv_work.wa_paint[0];
			*pfp = x;
			*(pfp + 1) = y;
			*(pfp + 2) = wsp->iw_prc0;
			pflastp = pfp + 3;
			while (fullflag == NO && pfp != pflastp) {
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(*pfp, cmdreg);
				AWTCMD(*(pfp + 1), cmdreg);
				AWTCMD(Wpr(RN_PRC0), cmdreg);
				AWTCMD(*(pfp + 2), cmdreg);
				AWTCMD(Paint(eflg, AR_DCON), cmdreg);

				do {
/***************************************************************************/
					for (delay = 0 ; delay < 20 ; delay++) ;
/***************************************************************************/
					stat = INW(GSADDR());
					if (stat & SR_RFR) {
						if (fullflag != NO) {
							pflastp = &Gv_work.wa_paint[0];
						}
						*pflastp = RDFIFO();
						*(pflastp + 1) = RDFIFO();
						*(pflastp + 2) = RDFIFO();
						pflastp += 3;
						if (pflastp >= &Gv_work.wa_paint[3*PAINTBSZ]) {
							pflastp = &Gv_work.wa_paint[0];
						}
						if (pflastp == pfp) {
							fullflag = YES;
						}
					}
				} while ((stat & SR_CED) == 0);
				pfp += 3;
				if (pfp >= &Gv_work.wa_paint[3*PAINTBSZ]) {
					pfp = &Gv_work.wa_paint[0];
				}
			}

			/*
			 * Restore the colour registers.
			 */
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(wsp->iw_mcbcol, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(wsp->iw_mcfcol, cmdreg);
		}
	}

	return(DRW_OK);
}	/* end of v_paint() */
