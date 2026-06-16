/* ldsphdr.c */

/* 1985-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Display or remove the window header for a window, if there is any.
 * If the border type does not allow a header or the header is too long to fit
 * in the current border, nothing is displayed.
 * The part of the header which is outside the specified limiting area is
 * not drawn (this is used to avoid to redraw things which does not have to
 * be redrawn).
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
v_ldsphdr(wsp, cflag, x1, x2, y1, y2)
Register iwindow *wsp;		/* pointer to internal window status */
int		 cflag;		/* clear header flag (clear if OFF) */
int		 x1;		/* left side of limiting area */
int		 x2;		/* right side of limiting area */
int		 y1;		/* lower side of limiting area */
int		 y2;		/* upper side of limiting area */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  word	  *wp;		/* pointer to symbol bitmap */
	unsigned	  char	  *sp;		/* pointer to header string */
	Register	  symbgen *sgp;		/* pointer to symbol generator header */
	winpart			  *wrp;		/* pointer to window parts */
	word			  *bmbasep;	/* pointer to base of symbol generator bitmap */
	Register	  int	  xsztmp;	/* x size of one part of symbol */
	Register	  int	  ysztmp;	/* y size of one part of symbol */
	Register	  int	  cnt;		/* counter */
	Register	  int	  xsize;	/* x size of symbol */
	Register	  int	  ysize;	/* y size of symbol */
	int			  lefttmp;	/* left side of pattern on screen */
	Register	  int	  downtmp;	/* lower side of pattern on screen */
	int			  left2;	/* left side of current symbol */
	int			  left;		/* left side of header */
	int			  down;		/* lower side of header */
	int			  len;		/* length of header */
	int			  n;		/* window parts counter */

	if (wsp->iw_hdrlen == 0 || (wsp->iw_brdflg & BD_UP) == 0) {
		return;
	}

	/*
	 * There is a window header to display.
	 */
	sgp = (symbgen *)m_find(MR_SGEN, wsp->iw_hdsg);
	len = wsp->iw_hdrlen * sgp->sg_fbs.s_x;
	if (len > wsp->iw_bwsiz.s_x - Gv_hw.fg_2dlbw) {
		return;		/* header too long */
	}

	/*
	 * Prepare to write or remove the header.
	 */
	if ((n = Gv_rcnt[wsp->iw_wn]) <= 0) {
		return;		/* no part of the window is visible */
	}
	left = wsp->iw_anb.r_o.p_x + (wsp->iw_win.r_s.s_x - len) / 2;
	down = wsp->iw_ab.r_c.p_y - (Gv_hw.fg_dinbln - 1) +
	       ((Gv_hw.fg_dinbln - DOUTBLINE - 1) - sgp->sg_fbs.s_y) / 2;
	wrp = Gv_wpp[wsp->iw_wn];

	if (cflag == OFF) {

		/*
		 * Clear the window header.
		 */
		xsztmp = left + len - 1;		/* right side */
		ysztmp = down + sgp->sg_fbs.s_y - 1;	/* upper side */
		do {
			if ((xsize = wrp->wp_b.r_o.p_x) < left) {
				xsize = left;
			}
			if (xsize < x1) {
				xsize = x1;
			}
			if ((ysize = wrp->wp_b.r_o.p_y) < down) {
				ysize = down;
			}
			if (ysize < y1) {
				ysize = y1;
			}
			if ((cnt = wrp->wp_b.r_c.p_x) > xsztmp) {
				cnt = xsztmp;
			}
			if (cnt > x2) {
				cnt = x2;
			}
			if ((downtmp = wrp->wp_b.r_c.p_y) > ysztmp) {
				downtmp = ysztmp;
			}
			if (downtmp > y2) {
				downtmp = y2;
			}
			if (xsize <= cnt && ysize <= downtmp) {
				v_afrct(xsize, cnt, ysize, downtmp, (word)wsp->iw_bcol, ~0);
			}
			wrp++;		/* next window part */
		} while (--n > 0);
	}
	else {

		/*
		 * Display the header.
		 */
		bmbasep = (word *)(sgp + 1) - sgp->sg_mincode * sgp->sg_boxsize;

		/*
		 * Set up the ACRTC.
		 */
		cnt = 0;
		if (wsp->iw_stat & INVHEAD) {
			cnt = 1;	/* invert header */
		}
		if (Gv_wtol[wsp->iw_wn] == 0 && (wsp->iw_stat & INVTOP)) {
			cnt ^= 1;	/* invert top header */
		}
		xsztmp = RN_CL0;	/* background colour */
		ysztmp = RN_CL1;	/* foreground colour */
		if (cnt != 0) {
			xsztmp = RN_CL1;
			ysztmp = RN_CL0;
		}
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wpr(xsztmp), cmdreg);
		AWTCMD(wsp->iw_bcol, cmdreg);
		AWTCMD(Wpr(ysztmp), cmdreg);
		AWTCMD(wsp->iw_fcol, cmdreg);
		AWTCMD(Wpr(RN_PRC1), cmdreg);	/* pattern RAM start */
		AWTCMD(Ptncoord(0, 0), cmdreg);

		/*
		 * Go through all the window parts.
		 */
		do {
			if (wrp->wp_flg & B_UP) {

				/*
				 * The upper part of the border is visible.
				 */
				if ((xsize = wrp->wp_b.r_o.p_x) < x1) {
					xsize = x1;
				}
				if ((ysize = wrp->wp_b.r_o.p_y) < y1) {
					ysize = y1;
				}
				if ((cnt = wrp->wp_b.r_c.p_x) > x2) {
					cnt = x2;
				}
				if ((downtmp = wrp->wp_b.r_c.p_y) > y2) {
					downtmp = y2;
				}
				if (xsize <= cnt && ysize <= downtmp) {

					/*
					 * Set up the clipping area.
					 */
					ACCWEMPTY();
					AWTCMD(Wpr(RN_ADR0), cmdreg);	/* x min */
					AWTCMD(xsize, cmdreg);
					AWTCMD(Wpr(RN_ADR1), cmdreg);	/* y min */
					AWTCMD(ysize, cmdreg);
					AWTCMD(Wpr(RN_ADR2), cmdreg);	/* x max */
					AWTCMD(cnt, cmdreg);
					AWTCMD(Wpr(RN_ADR3), cmdreg);	/* y max */
					AWTCMD(downtmp, cmdreg);

					left2 = left;
					len = wsp->iw_hdrlen;
					sp = &wsp->iw_head[0];
					do {
						if (*sp >= sgp->sg_mincode && *sp <= sgp->sg_maxcode) {
							wp = bmbasep + *sp * sgp->sg_boxsize;
							lefttmp = left2;
							xsize = sgp->sg_fbs.s_x;
							do {
								downtmp = down;
								ysize = sgp->sg_fbs.s_y;
								xsztmp = xsize;
								if (xsztmp > PRAMWIDTH) {
									xsztmp = PRAMWIDTH;
								}
								xsize -= xsztmp;
								do {
									ysztmp = ysize;
									if (ysztmp > PRAMHEIGHT) {
									    ysztmp = PRAMHEIGHT;
									}
									ysize -= ysztmp;
									ACCWEMPTY();
									AWTCMD(Wpr(RN_PRC2), cmdreg);
									AWTCMD(Ptncoord(xsztmp - 1,
									     ysztmp - 1), cmdreg);
									AWTCMD(Wpr(RN_PRC0), cmdreg);
									AWTCMD(Ptncoord(0, 0), cmdreg);
									ACCWEMPTY();
									AWTCMD(Wptn(0), cmdreg);
									AWTCMD(ysztmp, cmdreg);
									cnt = ysztmp;
									do {
									    FACWEMPTY();
									    AWTCMD(*wp++, cmdreg);
									} while (--cnt > 0);
									AWTCMD(Amove(), cmdreg);
									AWTCMD(lefttmp, cmdreg);
									AWTCMD(downtmp, cmdreg);
									AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON,
									     COL_01, OPM_RPL), cmdreg);
									AWTCMD(Ptnsize(xsztmp - 1,
									     ysztmp - 1), cmdreg);
									downtmp += ysztmp;
								} while (ysize > 0);
								lefttmp += xsztmp;
							} while (xsize > 0);
							left2 += sgp->sg_fbs.s_x;
						}

						/*
						 * Next symbol.
						 */
						sp++;
					} while (--len > 0);
				}
			}

			/*
			 * Next window part.
			 */
			wrp++;
		} while (--n > 0);
	}	/* else */

	return;
}	/* end of v_ldsphdr() */
