/* dspind.c */

/*
 * Display the visible part indicators.
 */

/* 1986-01-26, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_dspind()
 *	v_dsphind()
 *	v_dspvind()
 *	fillsup()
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
static	void	fillsup(iwindow *, int, int, int, int, int, int, int, int);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	fillsup();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Display both the horizontal and the vertical indicator.
 */

void
v_dspind(wsp, left, right, down, up)
Register iwindow *wsp;	/* pointer to window status */
int		 left;	/* left side of area that may be affected */
int		 right;	/* right side of area that may be affected */
int		 down;	/* lower side of area that may be affected */
int		 up;	/* upper side of area that may be affected */
{
	Register int	center;		/* center of indicator */
	int		size;		/* half the size of the indicator */

	/*
	 * The horizontal indicator.
	 */
	center = v_hviloc(wsp, &size);
	v_dsphind(wsp, center, size, left, right, down, up);

	/*
	 * The vertical indicator.
	 */
	center = v_vviloc(wsp, &size);
	v_dspvind(wsp, center, size, left, right, down, up);

	return;
}	/* end of v_dspind() */



/*
 * Display the horizontal indicator.
 */

void
v_dsphind(wsp, center, size, x1, x2, y1, y2)
Register iwindow *wsp;		/* pointer to internal window status */
int		 center;	/* the center of the indicator */
int		 size;		/* half the size of the indicator */
int		 x1;		/* left side of area the may be affected */
int		 x2;		/* right side of area the may be affected */
int		 y1;		/* lower side of area the may be affected */
int		 y2;		/* upper side of area the may be affected */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	ileft;		/* left side of indicator */
	Register	  int	iright;		/* right side of indicator */
	Register	  int	left;		/* left side of the border part containing indicator */
	Register	  int	down;		/* lower side */
	Register	  int	up;		/* upper side */
	Register	  int	wsize;		/* total size of border part containing indicator */

	if (wsp->iw_bpres & BXI_HIND) {
		cmdreg = GCADDR();

		/*
		 * The whole virtual screen is not visible in the x direction
		 * and the lower side of the border is a double lines border.
		 */
		wsize = wsp->iw_bwsiz.s_x - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
		left = wsp->iw_ab.r_o.p_x + (unsigned)Gv_hw.fg_2dlbw / 2 + Gv_hw.fg_usr.cf_lbsz + 1;
		down = wsp->iw_ab.r_o.p_y + DOUTBLINE + 1;
		up = down + Gv_hw.fg_usr.cf_brdw - 1;
		ileft = left + center;
		iright = ileft + size;
		ileft -= size;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);
		AWTCMD(wsp->iw_bcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);
		AWTCMD(wsp->iw_fcol, cmdreg);
		AWTCMD(Wpr(RN_PRC1), cmdreg);	/* pattern RAM start */
		AWTCMD(Ptncoord(0, 0), cmdreg);
		AWTCMD(Wpr(RN_PRC2), cmdreg);	/* pattern RAM end */
		AWTCMD(Ptncoord(15 - 1, 3 - 1), cmdreg);
		ACCWEMPTY();
		AWTCMD(Wptn(0), cmdreg);
		AWTCMD(3, cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(0x4924, cmdreg);
		AWTCMD(0, cmdreg);

		/*
		 * Draw the left side of the shaded area.
		 */
		fillsup(wsp, left, ileft, down, up, x1, x2, y1, y2);

		/*
		 * Draw the right side of the shaded area.
		 */
		fillsup(wsp, left + wsize - 1, iright, down, up, x1, x2, y1, y2);

		ACCWEMPTY();
		AWTCMD(Wpr(RN_PRC2), cmdreg);	/* pattern RAM end */
		AWTCMD(Ptncoord(PRAMWIDTH - 1, 1 - 1), cmdreg);

		/*
		 * Draw the indicator.
		 */
		fillsup(wsp, ileft, iright, down, up, x1, x2, y1, y2);

		/*
		 * Draw to vertical lines delimiting the indicator.
		 */
		ACCWEMPTY();
		AWTCMD(Wptn(0), cmdreg);
		AWTCMD(1, cmdreg);
		AWTCMD(~0, cmdreg);
		fillsup(wsp, ileft, ileft, down, up, x1, x2, y1, y2);
		fillsup(wsp, iright, iright, down, up, x1, x2, y1, y2);
	}

	return;
}	/* end of v_dsphind() */



/*
 * Display the vertical indicator.
 */

void
v_dspvind(wsp, center, size, x1, x2, y1, y2)
Register iwindow *wsp;		/* pointer to internal window status */
int		 center;	/* the center of the indicator */
int		 size;		/* half the size of the indicator */
int		 x1;		/* left side of area the may be affected */
int		 x2;		/* right side of area the may be affected */
int		 y1;		/* lower side of area the may be affected */
int		 y2;		/* upper side of area the may be affected */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	idown;		/* lower side of indicator */
	Register	  int	iup;		/* upper side of indicator */
	Register	  int	left;		/* left side of the border part containing indicator */
	Register	  int	right;		/* right side */
	Register	  int	down;		/* lower side */
	Register	  int	wsize;		/* total size of border part containing indicator */

	if (wsp->iw_bpres & BXI_VIND) {
		cmdreg = GCADDR();

		/*
		 * The whole virtual screen is not visible in the y direction
		 * and the right side of the border is a double lines border.
		 */
		wsize = wsp->iw_bwsiz.s_y - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
		down = wsp->iw_ab.r_o.p_y + (unsigned)Gv_hw.fg_2dlbw / 2 + Gv_hw.fg_usr.cf_lbsz + 1;
		right = wsp->iw_ab.r_c.p_x - (DOUTBLINE + 1);
		left = right - Gv_hw.fg_usr.cf_brdw + 1;
		idown = down + center;
		iup = idown + size;
		idown -= size;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);
		AWTCMD(wsp->iw_bcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);
		AWTCMD(wsp->iw_fcol, cmdreg);
		AWTCMD(Wpr(RN_PRC1), cmdreg);	/* pattern RAM start */
		AWTCMD(Ptncoord(0, 0), cmdreg);
		AWTCMD(Wpr(RN_PRC2), cmdreg);	/* pattern RAM end */
		AWTCMD(Ptncoord(15 - 1, 3 - 1), cmdreg);
		ACCWEMPTY();
		AWTCMD(Wptn(0), cmdreg);
		AWTCMD(3, cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(0x4924, cmdreg);
		AWTCMD(0, cmdreg);

		/*
		 * Draw the lower side of the shaded area.
		 */
		fillsup(wsp, left, right, down, idown, x1, x2, y1, y2);

		/*
		 * Draw the upper side of the shaded area.
		 */
		fillsup(wsp, left, right, down + wsize - 1, iup, x1, x2, y1, y2);

		ACCWEMPTY();
		AWTCMD(Wpr(RN_PRC2), cmdreg);	/* pattern RAM end */
		AWTCMD(Ptncoord(PRAMWIDTH - 1, 1 - 1), cmdreg);

		/*
		 * Draw the indicator.
		 */
		fillsup(wsp, left, right, idown, iup, x1, x2, y1, y2);

		/*
		 * Draw two horizontal lines delimiting the indicator.
		 */
		ACCWEMPTY();
		AWTCMD(Wptn(0), cmdreg);
		AWTCMD(1, cmdreg);
		AWTCMD(~0, cmdreg);
		fillsup(wsp, left, right, idown, idown, x1, x2, y1, y2);
		fillsup(wsp, left, right, iup, iup, x1, x2, y1, y2);
	}

	return;
}	/* end of v_dspvind() */



/*
 * Support function used to draw the visible indicators.
 * This function fills the specified area inside a border with the pattern
 * currently in the pattern RAM.
 */

static void
fillsup(wsp, left, right, down, up, x1, x2, y1, y2)
iwindow	*wsp;		/* pointer to internal window status */
int	left;		/* left side of area to fill */
int	right;		/* right side of area to fill */
int	down;		/* lower side of area to fill */
int	up;		/* upper side of area to fill */
int	x1;		/* left side of area the may be affected */
int	x2;		/* right side of area the may be affected */
int	y1;		/* lower side of area the may be affected */
int	y2;		/* upper side of area the may be affected */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register	  int	  n;		/* number of window parts */
	Register	  pix_d	  wx1;		/* clipping area, lower left - x */
	Register	  pix_d	  wy1;		/* clipping area, lower left - y */
	Register	  pix_d	  wx2;		/* clipping area, upper right - x */
	Register	  pix_d	  wy2;		/* clipping area, upper right - y */

	wrp = Gv_wpp[wsp->iw_wn];
	n = Gv_rcnt[wsp->iw_wn];
	cmdreg = GCADDR();

	while (--n >= 0) {
		if ((wx1 = wrp->wp_b.r_o.p_x) < (pix_d)x1) {
			wx1 = x1;
		}
		if ((wy1 = wrp->wp_b.r_o.p_y) < (pix_d)y1) {
			wy1 = y1;
		}
		if ((wx2 = wrp->wp_b.r_c.p_x) > (pix_d)x2) {
			wx2 = x2;
		}
		if ((wy2 = wrp->wp_b.r_c.p_y) > (pix_d)y2) {
			wy2 = y2;
		}
		if (wx1 <= wx2 && wy1 <= wy2) {

			/*
			 * Set up the clipping area.
			 */
			ACCWEMPTY();
			AWTCMD(Wpr(RN_ADR0), cmdreg);		/* x min */
			AWTCMD(wx1, cmdreg);
			AWTCMD(Wpr(RN_ADR1), cmdreg);		/* y min */
			AWTCMD(wy1, cmdreg);
			AWTCMD(Wpr(RN_ADR2), cmdreg);		/* x max */
			AWTCMD(wx2, cmdreg);
			AWTCMD(Wpr(RN_ADR3), cmdreg);		/* y max */
			AWTCMD(wy2, cmdreg);
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);		/* current pattern pointer */
			AWTCMD(Ptncoord(0, 0), cmdreg);

			/*
			 * Now fill the area.
			 */
			AWTCMD(Amove(), cmdreg);
			AWTCMD(left, cmdreg);
			AWTCMD(down, cmdreg);
			AWTCMD(Afrct(AR_DCON, COL_01, OPM_RPL), cmdreg);
			AWTCMD(right, cmdreg);
			AWTCMD(up, cmdreg);
		}
		wrp++;
	}

	return;
}	/* end of fillsup() */
