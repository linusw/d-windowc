/* mponoff.c */

/*
 * This file contains functions to turn the mouse pointer on and off.
 */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_mpon()
 *	v_mpoff()
 *	invhcross()
 */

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
static	void	invhcross(register iwindow *);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	invhcross();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Turn the mouse pointer on.
 */

void
v_mpon()
{
	Register volatile word	   *cmdreg;	/* pointer to cmd reg. of the ACRTC */
	Register	  imouse   *mpp;	/* pointer to internal mouse pointer data */
	Register struct	  pntstruc *pdp;	/* pointer to current mouse pointer data */
	Register	  int	   x;		/* x position of mouse pointer */
	Register	  int	   y;		/* y position of mouse pointer */
	Register	  int	   xsize;	/* x size of mouse pointer */
	Register	  int	   ysize;	/* y size of mouse pointer */
	Register	  int	   xoffs;	/* offset from left side of mouse pointer */
	Register	  int	   yoffs;	/* offset from lower side of mouse pointer */
	int			   xsave;	/* save of left side of mouse pointer */
	int			   ysave;	/* save of lower side of mouse pointer */
	Register	  word	   *bmp;	/* pointer to bitmap */
	iwindow			   *wsp;	/* pointer to internal window status */

	pdp = &Gv_mpnt;
	if (--(pdp->pd_cnt) == 0 && (pdp->pd_flags & PD_ON)) {
		pdp->pd_flags &= ~(PD_HCROSS | PD_MPOFF);

		/*
		 * It is time to turn the mouse pointer on.
		 */
		if (pdp->pd_wn == MAXWINS) {
			mpp = &Gv_mpd;		/* use global mouse pointer */
		}
		else {
			wsp = (iwindow *)m_find(MR_WINDOW, pdp->pd_wn);
			if (wsp->iw_stat & MPOFF) {
				pdp->pd_flags |= PD_MPOFF;	/* mouse pointer not visible */
				return;
			}
			if ((wsp->iw_stat & HCROSS) &&
			    pdp->pd_mpos.p_x >= wsp->iw_vir.r_o.p_x + wsp->iw_hcr.r_o.p_x &&
			    pdp->pd_mpos.p_x <= wsp->iw_vir.r_o.p_x + wsp->iw_hcr.r_c.p_x &&
			    pdp->pd_mpos.p_y >= wsp->iw_vir.r_o.p_y + wsp->iw_hcr.r_o.p_y &&
			    pdp->pd_mpos.p_y <= wsp->iw_vir.r_o.p_y + wsp->iw_hcr.r_c.p_y) {

				/*
				 * We shall display a hair cross.
				 */
				pdp->pd_flags |= PD_HCROSS;
				pdp->pd_area.r_o = pdp->pd_mpos;
				if (wsp->iw_flags & W_IEXBF) {
					pdp->pd_msk = (*Gv_trcol)(wsp->iw_cbcol ^ wsp->iw_cfcol);
				}
				else {
					pdp->pd_msk = wsp->iw_invmsk;
				}
				invhcross(wsp);
				return;
			}
			mpp = &wsp->iw_mpd;
		}
		xsave = x = pdp->pd_mpos.p_x - mpp->im_point.p_x;
		ysave = y = pdp->pd_mpos.p_y - mpp->im_point.p_y;
		xsize = mpp->im_size.s_x - 1;
		ysize = mpp->im_size.s_y - 1;
		xoffs = 0;
		yoffs = 0;
		if (x < 0) {
			xsize += x;
			xoffs = -x;
			x = 0;
		}
		else if (x + xsize >= Gv_hw.fg_usr.cf_scsz.s_x) {
			xsize = Gv_hw.fg_scm1.s_x - x;
		}
		if (y < 0) {
			ysize += y;
			yoffs = -y;
			y = 0;
		}
		else if (y + ysize >= Gv_hw.fg_usr.cf_scsz.s_y) {
			ysize = Gv_hw.fg_scm1.s_y - y;
		}

		/*
		 * Save the coordinates and sizes so we can restore later.
		 */
		pdp->pd_area.r_o.p_x = x;
		pdp->pd_area.r_o.p_y = y;
		pdp->pd_area.r_s.s_x = xsize;
		pdp->pd_area.r_s.s_y = ysize;
		pdp->pd_offs.p_x = xoffs;
		pdp->pd_offs.p_y = yoffs;

		/*
		 * Move the contents of the frame buffer to a save area.
		 */
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Amove(), cmdreg);
		AWTCMD(Gv_hw.fg_usr.cf_msav.p_x + xoffs, cmdreg);
		AWTCMD(Gv_hw.fg_usr.cf_msav.p_y + yoffs, cmdreg);
		AWTCMD(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
		AWTCMD(x, cmdreg);
		AWTCMD(y, cmdreg);
		AWTCMD(xsize, cmdreg);
		AWTCMD(ysize, cmdreg);

		x = xsave;
		y = ysave;

		/*
		 * Set the clipping area to the whole screen.
		 */
		ACCWEMPTY();
		AWTCMD(Wpr(RN_ADR0), cmdreg);	/* min x */
		AWTCMD(0, cmdreg);
		AWTCMD(Wpr(RN_ADR1), cmdreg);	/* min y */
		AWTCMD(0, cmdreg);
		AWTCMD(Wpr(RN_ADR2), cmdreg);	/* max x */
		AWTCMD(Gv_hw.fg_scm1.s_x, cmdreg);
		AWTCMD(Wpr(RN_ADR3), cmdreg);	/* max y */
		AWTCMD(Gv_hw.fg_scm1.s_y, cmdreg);

		/*
		 * Set up the pattern RAM control registers.
		 */
		ACCWEMPTY();
		AWTCMD(Wpr(RN_PRC1), cmdreg);	/* pattern start */
		AWTCMD(Ptncoord(0, 0), cmdreg);
		AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		AWTCMD(Ptncoord(0, 0), cmdreg);
		AWTCMD(Wpr(RN_PRC2), cmdreg);	/* pattern end */
		AWTCMD(Ptncoord(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

		/*
		 * Set up the foreground colour.
		 */
		AWTCMD(Wpr(RN_CL1), cmdreg);
		AWTCMD(mpp->im_fcol, cmdreg);

		/*
		 * Point to the foreground colour bitmap.
		 */
		bmp = &mpp->im_fg[0];
		xoffs = 2;		/* use as counter */

		do {

			/*
			 * Load the pattern RAM with lower left part of bitmap.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp);
			FACWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x, cmdreg);
			AWTCMD(y, cmdreg);
			AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			AWTCMD(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Upper left part.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp + PRAMHEIGHT);
			FACWEMPTY();
			AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			AWTCMD(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Lower right part.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp + 2 * PRAMHEIGHT);
			FACWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x + PRAMWIDTH, cmdreg);
			AWTCMD(y, cmdreg);
			AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			AWTCMD(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Upper right part.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp + 3 * PRAMHEIGHT);
			FACWEMPTY();
			AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			AWTCMD(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Now prepare for painting with the background colour.
			 */
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(mpp->im_bcol, cmdreg);
			bmp = &mpp->im_bg[0];
		} while (--xoffs > 0);
	}	/* if (--(pdp->pd_cnt) == 0) */

	return;
}	/* end of v_mpon() */



/*
 * Turn the mouse pointer off.
 */

void
v_mpoff()
{
	Register struct   pntstruc *pdp;	/* pointer to mouse pointer data */
	Register volatile word	   *cmdreg;	/* pointer to cmd reg. of ACRTC */

	pdp = &Gv_mpnt;
	if (pdp->pd_cnt++ == 0 && (pdp->pd_flags & PD_ON)) {
		if ((pdp->pd_flags & PD_MPOFF) == 0) {

			/*
			 * The mouse pointer is present on the screen and
			 * visible in the current window so remove it.
			 */
			if (pdp->pd_flags & PD_HCROSS) {
				invhcross((iwindow *)m_find(MR_WINDOW, pdp->pd_wn));
			}
			else {
				cmdreg = GCADDR();
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(pdp->pd_area.r_o.p_x, cmdreg);
				AWTCMD(pdp->pd_area.r_o.p_y, cmdreg);
				AWTCMD(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
				AWTCMD(Gv_hw.fg_usr.cf_msav.p_x + pdp->pd_offs.p_x, cmdreg);
				AWTCMD(Gv_hw.fg_usr.cf_msav.p_y + pdp->pd_offs.p_y, cmdreg);
				AWTCMD(pdp->pd_area.r_s.s_x, cmdreg);
				AWTCMD(pdp->pd_area.r_s.s_y, cmdreg);
			}
		}
	}

	return;
}	/* end of v_mpoff() */



/*
 * Invert a hair cross mouse pointer.
 */

static void
invhcross(wsp)
Register iwindow *wsp;		/* pointer to internal window status */
{
	Register	  pix_d	   xo;		/* coordinate of lower left corner */
	Register	  pix_d	   yo;		/* of area occupied by haircross */
	Register	  pix_d	   xc;		/* coordinate of upper right corner */
	Register	  pix_d	   yc;		/* of area occupied by haircross */
	Register	  pix_d	   b;		/* start of line segment */
	Register	  pix_d	   e;		/* end of line segment */
	int			   n;		/* window part counter */
	Register	  winpart  *wrp;	/* pointer to window parts */
	Register volatile word	   *cmdreg;	/* pointer to command register of ACRTC */
	Register struct	  pntstruc *pdp;	/* pointer to mouse pointer data */

	pdp = &Gv_mpnt;
	wrp = Gv_wpp[wsp->iw_wn];
	n = Gv_rcnt[wsp->iw_wn];
	xo = wsp->iw_vir.r_o.p_x + wsp->iw_hcr.r_o.p_x;
	yo = wsp->iw_vir.r_o.p_y + wsp->iw_hcr.r_o.p_y;
	xc = wsp->iw_vir.r_o.p_x + wsp->iw_hcr.r_c.p_x;
	yc = wsp->iw_vir.r_o.p_y + wsp->iw_hcr.r_c.p_y;

	/*
	 * Set up the colour registers of the ACRTC.
	 */
	cmdreg = GCADDR();
	ACCWEMPTY();
	AWTCMD(Wpr(RN_CL0), cmdreg);
	AWTCMD(pdp->pd_msk, cmdreg);
	AWTCMD(Wpr(RN_CL1), cmdreg);
	AWTCMD(pdp->pd_msk, cmdreg);

	/*
	 * Now go through all the window parts and draw the hair cross.
	 */
	while (--n >= 0) {
		if (wrp->wp_flg & B_NOTEMPTY) {

			/*
			 * Draw the horizontal line.
			 */
			if (pdp->pd_area.r_o.p_y >= wrp->wp_nb.r_o.p_y &&
			    pdp->pd_area.r_o.p_y <= wrp->wp_nb.r_c.p_y) {
				b = wrp->wp_nb.r_o.p_x;
				if (b < xo) {
					b = xo;
				}
				e = wrp->wp_nb.r_c.p_x;
				if (e > xc) {
					e = xc;
				}
				if (b <= e) {
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(b, cmdreg);
					AWTCMD(pdp->pd_area.r_o.p_y, cmdreg);
					AWTCMD(Aline(AR_NCK, COL_01, OPM_EOR), cmdreg);
					AWTCMD(e, cmdreg);
					AWTCMD(pdp->pd_area.r_o.p_y, cmdreg);
					AWTCMD(Dot(AR_NCK, COL_01, OPM_EOR), cmdreg);
				}
			}

			/*
			 * Draw the vertical line.
			 */
			if (pdp->pd_area.r_o.p_x >= wrp->wp_nb.r_o.p_x &&
			    pdp->pd_area.r_o.p_x <= wrp->wp_nb.r_c.p_x) {
				b = wrp->wp_nb.r_o.p_y;
				if (b < yo) {
					b = yo;
				}
				e = wrp->wp_nb.r_c.p_y;
				if (e > yc) {
					e = yc;
				}
				if (b <= e) {
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(pdp->pd_area.r_o.p_x, cmdreg);
					AWTCMD(b, cmdreg);
					AWTCMD(Aline(AR_NCK, COL_01, OPM_EOR), cmdreg);
					AWTCMD(pdp->pd_area.r_o.p_x, cmdreg);
					AWTCMD(e, cmdreg);
					AWTCMD(Dot(AR_NCK, COL_01, OPM_EOR), cmdreg);
				}
			}
		}
		wrp++;
	}

	return;
}	/* end of invhcross() */
