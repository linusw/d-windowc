/* swrit.c */

/*
 * Write a string of symbols to the terminal.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_swrit()
 *	smallsg()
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

int
v_swrit(sp, len)
unsigned char	*sp;	/* pointer to symbols to write */
int		len;	/* length of string of symbols */
{
	Register	  word	  *wp;		/* pointer into symbol bitmap */
	Register unsigned char	  *tmpsp;	/* temporary pointer to symbols */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  symbgen *sgp;		/* pointer to symbol generator */
	word			  *bmbasep;	/* base pointer to symbol bitmaps */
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
	char			  *m_find();

	tsp = &gt_ts;
	if (tsp->t_stat & NOSYMB) {
		return(DRW_ERR);	/* no symbol generator assigned */
	}
	sgp = gt_draw.ds_sgp;

	/*
	 * Count the displayable symbols in the string and also save the text
	 * contents if it is a text window.
	 */
	tmplen = len;
	tmpsp = sp;
	cnt = 0;
	while (--tmplen >= 0) {
		if (*tmpsp >= sgp->sg_mincode && *tmpsp <= sgp->sg_maxcode) {
			cnt++;
		}
		tmpsp++;
	}
	if (cnt == 0) {
		return(DRW_OK);		/* nothing to display */
	}

	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Compute the new symbol cursor position.
	 */
	xscur = tsp->t_scur.p_x + cnt * tsp->t_fincr.s_x;
	yscur = tsp->t_scur.p_y + cnt * tsp->t_fincr.s_y;
	if (sgp->sg_fbs.s_x <= PRAMWIDTH && sgp->sg_fbs.s_y <= PRAMHEIGHT &&
	    (tsp->t_stat & BPLANES) == 0) {

		/*
		 * Each one of the symbols in the symbol set fits in
		 * the pattern RAM and we do not have to clear before
		 * writing. Special case.
		 */
		smallsg(sp, len);
	}
	else {

		/*
		 * The symbols does not fit in the pattern RAM.
		 */
		ptncmd = Ptn(SL_NO, tsp->t_sdptn, AR_DCON, tsp->t_opclr, 0);

		/*
		 * Set up the pattern start point.
		 */
		Accwempty();
		Wtcmd(Wpr(RN_PRC1));	/* pattern start */
		Wtcmd(Ptncoord(0, 0));
		Wtcmd(Wpr(RN_CL0));	/* character background colour */
		Wtcmd(tsp->t_msbcol);
		Wtcmd(Wpr(RN_CL1));	/* character foreground colour */
		Wtcmd(tsp->t_msfcol);

		/*
		 * Construct a pointer to use when indexing into the
		 * bitmap array.
		 */
		bmbasep = (word *)(sgp + 1) - sgp->sg_mincode * sgp->sg_boxsize;

		/*
		 * Write the symbols.
		 */
		tmplen = len;
		tmpsp = sp;
		left = tsp->t_scur.p_x;
		down = tsp->t_scur.p_y;

		while (--tmplen >= 0) {
			if (*tmpsp >= sgp->sg_mincode && *tmpsp <= sgp->sg_maxcode) {

				/*
				 * The code is OK, draw the symbol.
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
						 * Load the pattern RAM and
						 * draw it in the window.
						 */
						Accwempty();
						Wtcmd(Wpr(RN_PRC2));	/* pattern end */
						Wtcmd(Ptncoord(xsztmp - 1, ysztmp - 1));
						Wtcmd(Wpr(RN_PRC0));	/* current pointer */
						Wtcmd(Ptncoord(0, 0));
						Wtcmd(Wptn(0));		/* write pattern RAM */
						Wtcmd(ysztmp);
						cnt = ysztmp;
						Accwempty();
						do {
							Facwempty();
							Wtcmd(*wp++);
						} while (--cnt > 0);
						if (tsp->t_stat & BPLANES) {
							Wtcmd(Wpr(RN_CL0));
							Wtcmd(tsp->t_ibmask);
							Wtcmd(Wpr(RN_CL1));
							Wtcmd(tsp->t_ibmask);
							Wtcmd(Amove());
							Wtcmd(lefttmp);
							Wtcmd(downtmp);
							Accwempty();
							Wtcmd(Ptn(SL_NO, tsp->t_sdptn,
							      AR_DCON, tsp->t_andclr, 0));
							Wtcmd(Ptnsize(xsztmp - 1,
							      ysztmp - 1));
							Wtcmd(Wpr(RN_CL0));
							Wtcmd(tsp->t_msbcol);
							Wtcmd(Wpr(RN_CL1));
							Wtcmd(tsp->t_msfcol);
							Wtcmd(Wpr(RN_PRC0));
							Wtcmd(Ptncoord(0, 0));
							Accwempty();
						}
						Wtcmd(Amove());
						Wtcmd(lefttmp);
						Wtcmd(downtmp);
						Wtcmd(ptncmd);
						Wtcmd(Ptnsize(xsztmp - 1, ysztmp - 1));

						lefttmp += tsp->t_uxinc;
						downtmp += tsp->t_uyinc;
					} while (ysize > 0);

					lefttmp += tsp->t_lxinc;
					downtmp += tsp->t_lyinc;
				} while (xsize > 0);

				/*
				 * Update symbol cursor position.
				 */
				left += tsp->t_fincr.s_x;
				down += tsp->t_fincr.s_y;
			}

			/*
			 * Next symbol.
			 */
			tmpsp++;
		}	/* while (--tmplen >= 0) */
	}

	/*
	 * Update the symbol cursor position.
	 */
	tsp->t_scur.p_x = xscur;
	tsp->t_scur.p_y = yscur;

	/*
	 * Colours and pattern are not set up.
	 */
	gt_draw.ds_flags &= ~DS_CPTN;

	return(DRW_OK);
}	/* end of v_swrit() */



/*
 * Function used by v_swrit() if the symbols in the symbol generator fits in
 * the pattern RAM.
 */

static
smallsg(sp, len)
unsigned char	*sp;	/* pointer to symbols to write */
int		len;	/* length of string of symbols */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register volatile word	  *statreg;	/* pointer to status register of ACRTC */
	Register	  word	  *wp;		/* pointer into symbol bitmaps */
	Register	  int	  cnt;		/* counter */
	Register unsigned char	  code;		/* symbol code */
	Register	  int	  left;		/* left side of symbol */
	Register	  int	  down;		/* lower side of symbol */
	Register	  int	  tmplen;	/* temporary symbol string length */
	Register	  word	  ptncmd;	/* PTN command code */
	Register	  word	  ptnsize;	/* PTN size */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  symbgen *sgp;		/* pointer to symbol generator */
	Register unsigned char	  *tmpsp;	/* temporary pointer to symbols */
	Register	  word	  *bmbasep;	/* base pointer to symbol bitmaps */

	tsp = &gt_ts;
	sgp = gt_draw.ds_sgp;
	bmbasep = (word *)(sgp + 1) - sgp->sg_mincode * sgp->sg_boxsize;
	ptncmd = Ptn(SL_NO, tsp->t_sdptn, AR_DCON, tsp->t_opclr, 0);
	ptnsize = Ptnsize(tsp->t_scsiz.s_x, tsp->t_scsiz.s_y);
	cmdreg = Gcaddr();
	statreg = Gsaddr();

	/*
	 * Set up some of the ACRTC registers.
	 */
	Aaccwempty(statreg);
	Awtcmd(Wpr(RN_PRC1), cmdreg);		/* pattern start */
	Awtcmd(Ptncoord(0, 0), cmdreg);
	Awtcmd(Wpr(RN_PRC2), cmdreg);		/* pattern end */
	Awtcmd(Ptncoord(tsp->t_scsiz.s_x, tsp->t_scsiz.s_y), cmdreg);
	Awtcmd(Wpr(RN_PRC0), cmdreg);		/* current pattern pointer */
	Awtcmd(Ptncoord(0, 0), cmdreg);
	Awtcmd(Wpr(RN_CL0), cmdreg);		/* character background colour */
	Awtcmd(tsp->t_sbcol, cmdreg);
	Awtwcmd(Wpr(RN_CL1), statreg, cmdreg);	/* character foreground colour */
	Awtwcmd(tsp->t_sfcol, statreg, cmdreg);

	/*
	 * Write the symbols.
	 */
	tmplen = len;
	tmpsp = sp;
	left = tsp->t_scur.p_x;
	down = tsp->t_scur.p_y;
	while (--tmplen >= 0) {
		code = *tmpsp++;
		if (code >= sgp->sg_mincode && code <= sgp->sg_maxcode) {
			wp = bmbasep + code * sgp->sg_boxsize;
			cnt = sgp->sg_fbs.s_y;
			Awtwcmd(Wptn(0), statreg, cmdreg);
			Awtwcmd(cnt, statreg, cmdreg);
			do {
				Awtwcmd(*wp++, statreg, cmdreg);
			} while (--cnt > 0);
			Awtwcmd(Amove(), statreg, cmdreg);
			Awtwcmd(left, statreg, cmdreg);
			Awtwcmd(down, statreg, cmdreg);
			Awtwcmd(ptncmd, statreg, cmdreg);
			Awtwcmd(ptnsize, statreg, cmdreg);
			left += tsp->t_fincr.s_x;
			down += tsp->t_fincr.s_y;

			/*
			 * If the same symbol follow, we do not have to
			 * reload the pattern RAM.
			 */
			while (tmplen > 0 && *tmpsp == code) {
				tmplen--;
				tmpsp++;
				Awtwcmd(Amove(), statreg, cmdreg);
				Awtwcmd(left, statreg, cmdreg);
				Awtwcmd(down, statreg, cmdreg);
				Awtwcmd(ptncmd, statreg, cmdreg);
				Awtwcmd(ptnsize, statreg, cmdreg);
				left += tsp->t_fincr.s_x;
				down += tsp->t_fincr.s_y;
			}
		}
	}

	return;
}	/* end of smallsg() */
