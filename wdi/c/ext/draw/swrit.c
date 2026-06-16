/* swrit.c */

/*
 * Write a string of symbols into the window currently drawn in.
 */

/* 1985-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_swrit()
 *	smallsg()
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
static	void	smallsg(unsigned char *, int);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	smallsg();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_swrit(sp, len)
unsigned char	*sp;	/* pointer to symbols to write */
int		len;	/* length of string of symbols */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  word	  *wp;		/* pointer into symbol bitmap */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  symbgen *sgp;		/* pointer to symbol generator */
	word			  *bmbasep;	/* base pointer to symbol bitmaps */
	unsigned	  char	  *tmpsp;	/* temporary pointer to symbols */
	struct		  txtsav  *savsp;	/* used to save text contents */
	Register	  int	  lefttmp;	/* left side of pattern on screen */
	Register	  int	  downtmp;	/* lower side of pattern on screen */
	Register	  int	  xsztmp;	/* x size of one part of symbol */
	Register	  int	  ysztmp;	/* y size of one part of symbol */
	Register	  int	  xsize;	/* x size of symbol */
	Register	  int	  ysize;	/* y size of symbol */
	int			  tmplen;	/* temporary symbol string length */
	int			  cnt;		/* counter */
	int			  left;		/* left side of symbol */
	int			  down;		/* lower side of symbol */
	int			  xscur;	/* x coord. of new symbol cursor position */
	int			  yscur;	/* y coord. of new symbol cursor position */
	word			  ptncmd;	/* PTN command code */

	wsp = Gv_draw.ds_wsp;
	sgp = Gv_draw.ds_sgp;

	/*
	 * Count the displayable symbols in the string and also save the text
	 * contents if it is a text window.
	 */
	xsztmp = NO;		/* use as flag */
	if (wsp->iw_flags & W_STEXT) {

		/*
		 * It is a text window.
		 */
		ysztmp = 0;	/* use to hold symbol attributes */
		if (wsp->iw_stat & UNDLINE) {
			ysztmp = AT_ULIN;	/* underline attribute on */
		}
		lefttmp = wsp->iw_scur.p_x / wsp->iw_fincr.s_x;
		downtmp = (wsp->iw_vir.r_s.s_y - 1 - wsp->iw_scur.p_y) / (wsp->iw_scsiz.s_y + 1);
		if (downtmp >= 0 && downtmp < wsp->iw_tsiz.s_y) {
			xsztmp = YES;	/* the character line is inside the virtual screen */
			tmpsp = (unsigned char *)m_find(MR_SAVTXT, wsp->iw_wn);
			savsp = (struct txtsav *)((char *)tmpsp + *((int *)tmpsp + downtmp)) + lefttmp;
		}
	}
	tmplen = len;
	tmpsp = sp;
	cnt = 0;
	while (--tmplen >= 0) {
		if (*tmpsp >= sgp->sg_mincode && *tmpsp <= sgp->sg_maxcode) {
			cnt++;
			if (xsztmp != NO) {
				if (lefttmp >= 0 && lefttmp < wsp->iw_tsiz.s_x) {
					savsp->ts_code = *tmpsp;
					savsp->ts_attr = ysztmp;
					savsp->ts_bcol = wsp->iw_sbcol;
					savsp->ts_fcol = wsp->iw_sfcol;
				}
				savsp++;
				lefttmp++;
			}
		}
		tmpsp++;
	}
	if (cnt == 0) {
		return(DRW_OK);		/* nothing to display */
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Compute the area the symbols will occupy.
	 */
	left = wsp->iw_scur.p_x;
	if (wsp->iw_fincr.s_x >= 0) {
		xscur = left + cnt * wsp->iw_fincr.s_x;
		xsztmp = xscur - wsp->iw_fincr.s_x;	/* right side */
	}
	else {
		xsztmp = left;				/* right side */
		xscur = left + cnt * wsp->iw_fincr.s_x;
		left = xscur - wsp->iw_fincr.s_x;
	}
	down = wsp->iw_scur.p_y;
	if (wsp->iw_fincr.s_y >= 0) {
		yscur = down + cnt * wsp->iw_fincr.s_y;
		ysztmp = yscur - wsp->iw_fincr.s_y;	/* upper side */
	}
	else {
		ysztmp = down;				/* upper side */
		yscur = down + cnt * wsp->iw_fincr.s_y;
		down = yscur - wsp->iw_fincr.s_y;
	}

	if (v_bmfirst(wsp, left + wsp->iw_lsso, xsztmp + wsp->iw_rsso,
		      down + wsp->iw_dsso, ysztmp + wsp->iw_usso) != NO) {
		if (sgp->sg_fbs.s_x <= PRAMWIDTH && sgp->sg_fbs.s_y <= PRAMHEIGHT &&
		    (wsp->iw_stat & (BPLANES | UNDLINE)) == 0) {

			/*
			 * Each one of the symbols in the symbol set fits in
			 * the pattern RAM, we do not have to clear before
			 * writing, and not underline symbol attribute.
			 * Special case.
			 */
			smallsg(sp, len);
		}
		else {

			/*
			 * The symbols does not fit in the pattern RAM, we
			 * must clear before writing, or underline symbol
			 * attribute enabled.
			 */
			ptncmd = Ptn(SL_NO, wsp->iw_sdptn, AR_DCON, wsp->iw_opclr, 0);

			/*
			 * Set up the pattern start point.
			 */
			cmdreg = GCADDR();
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC1), cmdreg);	/* pattern start */
			AWTCMD(Ptncoord(0, 0), cmdreg);
			AWTCMD(Wpr(RN_CL0), cmdreg);	/* character background colour */
			AWTCMD(wsp->iw_msbcol, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);	/* character foreground colour */
			AWTCMD(wsp->iw_msfcol, cmdreg);

			/*
			 * Construct a pointer to use when indexing into the
			 * bitmap array.
			 */
			bmbasep = (word *)(sgp + 1) - sgp->sg_mincode * sgp->sg_boxsize;

			/*
			 * Write the symbols.
			 */
			do {
				tmplen = len;
				tmpsp = sp;
				left = wsp->iw_scur.p_x + Gv_bmu.bm_offs.p_x;
				down = wsp->iw_scur.p_y + Gv_bmu.bm_offs.p_y;

				while (--tmplen >= 0) {
					if (*tmpsp >= sgp->sg_mincode && *tmpsp <= sgp->sg_maxcode) {

						/*
						 * The code is OK, draw the
						 * symbol.
						 */
						wp = bmbasep + *tmpsp * sgp->sg_boxsize;
						lefttmp = left;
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

								/*
								 * Load the pattern RAM
								 * and draw it in the
								 * window.
								 */
								ACCWEMPTY();
								AWTCMD(Wpr(RN_PRC2), cmdreg);
								AWTCMD(Ptncoord(xsztmp - 1, ysztmp - 1),
								       cmdreg);
								AWTCMD(Wpr(RN_PRC0), cmdreg);
								AWTCMD(Ptncoord(0, 0), cmdreg);
								AWTCMD(Wptn(0), cmdreg);
								AWTCMD(ysztmp, cmdreg);
								cnt = ysztmp;
								ACCWEMPTY();
								do {
									FACWEMPTY();
									AWTCMD(*wp++, cmdreg);
								} while (--cnt > 0);
								if (wsp->iw_stat & BPLANES) {
									AWTCMD(Wpr(RN_CL0), cmdreg);
									AWTCMD(wsp->iw_ibmask, cmdreg);
									AWTCMD(Wpr(RN_CL1), cmdreg);
									AWTCMD(wsp->iw_ibmask, cmdreg);
									AWTCMD(Amove(), cmdreg);
									AWTCMD(lefttmp, cmdreg);
									AWTCMD(downtmp, cmdreg);
									ACCWEMPTY();
									AWTCMD(Ptn(SL_NO, wsp->iw_sdptn,
									       AR_DCON, wsp->iw_andclr, 0),
									       cmdreg);
									AWTCMD(Ptnsize(xsztmp - 1,
									      ysztmp - 1), cmdreg);
									AWTCMD(Wpr(RN_CL0), cmdreg);
									AWTCMD(wsp->iw_msbcol, cmdreg);
									AWTCMD(Wpr(RN_CL1), cmdreg);
									AWTCMD(wsp->iw_msfcol, cmdreg);
									AWTCMD(Wpr(RN_PRC0), cmdreg);
									AWTCMD(Ptncoord(0, 0), cmdreg);
									ACCWEMPTY();
								}
								AWTCMD(Amove(), cmdreg);
								AWTCMD(lefttmp, cmdreg);
								AWTCMD(downtmp, cmdreg);
								AWTCMD(ptncmd, cmdreg);
								AWTCMD(Ptnsize(xsztmp - 1, ysztmp - 1),
								       cmdreg);

								lefttmp += wsp->iw_uxinc;
								downtmp += wsp->iw_uyinc;
							} while (ysize > 0);

							lefttmp += wsp->iw_lxinc;
							downtmp += wsp->iw_lyinc;
						} while (xsize > 0);

						/*
						 * Underline the symbol if
						 * underline attribute
						 * enabled.
						 */
						if (wsp->iw_stat & UNDLINE) {
							ACCWEMPTY();
							AWTCMD(Wpr(RN_PRC0), cmdreg);
							AWTCMD(Ptncoord(0, 0), cmdreg);
							AWTCMD(Wpr(RN_PRC2), cmdreg);
							AWTCMD(Ptncoord(PRAMWIDTH, 0), cmdreg);
							AWTCMD(Wptn(0), cmdreg);
							AWTCMD(1, cmdreg);
							AWTCMD(~0, cmdreg);
							if (wsp->iw_stat & BPLANES) {
								ACCWEMPTY();
								AWTCMD(Wpr(RN_CL1), cmdreg);
								AWTCMD(wsp->iw_ibmask, cmdreg);
								AWTCMD(Amove(), cmdreg);
								AWTCMD(left, cmdreg);
								AWTCMD(down, cmdreg);
								ACCWEMPTY();
								AWTCMD(Rline(AR_DCON, OPM_AND, COL_01),
								       cmdreg);
								AWTCMD(wsp->iw_ulin.s_x, cmdreg);
								AWTCMD(wsp->iw_ulin.s_y, cmdreg);
								AWTCMD(Wpr(RN_CL1), cmdreg);
								AWTCMD(wsp->iw_msfcol, cmdreg);
							}
							ACCWEMPTY();
							AWTCMD(Amove(), cmdreg);
							AWTCMD(left, cmdreg);
							AWTCMD(down, cmdreg);
							AWTCMD(Rline(AR_DCON, wsp->iw_opclr, 0), cmdreg);
							AWTCMD(wsp->iw_ulin.s_x, cmdreg);
							AWTCMD(wsp->iw_ulin.s_y, cmdreg);
						}

						/*
						 * Update symbol cursor
						 * position.
						 */
						left += wsp->iw_fincr.s_x;
						down += wsp->iw_fincr.s_y;
					}

					/*
					 * Next symbol.
					 */
					tmpsp++;
				}	/* while (--tmplen >= 0) */

				/*
				 * Update the window on the screen.
				 */
				v_bmuscr(wsp);
			} while (v_bmnext(wsp) != NO);
		}
	}

	/*
	 * Update the symbol cursor position.
	 */
	wsp->iw_scur.p_x = xscur;
	wsp->iw_scur.p_y = yscur;

	/*
	 * Colours and pattern are not set up.
	 */
	Gv_draw.ds_flags &= ~DS_CPTN;

	return(DRW_OK);
}	/* end of v_swrit() */



/*
 * Function used by v_swrit() if the symbols in the symbol generator fits in
 * the pattern RAM.
 */

static void
smallsg(sp, len)
unsigned char	*sp;	/* pointer to symbols to write */
int		len;	/* length of string of symbols */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register volatile word	  *statreg;	/* pointer to status register of ACRTC */
	Register	  word	  *wp;		/* pointer into symbol bitmaps */
	Register	  short	  cnt;		/* counter */
	Register unsigned char	  code;		/* symbol code */
	Register	  pix_d	  left;		/* left side of symbol */
	Register	  pix_d	  down;		/* lower side of symbol */
	Register	  int	  tmplen;	/* temporary symbol string length */
	Register	  word	  ptncmd;	/* PTN command code */
	Register	  word	  ptnsize;	/* PTN size */
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  symbgen *sgp;		/* pointer to symbol generator */
	Register unsigned char	  *tmpsp;	/* temporary pointer to symbols */
	Register	  word	  *bmbasep;	/* base pointer to symbol bitmaps */

	wsp = Gv_draw.ds_wsp;
	sgp = Gv_draw.ds_sgp;
	bmbasep = (word *)(sgp + 1) - sgp->sg_mincode * sgp->sg_boxsize;
	ptncmd = Ptn(SL_NO, wsp->iw_sdptn, AR_DCON, wsp->iw_opclr, 0);
	ptnsize = Ptnsize(wsp->iw_scsiz.s_x, wsp->iw_scsiz.s_y);
	cmdreg = GCADDR();
	statreg = GSADDR();

	/*
	 * Set up some of the ACRTC registers.
	 */
	AACCWEMPTY(statreg);
	AWTCMD(Wpr(RN_PRC1), cmdreg);		/* pattern start */
	AWTCMD(Ptncoord(0, 0), cmdreg);
	AWTCMD(Wpr(RN_PRC2), cmdreg);		/* pattern end */
	AWTCMD(Ptncoord(wsp->iw_scsiz.s_x, wsp->iw_scsiz.s_y), cmdreg);
	AWTCMD(Wpr(RN_PRC0), cmdreg);		/* current pattern pointer */
	AWTCMD(Ptncoord(0, 0), cmdreg);
	AWTCMD(Wpr(RN_CL0), cmdreg);		/* character background colour */
	AWTCMD(wsp->iw_sbcol, cmdreg);
	AWTWCMD(Wpr(RN_CL1), statreg, cmdreg);	/* character foreground colour */
	AWTWCMD(wsp->iw_sfcol, statreg, cmdreg);

	/*
	 * Write the symbols.
	 */
	do {
		tmplen = len;
		tmpsp = sp;
		left = wsp->iw_scur.p_x + Gv_bmu.bm_offs.p_x;
		down = wsp->iw_scur.p_y + Gv_bmu.bm_offs.p_y;
		while (--tmplen >= 0) {
			code = *tmpsp++;
			if (code >= sgp->sg_mincode && code <= sgp->sg_maxcode) {
				wp = bmbasep + code * sgp->sg_boxsize;
				cnt = sgp->sg_fbs.s_y;
				AWTWCMD(Wptn(0), statreg, cmdreg);
				AWTWCMD(cnt, statreg, cmdreg);
				do {
					AWTWCMD(*wp++, statreg, cmdreg);
				} while (--cnt > 0);
				AWTWCMD(Amove(), statreg, cmdreg);
				AWTWCMD(left, statreg, cmdreg);
				AWTWCMD(down, statreg, cmdreg);
				AWTWCMD(ptncmd, statreg, cmdreg);
				AWTWCMD(ptnsize, statreg, cmdreg);
				left += wsp->iw_fincr.s_x;
				down += wsp->iw_fincr.s_y;

				/*
				 * If the same symbol follow, we do not have
				 * to reload the pattern RAM.
				 */
				while (tmplen > 0 && *tmpsp == code) {
					tmplen--;
					tmpsp++;
					AWTWCMD(Amove(), statreg, cmdreg);
					AWTWCMD(left, statreg, cmdreg);
					AWTWCMD(down, statreg, cmdreg);
					AWTWCMD(ptncmd, statreg, cmdreg);
					AWTWCMD(ptnsize, statreg, cmdreg);
					left += wsp->iw_fincr.s_x;
					down += wsp->iw_fincr.s_y;
				}
			}
		}

		/*
		 * Update the window on the screen.
		 */
		v_bmuscr(wsp);
	} while (v_bmnext(wsp) != NO);

	return;
}	/* end of smallsg() */
