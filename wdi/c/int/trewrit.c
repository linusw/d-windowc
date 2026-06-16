/* trewrit.c */

/* 1986-01-31, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function rewrites a part (rectangle) of a text window.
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
v_trewrit(wsp, wrp)
Register iwindow *wsp;		/* pointer to internal window status */
Register winpart *wrp;		/* pointer to rectangle to rewrite */
{
	int			 left;		/* left side of area relative virtual screen */
	int			 right;		/* right side */
	int			 down;		/* lower side */
	int			 up;		/* upper side */
	int			 tleft;		/* position of leftmost symbol to rewrite */
	int			 cols;		/* number of symbols/row */
	int			 tup;		/* position of uppermost symbol to rewrite */
	int			 rows;		/* number of rows */
	int			 *ip;		/* pointer to indices to rows */
	symbgen			 *sgp;		/* pointer to symbol generator */
	word			 *bmbsp;	/* base pointer to symbol bitmaps */
	int			 tmpcols;	/* temporary column counter */
	struct		  txtsav *sp;		/* pointer into text save area */
	Register volatile word	 *cmdreg;	/* pointer to command register of ACRTC */
	Register	  word	 *wp;		/* pointer into symbol bitmap */
	Register	  int	 lefttmp;	/* used when writing one part of a symbol */
	Register	  int	 xsize;		/* x size of one symbol */
	Register	  int	 uptmp;		/* used when writing one part of a symbol */
	Register	  int	 ysize;		/* y size of one symbol */
	Register	  int	 xsztmp;	/* x size of one part of a symbol */
	Register	  int	 ysztmp;	/* y size of one part of a symbol */
	int			 cnt;		/* counter */
	col_t			 bcol;		/* current symbol background colour */
	col_t			 fcol;		/* current symbol foreground colour */

	if (wrp->wp_flg & B_NOTEMPTY) {

		/*
		 * This rectangle is not empty. Limit the rectangle to the
		 * clipping area.
		 */
		left = wrp->wp_nb.r_o.p_x - wsp->iw_vir.r_o.p_x;
		if ((pix_d)left < wsp->iw_clar.r_o.p_x) {
			left = wsp->iw_clar.r_o.p_x;
		}
		right = wrp->wp_nb.r_c.p_x - wsp->iw_vir.r_o.p_x;
		if ((pix_d)right > wsp->iw_clar.r_c.p_x) {
			right = wsp->iw_clar.r_c.p_x;
		}
		down = wrp->wp_nb.r_o.p_y - wsp->iw_vir.r_o.p_y;
		if ((pix_d)down < wsp->iw_clar.r_o.p_y) {
			down = wsp->iw_clar.r_o.p_y;
		}
		up = wrp->wp_nb.r_c.p_y - wsp->iw_vir.r_o.p_y;
		if ((pix_d)up > wsp->iw_clar.r_c.p_y) {
			up = wsp->iw_clar.r_c.p_y;
		}

		/*
		 * Clear the rectangle.
		 */
		v_afrct(wrp->wp_nb.r_o.p_x, wrp->wp_nb.r_c.p_x, wrp->wp_nb.r_o.p_y,
			wrp->wp_nb.r_c.p_y, (word)wsp->iw_cbcol, ~0);

		if (left <= right && down <= up) {

			/*
			 * Compute indices to the saved text.
			 */
			sgp = (symbgen *)m_find(MR_SGEN, wsp->iw_symb);
			tleft = left / sgp->sg_fbs.s_x;
			cols = right / sgp->sg_fbs.s_x - tleft + 1;
			if (tleft + cols > wsp->iw_tsiz.s_x) {
				cols = wsp->iw_tsiz.s_x - tleft;
			}
			rows = wsp->iw_vir.r_s.s_y - 1;
			tup = (rows - up) / sgp->sg_fbs.s_y;
			rows = (rows - down) / sgp->sg_fbs.s_y - tup + 1;
			if (tup + rows > wsp->iw_tsiz.s_y) {
				rows = wsp->iw_tsiz.s_y - tup;
			}

			/*
			 * Get pointer to start of text save area.
			 */
			ip = (int *)m_find(MR_SAVTXT, wsp->iw_wn);

			/*
			 * Compute a pointer to "base" of symbol bitmaps.
			 */
			bmbsp = (word *)(sgp + 1) - sgp->sg_mincode * sgp->sg_boxsize;

			/*
			 * Set up the clipping region.
			 */
			cmdreg = GCADDR();
			ACCWEMPTY();
			AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
			AWTCMD(left + wsp->iw_vir.r_o.p_x, cmdreg);
			AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
			AWTCMD(down + wsp->iw_vir.r_o.p_y, cmdreg);
			AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
			AWTCMD(right + wsp->iw_vir.r_o.p_x, cmdreg);
			AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
			AWTCMD(up + wsp->iw_vir.r_o.p_y, cmdreg);
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC1), cmdreg);		/* pattern start */
			AWTCMD(Ptncoord(0, 0), cmdreg);

			/*
			 * Compute the coordinate of the lower left corner of
			 * the upper left symbol.
			 */
			right = tleft * sgp->sg_fbs.s_x + wsp->iw_vir.r_o.p_x;	/* left side */
			up = wsp->iw_vir.r_o.p_y + wsp->iw_vir.r_s.s_y - (tup + 1) * sgp->sg_fbs.s_y;

			/*
			 * Now write the symbols into the window.
			 */
			while (--rows >= 0) {
				tmpcols = cols;

				/*
				 * Compute a pointer to the symbols of the
				 * next row.
				 */
				sp = (struct txtsav *)((char *)ip + *(ip + tup++)) + tleft;
				left = right;

				/*
				 * Initialize colour registers.
				 */
				ACCWEMPTY();
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(bcol = sp->ts_bcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(fcol = sp->ts_fcol, cmdreg);

				/*
				 * Display one row of symbols.
				 */
				while (--tmpcols >= 0) {

					/*
					 * If the background or foreground
					 * colours has changed, set up the
					 * new ones.
					 */
					if (sp->ts_bcol != bcol || sp->ts_fcol != fcol) {
						ACCWEMPTY();
						AWTCMD(Wpr(RN_CL0), cmdreg);
						AWTCMD(bcol = sp->ts_bcol, cmdreg);
						AWTCMD(Wpr(RN_CL1), cmdreg);
						AWTCMD(fcol = sp->ts_fcol, cmdreg);
					}

					/*
					 * Display one symbol.
					 */
					if (sp->ts_code != ' ' || bcol != wsp->iw_cbcol) {

						/*
						 * Compute a pointer to the
						 * bitmap for the symbol.
						 */
						wp = bmbsp + sp->ts_code * sgp->sg_boxsize;
						lefttmp = left;
						xsize = sgp->sg_fbs.s_x;
						do {
							uptmp = up;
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
								 * with the bitmap for
								 * this part of the
								 * symbol.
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
								AWTCMD(Amove(), cmdreg);
								AWTCMD(lefttmp, cmdreg);
								AWTCMD(uptmp, cmdreg);
								AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON,
								       COL_01, OPM_RPL), cmdreg);
								AWTCMD(Ptnsize(xsztmp - 1, ysztmp - 1),
								       cmdreg);
								uptmp += ysztmp;
							} while (ysize > 0);

							lefttmp += xsztmp;
						} while (xsize > 0);
					}

					/*
					 * Underline the symbol if necessary.
					 */
					if (sp->ts_attr & AT_ULIN) {
						ACCWEMPTY();
						AWTCMD(Wpr(RN_PRC0), cmdreg);
						AWTCMD(Ptncoord(0, 0), cmdreg);
						AWTCMD(Wpr(RN_PRC2), cmdreg);
						AWTCMD(Ptncoord(PRAMWIDTH - 1, 0), cmdreg);
						AWTCMD(Wptn(0), cmdreg);
						AWTCMD(1, cmdreg);
						AWTCMD(~0, cmdreg);
						ACCWEMPTY();
						AWTCMD(Amove(), cmdreg);
						AWTCMD(left, cmdreg);
						AWTCMD(up, cmdreg);
						AWTCMD(Rline(AR_DCON, COL_01, OPM_RPL), cmdreg);
						AWTCMD(wsp->iw_ulin.s_x, cmdreg);
						AWTCMD(0, cmdreg);
					}

					/*
					 * Advance to the next column.
					 */
					sp++;
					left += sgp->sg_fbs.s_x;
				}	/* while (--tmpcols >= 0) */

				/*
				 * Advance to the next row.
				 */
				up -= sgp->sg_fbs.s_y;
			}	/* while (--rows >= 0) */

		}	/* if (left <= right && down <= up) */
	}	/* if (wrp->wp_flg & B_NOTEMPTY) */

	return;
}	/* end of trewrit() */
