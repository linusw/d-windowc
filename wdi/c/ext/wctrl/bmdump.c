/* bmdump.c */

/*
 * This function returns the bitmap contents of the specified area for a
 * window or the whole screen.
 */

/*
 * Functions in this file:
 *	v_bmdump()
 *	framedump()
 *	virdump()
 */

/* 1987-08-18, Peter Andersson, Diab Data AB */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	framedump(int, int, int, int, unsigned char *, int);
static	void	virdump(register iwindow *, int, int, int, int, unsigned char *, int);

#else  /* NOT __STDC__ */

static	void	framedump();
static	void	virdump();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_bmdump(wn, xorg, yorg, xsz, ysz, bufp)
int			wn;		/* window number */
int			xorg;		/* origin of area - x coordinate */
int			yorg;		/* origin of area - y coordinate */
int			xsz;		/* width of area */
int			ysz;		/* height of area */
Register unsigned char	*bufp;		/* where to put bitmap contents */
{
	Register unsigned char	  *p;		/* used to clear dump area */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register	  int	  tmp;		/* various uses */
	Register	  int	  left;		/* left side of window part */
	Register	  int	  right;	/* right side of window part */
	Register	  int	  down;		/* lower side of window part */
	Register	  int	  up;		/* upper side of window part */
	int			  x;		/* adjusted origin of area  - x */
	int			  y;		/* adjusted origin of area - y */
	int			  xs;		/* adjusted width of area */
	int			  ys;		/* adjusted height of area */
	int			  allflag;	/* whole area visible flag */

	allflag = YES;

	/*
	 * Adjust the origin and the size.
	 */
	xs = xsz;
	ys = ysz;
	if ((x = xorg) < 0) {
		xs += x;
		x = 0;
		allflag = NO;
	}
	if ((y = yorg) < 0) {
		ys += y;
		y = 0;
		allflag = NO;
	}
	if (wn == MAXWINS) {
		if ((tmp = Gv_hw.fg_usr.cf_scsz.s_x - x) < xs) {
			xs = tmp;
			allflag = NO;
		}
		if ((tmp = Gv_hw.fg_usr.cf_scsz.s_y - y) < ys) {
			ys = tmp;
			allflag = NO;
		}
	}
	else {
		if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
			return(V_NOTOPN);	/* no such window */
		}
		if ((tmp = wsp->iw_vir.r_s.s_x - x) < xs) {
			xs = tmp;
			allflag = NO;
		}
		if ((tmp = wsp->iw_vir.r_s.s_y - y) < ys) {
			ys = tmp;
			allflag = NO;
		}
		if ((wsp->iw_flags & W_SBMAP) == 0) {
			if ((wsp->iw_flags & W_OVRLP) ||
			    wsp->iw_win.r_o.p_x > x || wsp->iw_win.r_o.p_y > y ||
			    wsp->iw_win.r_o.p_x + wsp->iw_win.r_s.s_x < x + xs ||
			    wsp->iw_win.r_o.p_y + wsp->iw_win.r_s.s_y < y + ys) {
			    	allflag = NO;
			}
		}
	}
	if (xs <= 0 || ys <= 0) {
		return(V_ILPARA);
	}

	/*
	 * All pixels which we does not know the value of shall be cleared.
	 * This is a very time consuming solution.
	 */
	if (allflag == NO) {
		tmp = xsz * ysz;
		p = bufp;
		while (--tmp >= 0) {
			*p++ = 0;
		}
	}

	/*
	 * Now we are ready to dump the bitmap.
	 */
#ifdef BLINK
	v_offblnk();
#endif BLINK
	if (wn == MAXWINS) {
		bufp += (y - yorg) * xsz + (x - xorg);
		framedump(x, x + xs - 1, y, y + ys - 1, bufp, xsz);
	}
	else {
		v_mpoff();
		v_invoff();
		v_curoff();
		if (wsp->iw_flags & W_SBMAP) {
			v_bmupd1(wsp);		/* update the bitmap save area */
			bufp += (y - yorg) * xsz + (x - xorg);
			virdump(wsp, x, x + xs - 1, y, y + ys - 1, bufp, xsz);
		}
		else {
			wrp = Gv_wpp[wn];
			tmp = Gv_rcnt[wn];
			while (--tmp >= 0) {
				if (wrp->wp_flg & B_NOTEMPTY) {
					left = x + wsp->iw_vir.r_o.p_x;
					right = left + xs - 1;
					down = y + wsp->iw_vir.r_o.p_y;
					up = down + ys - 1;
					if (left < wrp->wp_nb.r_o.p_x) {
						left = wrp->wp_nb.r_o.p_x;
					}
					if (right > wrp->wp_nb.r_c.p_x) {
						right = wrp->wp_nb.r_c.p_x;
					}
					if (down < wrp->wp_nb.r_o.p_y) {
						down = wrp->wp_nb.r_o.p_y;
					}
					if (up > wrp->wp_nb.r_c.p_y) {
						up = wrp->wp_nb.r_c.p_y;
					}
					if (left <= right && down <= up) {
						p = bufp + (down - yorg - wsp->iw_vir.r_o.p_y) * xsz +
						    (left - xorg - wsp->iw_vir.r_o.p_x);
						framedump(left, right, down, up, p, xsz);
					}
				}
				wrp++;
			}
		}
		v_curon();
		v_iconchk();
		v_mpon();
	}
#ifdef BLINK
	v_onblnk();
#endif BLINK

	return(wn);
}	/* end of v_bmdump() */



/*
 * Function used to read the bitmap from the frame buffer.
 */

static void
framedump(left, right, down, up, bufp, rowinc)
int		left;		/* left side of the area to read */
int		right;		/* right side of the area to read */
int		down;		/* lower side of the area to read */
int		up;		/* upper side of the area to read */
unsigned char	*bufp;		/* where to put bitmap contents */
int		rowinc;		/* amount to increment 'bufp' for each row */
{
	Register	  word	mask;		/* used to mask out significant bits */
	Register	  word	val;		/* frame buffer word */
	Register	  int	pcnt;		/* pixel counter */
	Register	  int	wcnt;		/* word counter */
	Register	  int	wrdprow;	/* number of words / row */
	Register	  int	rows;		/* number of pixel rows */
	int			aleft;		/* left side - word aligned */
	int			aright;		/* right side - word aligned */
	dword			addr;		/* frame buffer address */
	Register unsigned char	*p;		/* pointer into bitmap buffer */
	Register volatile word	*cmdreg;	/* pointer to command register of the ACRTC */

	/*
	 * Compute the left and right coordinates aligned to whole words.
	 */
	aleft = WHOLEWORD(left);
	aright = WHOLEWORD(right) + Gv_hw.fg_ppw - 1;

	rows = up - down;
	wrdprow = (aright - aleft + 1) / Gv_hw.fg_ppw - 1;
	mask = Gv_hw.fg_usr.cf_colrs - 1;	/* used to clear unused bits */

	/*
	 * Set up the Read Write Pointer Register (RWP).
	 */
	addr = (Gv_hw.fg_usr.cf_rorg - down) * Gv_hw.fg_usr.cf_mwidth +
	       Gv_hw.fg_usr.cf_corg + aleft / Gv_hw.fg_ppw;
	cmdreg = GCADDR();
	ACCWEMPTY();
	AWTCMD(Wpr(RN_RWP0), cmdreg);
	AWTCMD((addr >> 12) | DN_BS, cmdreg);
	AWTCMD(Wpr(RN_RWP1), cmdreg);
	AWTCMD(addr << 4, cmdreg);

	/*
	 * Make sure the read FIFO is empty.
	 */
	ACCREMPTY(val);

	/*
	 * Set the DDM bit of the CCR register.
	 */
	ADDRREG(R_CCR);
	val = RDACRTC();
	val |= CCR_DDM;
	WTACRTC(val);
	ADDRREG(R_FE);

	/*
	 * Read the bitmap from the frame buffer.
	 */
	ACCWEMPTY();
	AWTCMD(Drd(), cmdreg);
	AWTCMD(wrdprow, cmdreg);
	AWTCMD(rows, cmdreg);
	WTDMA();
	cmdreg = GDRADDR();

	/*
	 * Now we are ready to read the bitmap from the frame buffer.
	 */
	switch (Gv_hw.fg_ppw) {
	case 16:		/* 16 pixels per word */
		do {
			p = bufp;
			bufp += rowinc;
			wcnt = wrdprow;

			/*
			 * Read some pixels on the left first.
			 */
			val = ARDDMA(cmdreg);
			pcnt = left - aleft;
			val >>= 1 * pcnt;
			pcnt = 16 - pcnt;
			if (aleft + 15 == aright) {
				pcnt -= aright - right;
			}
			do {
				*p++ = val & mask;
				val >>= 1;
			} while (--pcnt > 0);

			/*
			 * Now read the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = ARDDMA(cmdreg);
				pcnt = 16;
				do {
					*p++ = val & mask;
					val >>= 1;
				} while (--pcnt > 0);
			}

			/*
			 * Read the remaining part on the right.
			 */
			if (aleft + 15 < aright) {
				val = ARDDMA(cmdreg);
				pcnt = 16 - (aright - right);
				do {
					*p++ = val & mask;
					val >>= 1;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 8:			/* 8 pixels per word */
		do {
			p = bufp;
			bufp += rowinc;
			wcnt = wrdprow;

			/*
			 * Read some pixels on the left first.
			 */
			val = ARDDMA(cmdreg);
			pcnt = left - aleft;
			val >>= 2 * pcnt;
			pcnt = 8 - pcnt;
			if (aleft + 7 == aright) {
				pcnt -= aright - right;
			}
			do {
				*p++ = val & mask;
				val >>= 2;
			} while (--pcnt > 0);

			/*
			 * Now read the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = ARDDMA(cmdreg);
				pcnt = 8;
				do {
					*p++ = val & mask;
					val >>= 2;
				} while (--pcnt > 0);
			}

			/*
			 * Read the remaining part on the right.
			 */
			if (aleft + 7 < aright) {
				val = ARDDMA(cmdreg);
				pcnt = 8 - (aright - right);
				do {
					*p++ = val & mask;
					val >>= 2;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 4:			/* 4 pixels per word */
		do {
			p = bufp;
			bufp += rowinc;
			wcnt = wrdprow;

			/*
			 * Read some pixels on the left first.
			 */
			val = ARDDMA(cmdreg);
			pcnt = left - aleft;
			val >>= 4 * pcnt;
			pcnt = 4 - pcnt;
			if (aleft + 3 == aright) {
				pcnt -= aright - right;
			}
			do {
				*p++ = val & mask;
				val >>= 4;
			} while (--pcnt > 0);

			/*
			 * Now read the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = ARDDMA(cmdreg);
				pcnt = 4;
				do {
					*p++ = val & mask;
					val >>= 4;
				} while (--pcnt > 0);
			}

			/*
			 * Read the remaining part on the right.
			 */
			if (aleft + 3 < aright) {
				val = ARDDMA(cmdreg);
				pcnt = 4 - (aright - right);
				do {
					*p++ = val & mask;
					val >>= 4;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 2:			/* 2 pixels per word */
		do {
			p = bufp;
			bufp += rowinc;
			wcnt = wrdprow;

			/*
			 * Read some pixels on the left first.
			 */
			val = ARDDMA(cmdreg);
			pcnt = left - aleft;
			val >>= 8 * pcnt;
			pcnt = 2 - pcnt;
			if (aleft + 1 == aright) {
				pcnt -= aright - right;
			}
			do {
				*p++ = val & mask;
				val >>= 8;
			} while (--pcnt > 0);

			/*
			 * Now read the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = ARDDMA(cmdreg);
				*p++ = val & mask;
				*p++ = (val >> 8) & mask;
			}

			/*
			 * Read the remaining part on the right.
			 */
			if (aleft + 1 < aright) {
				val = ARDDMA(cmdreg);
				pcnt = 2 - (aright - right);
				do {
					*p++ = val & mask;
					val >>= 8;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 1:			/* 1 pixel per word */
		do {
			p = bufp;
			bufp += rowinc;
			wcnt = wrdprow;
			do {
				*p++ = ARDDMA(cmdreg) & mask;
			} while (--wcnt >= 0);
		} while (--rows >= 0);
		break;
	}

	/*
	 * Set and clear the ABT flag in the CCR register. Also clear the
	 * DDM flag.
	 */
	ADDRREG(R_CCR);
	val = RDACRTC();
	val |= CCR_ABT;
	WTACRTC(val);
	val &= ~(CCR_ABT | CCR_DDM);
	WTACRTC(val);
	ADDRREG(R_FE);

	return;
}	/* end of framedump() */



/*
 * Function used to read the virtual bitmap.
 */

static void
virdump(wsp, left, right, down, up, bufp, rowinc)
Register iwindow *wsp;		/* pointer to internal window status */
int		 left;		/* left side of the area to read */
int		 right;		/* right side of the area to read */
int		 down;		/* lower side of the area to read */
int		 up;		/* upper side of the area to read */
unsigned char	 *bufp;		/* where to put the bitmap contents */
int		 rowinc;	/* amount to increment 'bufp' for each row */
{
	Register	  word	mask;		/* used to mask out significant bits */
	Register	  word	val;		/* frame buffer word */
	Register	  int	pcnt;		/* pixel counter */
	Register	  int	wcnt;		/* word counter */
	Register	  int	wrdprow;	/* number of words / row */
	Register	  int	rows;		/* number of pixel rows */
	int			aleft;		/* left side - word aligned */
	int			aright;		/* right side - word aligned */
	Register	  word	*sp;		/* pointer into virtual bitmap */
	Register unsigned char	*dp;		/* pointer into bitmap buffer */
	word			*vbmp;		/* pointer to virtual bitmap for area */

	/*
	 * Compute the left and right coordinates aligned to whole words.
	 */
	aleft = WHOLEWORD(left);
	aright = WHOLEWORD(right) + Gv_hw.fg_ppw - 1;

	vbmp = (word *)m_find(MR_BITMAP, wsp->iw_wn) + (wsp->iw_vir.r_s.s_y - 1 - down) *
	       wsp->iw_wordw + aleft / Gv_hw.fg_ppw;
	rows = up - down;
	wrdprow = (aright - aleft + 1) / Gv_hw.fg_ppw - 1;
	mask = Gv_hw.fg_usr.cf_colrs - 1;

	/*
	 * Copy the virtual bitmap into the supplied buffer.
	 */
	switch (Gv_hw.fg_ppw) {
	case 16:		/* 16 pixels per word */
		do {
			dp = bufp;
			bufp += rowinc;
			sp = vbmp;
			vbmp -= wsp->iw_wordw;
			wcnt = wrdprow;

			/*
			 * Copy some pixels on the left first.
			 */
			val = *sp++;
			pcnt = left - aleft;
			val >>= pcnt;
			pcnt = 16 - pcnt;
			if (aleft + 15 == aright) {
				pcnt -= aright - right;
			}
			do {
				*dp++ = val & mask;
				val >>= 1;
			} while (--pcnt > 0);

			/*
			 * Now copy the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = *sp++;
				pcnt = 16;
				do {
					*dp++ = val & mask;
					val >>= 1;
				} while (--pcnt > 0);
			}

			/*
			 * Copy the remaining part on the right.
			 */
			if (aleft + 15 < aright) {
				val = *sp;
				pcnt = 16 - (aright - right);
				do {
					*dp++ = val & mask;
					val >>= 1;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 8:			/* 8 pixels per word */
		do {
			dp = bufp;
			bufp += rowinc;
			sp = vbmp;
			vbmp -= wsp->iw_wordw;
			wcnt = wrdprow;

			/*
			 * Copy some pixels on the left first.
			 */
			val = *sp++;
			pcnt = left - aleft;
			val >>= 2 * pcnt;
			pcnt = 8 - pcnt;
			if (aleft + 7 == aright) {
				pcnt -= aright - right;
			}
			do {
				*dp++ = val & mask;
				val >>= 2;
			} while (--pcnt > 0);

			/*
			 * Now copy the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = *sp++;
				pcnt = 8;
				do {
					*dp++ = val & mask;
					val >>= 2;
				} while (--pcnt > 0);
			}

			/*
			 * Copy the remaining part on the right.
			 */
			if (aleft + 7 < aright) {
				val = *sp;
				pcnt = 8 - (aright - right);
				do {
					*dp++ = val & mask;
					val >>= 2;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 4:			/* 4 pixels per word */
		do {
			dp = bufp;
			bufp += rowinc;
			sp = vbmp;
			vbmp -= wsp->iw_wordw;
			wcnt = wrdprow;

			/*
			 * Copy some pixels on the left first.
			 */
			val = *sp++;
			pcnt = left - aleft;
			val >>= 4 * pcnt;
			pcnt = 4 - pcnt;
			if (aleft + 3 == aright) {
				pcnt -= aright - right;
			}
			do {
				*dp++ = val & mask;
				val >>= 4;
			} while (--pcnt > 0);

			/*
			 * Now copy the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = *sp++;
				pcnt = 4;
				do {
					*dp++ = val & mask;
					val >>= 4;
				} while (--pcnt > 0);
			}

			/*
			 * Copy the remaining part on the right.
			 */
			if (aleft + 3 < aright) {
				val = *sp;
				pcnt = 4 - (aright - right);
				do {
					*dp++ = val & mask;
					val >>= 4;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 2:			/* 2 pixels per word */
		do {
			dp = bufp;
			bufp += rowinc;
			sp = vbmp;
			vbmp -= wsp->iw_wordw;
			wcnt = wrdprow;

			/*
			 * Copy some pixels on the left first.
			 */
			val = *sp++;
			pcnt = left - aleft;
			val >>= 8 * pcnt;
			pcnt = 2 - pcnt;
			if (aleft + 1 == aright) {
				pcnt -= aright - right;
			}
			do {
				*dp++ = val & mask;
				val >>= 8;
			} while (--pcnt > 0);

			/*
			 * Now copy the main part of the pixel row.
			 */
			while (--wcnt > 0) {
				val = *sp++;
				*dp++ = val & mask;
				*dp++ = (val >> 8) & mask;
			}

			/*
			 * Copy the remaining part on the right.
			 */
			if (aleft + 1 < aright) {
				val = *sp;
				pcnt = 2 - (aright - right);
				do {
					*dp++ = val & mask;
					val >>= 8;
				} while (--pcnt > 0);
			}
		} while (--rows >= 0);
		break;
	case 1:			/* 1 pixel per word */
		do {
			dp = bufp;
			bufp += rowinc;
			sp = vbmp;
			vbmp -= wsp->iw_wordw;
			wcnt = wrdprow;
			do {
				*dp++ = *sp++ & mask;
			} while (--wcnt >= 0);
		} while (--rows >= 0);
		break;
	}

	return;
}	/* end of virdump() */
