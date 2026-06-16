/* mponoff.c */

/*
 * This file contains functions to turn the mouse pointer on and off.
 */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_mpon()
 *	v_mpoff()
 *	invhcross()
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
 * Turn the mouse pointer on.
 */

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

	pdp = &gt_mpnt;
	if (--(pdp->pd_cnt) == 0 && (pdp->pd_flags & PD_ON)) {
		pdp->pd_flags &= ~PD_HCROSS;

		/*
		 * It is time to turn the mouse pointer on.
		 */
		mpp = &gt_mpd;		/* use global mouse pointer */
		if ((gt_ts.t_stat & HCROSS) &&
		    pdp->pd_mpos.p_x >= gt_ts.t_hcr.r_o.p_x &&
		    pdp->pd_mpos.p_x <= gt_ts.t_hcr.r_c.p_x &&
		    pdp->pd_mpos.p_y >= gt_ts.t_hcr.r_o.p_y &&
		    pdp->pd_mpos.p_y <= gt_ts.t_hcr.r_c.p_y) {

			/*
			 * We shall display a hair cross.
			 */
			pdp->pd_flags |= PD_HCROSS;
			pdp->pd_area.r_o.p_x = pdp->pd_mpos.p_x;
			pdp->pd_area.r_o.p_y = pdp->pd_mpos.p_y;
			invhcross();
			return;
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
		else if (x + xsize >= gt_hw.fg_usr.cf_scsz.s_x) {
			xsize = gt_hw.fg_scm1.s_x - x;
		}
		if (y < 0) {
			ysize += y;
			yoffs = -y;
			y = 0;
		}
		else if (y + ysize >= gt_hw.fg_usr.cf_scsz.s_y) {
			ysize = gt_hw.fg_scm1.s_y - y;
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
		cmdreg = Gcaddr();
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(gt_hw.fg_usr.cf_msav.p_x + xoffs, cmdreg);
		Awtcmd(gt_hw.fg_usr.cf_msav.p_y + yoffs, cmdreg);
		Awtcmd(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
		Awtcmd(x, cmdreg);
		Awtcmd(y, cmdreg);
		Awtcmd(xsize, cmdreg);
		Awtcmd(ysize, cmdreg);

		x = xsave;
		y = ysave;

		/*
		 * Set the clipping area to the whole screen.
		 */
		Accwempty();
		Awtcmd(Wpr(RN_ADR0), cmdreg);	/* min x */
		Awtcmd(0, cmdreg);
		Awtcmd(Wpr(RN_ADR1), cmdreg);	/* min y */
		Awtcmd(0, cmdreg);
		Awtcmd(Wpr(RN_ADR2), cmdreg);	/* max x */
		Awtcmd(gt_hw.fg_scm1.s_x, cmdreg);
		Awtcmd(Wpr(RN_ADR3), cmdreg);	/* max y */
		Awtcmd(gt_hw.fg_scm1.s_y, cmdreg);

		/*
		 * Set up the pattern RAM control registers.
		 */
		Accwempty();
		Awtcmd(Wpr(RN_PRC1), cmdreg);	/* pattern start */
		Awtcmd(Ptncoord(0, 0), cmdreg);
		Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		Awtcmd(Ptncoord(0, 0), cmdreg);
		Awtcmd(Wpr(RN_PRC2), cmdreg);	/* pattern end */
		Awtcmd(Ptncoord(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

		/*
		 * Set up the foreground colour.
		 */
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(mpp->im_fcol, cmdreg);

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
			Facwempty();
			Awtcmd(Amove(), cmdreg);
			Awtcmd(x, cmdreg);
			Awtcmd(y, cmdreg);
			Awtcmd(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			Awtcmd(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Upper left part.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp + PRAMHEIGHT);
			Facwempty();
			Awtcmd(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			Awtcmd(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Lower right part.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp + 2 * PRAMHEIGHT);
			Facwempty();
			Awtcmd(Amove(), cmdreg);
			Awtcmd(x + PRAMWIDTH, cmdreg);
			Awtcmd(y, cmdreg);
			Awtcmd(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			Awtcmd(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Upper right part.
			 */
			v_wptnram(0, PRAMHEIGHT, bmp + 3 * PRAMHEIGHT);
			Facwempty();
			Awtcmd(Ptn(SL_NO, SD_RU, AR_DCON, COL_1, OPM_RPL), cmdreg);
			Awtcmd(Ptnsize(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

			/*
			 * Now prepare for painting with the background colour.
			 */
			Awtcmd(Wpr(RN_CL1), cmdreg);
			Awtcmd(mpp->im_bcol, cmdreg);
			bmp = &mpp->im_bg[0];
		} while (--xoffs > 0);
	}	/* if (--(pdp->pd_cnt) == 0) */

	return;
}	/* end of v_mpon() */



/*
 * Turn the mouse pointer off.
 */

v_mpoff()
{
	Register struct   pntstruc *pdp;	/* pointer to mouse pointer data */
	Register volatile word	   *cmdreg;	/* pointer to cmd reg. of ACRTC */

	pdp = &gt_mpnt;
	if (pdp->pd_cnt++ == 0 && (pdp->pd_flags & PD_ON)) {

		/*
		 * The mouse pointer is present on the screen so remove it.
		 */
		if (pdp->pd_flags & PD_HCROSS) {
			invhcross();
		}
		else {
			cmdreg = Gcaddr();
			Accwempty();
			Awtcmd(Amove(), cmdreg);
			Awtcmd(pdp->pd_area.r_o.p_x, cmdreg);
			Awtcmd(pdp->pd_area.r_o.p_y, cmdreg);
			Awtcmd(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
			Awtcmd(gt_hw.fg_usr.cf_msav.p_x + pdp->pd_offs.p_x, cmdreg);
			Awtcmd(gt_hw.fg_usr.cf_msav.p_y + pdp->pd_offs.p_y, cmdreg);
			Awtcmd(pdp->pd_area.r_s.s_x, cmdreg);
			Awtcmd(pdp->pd_area.r_s.s_y, cmdreg);
		}
	}

	return;
}	/* end of v_mpoff() */



/*
 * Invert a hair cross mouse pointer.
 */

static
invhcross()
{
	Register volatile word	   *cmdreg;	/* pointer to command register of ACRTC */
	Register struct	  pntstruc *pdp;	/* pointer to mouse pointer data */

	pdp = &gt_mpnt;

	/*
	 * Set up the colour registers of the ACRTC.
	 */
	cmdreg = Gcaddr();
	Accwempty();
	Awtcmd(Wpr(RN_CL0), cmdreg);
	Awtcmd(gt_ts.t_invmsk, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);
	Awtcmd(gt_ts.t_invmsk, cmdreg);

	/*
	 * Draw the horizontal line.
	 */
	Accwempty();
	Awtcmd(Amove(), cmdreg);
	Awtcmd(gt_ts.t_hcr.r_o.p_x, cmdreg);
	Awtcmd(pdp->pd_area.r_o.p_y, cmdreg);
	Awtcmd(Aline(AR_NCK, COL_01, OPM_EOR), cmdreg);
	Awtcmd(gt_ts.t_hcr.r_c.p_x, cmdreg);
	Awtcmd(pdp->pd_area.r_o.p_y, cmdreg);
	Awtcmd(Dot(AR_NCK, COL_01, OPM_EOR), cmdreg);

	/*
	 * Draw the vertical line.
	 */
	Accwempty();
	Awtcmd(Amove(), cmdreg);
	Awtcmd(pdp->pd_area.r_o.p_x, cmdreg);
	Awtcmd(gt_ts.t_hcr.r_o.p_y, cmdreg);
	Awtcmd(Aline(AR_NCK, COL_01, OPM_EOR), cmdreg);
	Awtcmd(pdp->pd_area.r_o.p_x, cmdreg);
	Awtcmd(gt_ts.t_hcr.r_c.p_y, cmdreg);
	Awtcmd(Dot(AR_NCK, COL_01, OPM_EOR), cmdreg);

	return;
}	/* end of invhcross() */
