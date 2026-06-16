/* drwbord.c */

/*
 * This file contains routines to draw window borders, including the border
 * boxes.
 */

/* 1985-09-19, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_drwbord()
 *	dspbox()
 *	d1box()
 */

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
static	void	dspbox(register iwindow *, int, int, int, int);
static	void	d1box(register iwindow *, register int, int, int, int, int, int, int, int, register word *);

#else  /* NOT __STDC__ */

static	void	dspbox();
static	void	d1box();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Draw the borders for a window.
 */

void
v_drwbord(wsp, left, right, down, up)
Register iwindow *wsp;		/* pointer to internal window status */
int		 left;		/* left side of area to draw border for */
int		 right;		/* right side of area to draw border for */
int		 down;		/* lower side of area to draw border for */
int		 up;		/* upper side of area to draw border for */
{
	Register	  int	  n;		/* number of window parts */
	int			  nsave;	/* save of 'n' */
	Register	  int	  s1;		/* start of line and temporary */
	Register	  int	  s2;		/* end of line and temporary */
	Register	  word	  bd;		/* border data flags */
	Register	  word	  bcolw;	/* border background colour */
	Register	  int	  s3;		/* temporary */
	int			  s4;		/* temporary */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register	  winpart *wrpsave;	/* save of start of rectangles */

	nsave = n = Gv_rcnt[wsp->iw_wn];	/* get number of window parts */
	wrpsave = wrp = Gv_wpp[wsp->iw_wn];	/* point to starts of window parts */

	if (wsp->iw_border != NOBORDER) {
		cmdreg = GCADDR();
		bcolw = wsp->iw_bcol;

		/*
		 * Go through all the window parts and clear the parts which
		 * belongs to the border.
		 */
		while (--n >= 0) {
			if (wrp->wp_flg & B_UP) {

				/*
				 * Upper side of border included in this part.
				 */
				s3 = wrp->wp_nb.r_c.p_y + 1;
				if ((pix_d)s3 < wrp->wp_b.r_o.p_y) {
					s3 = wrp->wp_b.r_o.p_y;
				}
				if ((s1 = wrp->wp_b.r_o.p_x) < left) {
					s1 = left;
				}
				if ((s2 = wrp->wp_b.r_c.p_x) > right) {
					s2 = right;
				}
				if (s3 < down) {
					s3 = down;
				}
				if ((s4 = wrp->wp_b.r_c.p_y) > up) {
					s4 = up;
				}
				if (s1 <= s2 && s3 <= s4) {
					v_afrct(s1, s2, s3, s4, bcolw, ~0);
				}
			}
			if (wrp->wp_flg & B_LEFT) {

				/*
				 * Left side of border included in this part.
				 */
				s2 = wrp->wp_nb.r_o.p_x - 1;
				if ((pix_d)s2 > wrp->wp_b.r_c.p_x) {
					s2 = wrp->wp_b.r_c.p_x;
				}
				if ((s1 = wrp->wp_b.r_o.p_x) < left) {
					s1 = left;
				}
				if (s2 > right) {
					s2 = right;
				}
				if ((s3 = wrp->wp_b.r_o.p_y) < down) {
					s3 = down;
				}
				if ((s4 = wrp->wp_b.r_c.p_y) > up) {
					s4 = up;
				}
				if (s1 <= s2 && s3 <= s4) {
					v_afrct(s1, s2, s3, s4, bcolw, ~0);
				}
			}
			if (wrp->wp_flg & B_RIGHT) {

				/*
				 * Right side of border included in this part.
				 */
				s1 = wrp->wp_nb.r_c.p_x + 1;
				if ((pix_d)s1 < wrp->wp_b.r_o.p_x) {
					s1 = wrp->wp_b.r_o.p_x;
				}
				if (s1 < left) {
					s1 = left;
				}
				if ((s2 = wrp->wp_b.r_c.p_x) > right) {
					s2 = right;
				}
				if ((s3 = wrp->wp_b.r_o.p_y) < down) {
					s3 = down;
				}
				if ((s4 = wrp->wp_b.r_c.p_y) > up) {
					s4 = up;
				}
				if (s1 <= s2 && s3 <= s4) {
					v_afrct(s1, s2, s3, s4, bcolw, ~0);
				}
			}
			if (wrp->wp_flg & B_LOW) {

				/*
				 * Lower side of border included in this part.
				 */
				s4 = wrp->wp_nb.r_o.p_y - 1;
				if ((pix_d)s4 > wrp->wp_b.r_c.p_y) {
					s4 = wrp->wp_b.r_c.p_y;
				}
				if ((s1 = wrp->wp_b.r_o.p_x) < left) {
					s1 = left;
				}
				if ((s2 = wrp->wp_b.r_c.p_x) > right) {
					s2 = right;
				}
				if ((s3 = wrp->wp_b.r_o.p_y) < down) {
					s3 = down;
				}
				if (s4 > up) {
					s4 = up;
				}
				if (s1 <= s2 && s3 <= s4) {
					v_afrct(s1, s2, s3, s4, bcolw, ~0);
				}
			}

			/*
			 * Next rectangle.
			 */
			wrp++;
		}	/* while (--n >= 0) */

		/*
		 * Now draw the lines in the border.
		 */
		bd = wsp->iw_brdflg;
		wrp = wrpsave;
		n = nsave;

		/*
		 * First set up the colour registers.
		 */
		ACCWEMPTY();			/* empty write FIFO buffer */
		AWTCMD(Wpr(RN_CL0), cmdreg);	/* background colour */
		AWTCMD(wsp->iw_fcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);	/* foreground colour */
		AWTCMD(wsp->iw_fcol, cmdreg);

		while (--n >= 0) {

			/*
			 * Set up the clipping area to the current window
			 * part.
			 */
			if ((s1 = wrp->wp_b.r_o.p_x) < left) {
				s1 = left;
			}
			if ((s2 = wrp->wp_b.r_c.p_x) > right) {
				s2 = right;
			}
			if ((s3 = wrp->wp_b.r_o.p_y) < down) {
				s3 = down;
			}
			if ((s4 = wrp->wp_b.r_c.p_y) > up) {
				s4 = up;
			}
			if (s1 <= s2 && s3 <= s4) {
				ACCWEMPTY();
				AWTCMD(Wpr(RN_ADR0), cmdreg);	/* x min */
				AWTCMD(s1, cmdreg);
				AWTCMD(Wpr(RN_ADR1), cmdreg);	/* y min */
				AWTCMD(s3, cmdreg);
				AWTCMD(Wpr(RN_ADR2), cmdreg);	/* x max */
				AWTCMD(s2, cmdreg);
				AWTCMD(Wpr(RN_ADR3), cmdreg);	/* y max */
				AWTCMD(s4, cmdreg);

				/*
				 * Draw the outer rectangle.
				 */
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(wsp->iw_ab.r_o.p_x + DOUTBLINE, cmdreg);
				AWTCMD(wsp->iw_ab.r_o.p_y + DOUTBLINE, cmdreg);
				AWTCMD(Arct(AR_DCON, COL_01, OPM_RPL), cmdreg);
				AWTCMD(wsp->iw_ab.r_c.p_x - DOUTBLINE, cmdreg);
				AWTCMD(wsp->iw_ab.r_c.p_y - DOUTBLINE, cmdreg);

				/*
				 * Draw possible inner lines in the border.
				 */
				s1 = wsp->iw_ab.r_o.p_y + DOUTBLINE;
				if (bd & BD_DOWN) {
					s1 += Gv_hw.fg_dinbln - DOUTBLINE;
				}
				s2 = wsp->iw_ab.r_c.p_y - DOUTBLINE;
				if (bd & BD_UP) {
					s2 -= Gv_hw.fg_dinbln - DOUTBLINE;
				}
				if (bd & BD_LEFT) {

					/*
					 * Draw inner line left side.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(wsp->iw_ab.r_o.p_x + Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(s1, cmdreg);
					AWTCMD(Aline(AR_DCON, COL_01, OPM_RPL), cmdreg);
					AWTCMD(wsp->iw_ab.r_o.p_x + Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(s2, cmdreg);
					AWTCMD(Dot(AR_DCON, COL_01, OPM_RPL), cmdreg);
				}
				if (bd & BD_RIGHT) {

					/*
					 * Draw inner line right side.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(wsp->iw_ab.r_c.p_x - Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(s1, cmdreg);
					AWTCMD(Aline(AR_DCON, COL_01, OPM_RPL), cmdreg);
					AWTCMD(wsp->iw_ab.r_c.p_x - Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(s2, cmdreg);
					AWTCMD(Dot(AR_DCON, COL_01, OPM_RPL), cmdreg);
				}

				s1 = wsp->iw_ab.r_o.p_x + DOUTBLINE;
				if (bd & BD_LEFT) {
					s1 += Gv_hw.fg_dinbln - DOUTBLINE;
				}
				s2 = wsp->iw_ab.r_c.p_x - DOUTBLINE;
				if (bd & BD_RIGHT) {
					s2 -= Gv_hw.fg_dinbln - DOUTBLINE;
				}
				if (bd & BD_DOWN) {

					/*
					 * Draw inner line lower side.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(s1, cmdreg);
					AWTCMD(wsp->iw_ab.r_o.p_y + Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(Aline(AR_DCON, COL_01, OPM_RPL), cmdreg);
					AWTCMD(s2, cmdreg);
					AWTCMD(wsp->iw_ab.r_o.p_y + Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(Dot(AR_DCON, COL_01, OPM_RPL), cmdreg);
				}
				if (bd & BD_UP) {

					/*
					 * Draw inner line upper side.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(s1, cmdreg);
					AWTCMD(wsp->iw_ab.r_c.p_y - Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(Aline(AR_DCON, COL_01, OPM_RPL), cmdreg);
					AWTCMD(s2, cmdreg);
					AWTCMD(wsp->iw_ab.r_c.p_y - Gv_hw.fg_dinbln, cmdreg);
					AWTCMD(Dot(AR_DCON, COL_01, OPM_RPL), cmdreg);
				}
			}

			/*
			 * Next window part.
			 */
			wrp++;
		}	/* while (--n >= 0) */

		/*
		 * Draw the border boxes.
		 */
		dspbox(wsp, left, right, down, up);
	}	/* if (wsp->iw_border != NOBORDER) */

	return;
}	/* end of v_drwbord() */



/*
 * Insert the different boxes in the border if it is an appropriate
 * border and the corresponding flags are set.
 */

static void
dspbox(wsp, left, right, down, up)
Register iwindow *wsp;		/* pointer to internal window status */
int		 left;		/* left side of area that may be affected */
int		 right;		/* right side of area that may be affected */
int		 down;		/* lower side of area that may be affected */
int		 up;		/* upper side of area that may be affected */
{
	Register struct	  boxactd *bxp;		/* pointer to box data */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  l;		/* abs. pos. of left part of box */
	Register	  int	  d;		/* lower part */
	Register	  int	  n;		/* counter */

	/*
	 * Set up background and foreground colours and pattern starting point.
	 */
	cmdreg = GCADDR();
	ACCWEMPTY();				/* wait until write FIFO empty */
	AWTCMD(Wpr(RN_CL0), cmdreg);		/* background colour */
	AWTCMD(wsp->iw_bcol, cmdreg);
	AWTCMD(Wpr(RN_CL1), cmdreg);		/* foreground colour */
	AWTCMD(wsp->iw_fcol, cmdreg);
	AWTCMD(Wpr(RN_PRC1), cmdreg);		/* pattern starting point */
	AWTCMD(Ptncoord(0, 0), cmdreg);

	n = BOXCOUNT;
	bxp = &Gv_boxdat[0];

	do {
		if (wsp->iw_bpres & bxp->ba_flags) {

			/*
			 * This box shall be displayed.
			 */
			l = bxp->ba_offs.p_x;
			if (l >= 0) {
				l += wsp->iw_ab.r_o.p_x;
			}
			else {
				l += wsp->iw_ab.r_c.p_x;
			}
			d = bxp->ba_offs.p_y;
			if (d >= 0) {
				d += wsp->iw_ab.r_o.p_y;
			}
			else {
				d += wsp->iw_ab.r_c.p_y;
			}
			d1box(wsp, l, bxp->ba_size.s_x, d, bxp->ba_size.s_y,
			      left, right, down, up, bxp->ba_srcp);
		}
		bxp++;		/* next box */
	} while (--n != 0);

	/*
	 * Display the visible part indicators.
	 * Note that this function sets a flag that says that the pattern
	 * parameters are not set up for any window so we do not need to do
	 * it here.
	 */
	v_dspind(wsp, left, right, down, up);

	return;
}	/* end of dspbox() */



/*
 * Display a box in a window (including the border).
 * The foreground and background colours and the pattern starting point are
 * supposed to have been set up.
 * See the file globals.h for a description of the format of the bitmap.
 */

static void
d1box(wsp, l, xsize, d, ysize, left, right, down, up, bmp)
Register iwindow *wsp;		/* pointer to internal window status */
Register int	 l;		/* left side of box */
int		 xsize;		/* width of box */
int		 d;		/* lower side of box */
int		 ysize;		/* height of box */
int		 left;		/* left side of area that may be affected */
int		 right;		/* right side of area that may be affected */
int		 down;		/* lower side of area that may be affected */
int		 up;		/* upper side of area that may be affected */
Register word	 *bmp;		/* pointer to bitmap for box */
{
	Register	  int	  tmp;		/* temporary */
	Register	  int	  ystmp1;	/* temporary y size */
	Register	  int	  ystmp2;	/* temporary y size */
	Register	  int	  xstmp;	/* temporary x size */
	Register	  int	  lowtmp;	/* temporary low side */
	pix_d			  x1;		/* clipping area, lower left - x */
	pix_d			  y1;		/* clipping area, lower left - y */
	pix_d			  x2;		/* clipping area, upper right - x */
	pix_d			  y2;		/* clipping area, upper right - y */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	cmdreg = GCADDR();

	while (xsize > 0) {
		xstmp = xsize;
		if (xstmp > PRAMWIDTH) {
			xstmp = PRAMWIDTH;
		}
		lowtmp = d;
		ystmp2 = ysize;
		while (ystmp2 > 0) {
			ystmp1 = ystmp2;
			if (ystmp1 > PRAMHEIGHT) {
				ystmp1 = PRAMHEIGHT;
			}

			/*
			 * Set up current pattern pointer and pattern end
			 * point.
			 */
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
			AWTCMD(Ptncoord(0, 0), cmdreg);
			AWTCMD(Wpr(RN_PRC2), cmdreg);	/* pattern end pointer */
			AWTCMD(Ptncoord(xstmp - 1, ystmp1 - 1), cmdreg);

			/*
			 * Load the pattern RAM.
			 */
			v_wptnram(0, ystmp1, bmp);
			bmp += ystmp1;

			/*
			 * Now go through all the window parts and execute a
			 * PTN command in each of them.
			 */
			tmp = Gv_rcnt[wsp->iw_wn];
			wrp = Gv_wpp[wsp->iw_wn];

			while (--tmp >= 0) {
				if ((x1 = wrp->wp_b.r_o.p_x) < (pix_d)left) {
					x1 = left;
				}
				if ((y1 = wrp->wp_b.r_o.p_y) < (pix_d)down) {
					y1 = down;
				}
				if ((x2 = wrp->wp_b.r_c.p_x) > (pix_d)right) {
					x2 = right;
				}
				if ((y2 = wrp->wp_b.r_c.p_y) > (pix_d)up) {
					y2 = up;
				}
				if (x1 <= x2 && y1 <= y2) {

					/*
					 * Set up the clipping area.
					 */
					ACCWEMPTY();
					AWTCMD(Wpr(RN_ADR0), cmdreg);	/* min x */
					AWTCMD(x1, cmdreg);
					AWTCMD(Wpr(RN_ADR1), cmdreg);	/* min y */
					AWTCMD(y1, cmdreg);
					AWTCMD(Wpr(RN_ADR2), cmdreg);	/* max x */
					AWTCMD(x2, cmdreg);
					AWTCMD(Wpr(RN_ADR3), cmdreg);	/* max y */
					AWTCMD(y2, cmdreg);

					/*
					 * Execute a PTN command.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(l, cmdreg);
					AWTCMD(lowtmp, cmdreg);
					AWTCMD(Ptn(SL_NO, SD_RU, AR_DCON, COL_01, OPM_RPL), cmdreg);
					AWTCMD(Ptnsize(xstmp - 1, ystmp1 - 1), cmdreg);
				}

				/*
				 * Next window part.
				 */
				wrp++;
			}

			/*
			 * Update low side and remaining height.
			 */
			ystmp2 -= ystmp1;
			lowtmp += ystmp1;
		}	/* while (ystmp2 > 0) */

		/*
		 * Update left side and remaining width.
		 */
		xsize -= xstmp;
		l += xstmp;
	}	/* while (xsize > 0) */

	return;
}	/* end of d1box() */
