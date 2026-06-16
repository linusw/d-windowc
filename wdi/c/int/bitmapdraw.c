/* bitmapdraw.c */

/*
 * This file contains routines to support drawing in windows and their
 * corresponding virtual bitmap.
 */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_bmfirst()
 *	v_bmnext()
 *	v_bmuscr()
 *	v_bmupd1()
 *	nxtarea()
 *	v_bmuwa()
 *	setupwa()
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
static	int	nxtarea(/* void */);
static	void	setupwa(register iwindow *);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	int	nxtarea();
static	void	setupwa();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Prepare for drawing in a window and the bitmap save area.
 * This function automatically limits the given area to the clipping area for
 * the window.
 * Returns YES if the drawing shall be performed, otherwise NO (i.e. the
 * given area when limited by the clipping area is empty).
 * This function may set up just one part of the given area for drawing. In
 * such a case the clipping region of the ACRTC will be set accordingly.
 */

int
v_bmfirst(wsp, left, right, down, up)
Register iwindow *wsp;		/* pointer to internal window status */
Register int	 left;		/* left or right relative side of area */
Register int	 right;		/* left or right relative side of area */
Register int	 down;		/* lower or upper relative side of area */
Register int	 up;		/* lower or upper relative side of area */
{
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  tmp;		/* temporary */

	/*
	 * Swap sides if necessary.
	 */
	if (left > right) {
		tmp = left;
		left = right;
		right = tmp;
	}
	if (down > up) {
		tmp = down;
		down = up;
		up = tmp;
	}

	/*
	 * Limit to the clipping area.
	 */
	if ((pix_d)left < wsp->iw_clar.r_o.p_x) {
		left = wsp->iw_clar.r_o.p_x;
	}
	if ((pix_d)right > wsp->iw_clar.r_c.p_x) {
		right = wsp->iw_clar.r_c.p_x;
	}
	if ((pix_d)down < wsp->iw_clar.r_o.p_y) {
		down = wsp->iw_clar.r_o.p_y;
	}
	if ((pix_d)up > wsp->iw_clar.r_c.p_y) {
		up = wsp->iw_clar.r_c.p_y;
	}

	if (left > right || down > up) {
		return(NO);	/* the area is empty */
	}

	busp = &Gv_bmu;

	/*
	 * Clear flag saying that the work area is used.
	 */
	busp->bm_flags &= ~BM_WAUSED;

	/*
	 * Save the coordinates of the given area.
	 */
	busp->bm_oarea.r_o.p_x = left;
	busp->bm_oarea.r_c.p_x = right;
	busp->bm_oarea.r_o.p_y = down;
	busp->bm_oarea.r_c.p_y = up;

	/*
	 * Compute the absolute coordinates of the given area.
	 */
	busp->bm_absarea.r_o.p_x = left + wsp->iw_vir.r_o.p_x;
	busp->bm_absarea.r_c.p_x = right + wsp->iw_vir.r_o.p_x;
	busp->bm_absarea.r_o.p_y = down + wsp->iw_vir.r_o.p_y;
	busp->bm_absarea.r_c.p_y = up + wsp->iw_vir.r_o.p_y;

	busp->bm_wrp = Gv_wpp[wsp->iw_wn];
	busp->bm_npart = Gv_rcnt[wsp->iw_wn];

	if ((wsp->iw_flags & W_SBMAP) == 0) {

		/*
		 * The bitmap is not saved. Perform the drawing for all parts
		 * of the window.
		 * Compute appropriate values to add to the graphic cursor
		 * position.
		 */
		busp->bm_offs = wsp->iw_vir.r_o;

		return(nxtarea());
	}

	/*
	 * Compute the left and right coordinates aligned to whole words.
	 */
	busp->bm_lalign = WHOLEWORD(left);
	busp->bm_ralign = WHOLEWORD(right) + Gv_hw.fg_ppw - 1;
	busp->bm_alalign = busp->bm_lalign + wsp->iw_vir.r_o.p_x;
	busp->bm_aralign = busp->bm_ralign + wsp->iw_vir.r_o.p_x;

	cmdreg = GCADDR();

	if ((wsp->iw_flags & W_OVRLP) == 0 &&
	    wsp->iw_anb.r_o.p_x <= busp->bm_alalign &&
	    wsp->iw_anb.r_c.p_x >= busp->bm_aralign &&
	    wsp->iw_anb.r_o.p_y <= busp->bm_absarea.r_o.p_y &&
	    wsp->iw_anb.r_c.p_y >= busp->bm_absarea.r_c.p_y) {

		/*
		 * We can write directly to the window on the screen.
		 * Set up appropriate values to add to the graphic cursor
		 * position.
		 */
		busp->bm_offs = wsp->iw_vir.r_o;

		/*
		 * Set up the clipping area.
		 */
		busp->bm_cliparea = busp->bm_absarea;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
		AWTCMD(busp->bm_absarea.r_o.p_x, cmdreg);
		AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
		AWTCMD(busp->bm_absarea.r_o.p_y, cmdreg);
		AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
		AWTCMD(busp->bm_absarea.r_c.p_x, cmdreg);
		AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
		AWTCMD(busp->bm_absarea.r_c.p_y, cmdreg);
		ACCWEMPTY();
		AWTCMD(Rmove(), cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(0, cmdreg);

		if ((wsp->iw_stat & BMNUPD) == 0) {

			/*
			 * The saved bitmap is up to date.
			 */
			wsp->iw_mod.r_o.p_x = busp->bm_lalign;
			wsp->iw_mod.r_c.p_x = busp->bm_ralign;
			wsp->iw_mod.r_o.p_y = down;
			wsp->iw_mod.r_c.p_y = up;

			/*
			 * Set saved bitmap not updated flag.
			 */
			wsp->iw_stat |= BMNUPD;
		}
		else {

			/*
			 * The saved bitmap is not up to date.
			 */
			if (busp->bm_lalign < wsp->iw_mod.r_o.p_x) {
				wsp->iw_mod.r_o.p_x = busp->bm_lalign;
			}
			if (busp->bm_ralign > wsp->iw_mod.r_c.p_x) {
				wsp->iw_mod.r_c.p_x = busp->bm_ralign;
			}
			if ((pix_d)down < wsp->iw_mod.r_o.p_y) {
				wsp->iw_mod.r_o.p_y = down;
			}
			if ((pix_d)up > wsp->iw_mod.r_c.p_y) {
				wsp->iw_mod.r_c.p_y = up;
			}
		}

		/*
		 * Set the number of areas the drawing operation must be
		 * divided into and also the current area.
		 */
		busp->bm_rows = busp->bm_cols = 1;
		busp->bm_crow = busp->bm_ccol = 1;
	}

	/*
	 * We could not draw directly into the window. Check if the work area
	 * already contains the area to be modified.
	 */
	else if (busp->bm_wn == wsp->iw_wn && (wsp->iw_stat & BMNUPD) == 0 &&
		 (pix_d)left >= busp->bm_vsarea.r_o.p_x &&
		 (pix_d)down >= busp->bm_vsarea.r_o.p_y &&
		 (pix_d)right <= busp->bm_vsarea.r_c.p_x &&
		 (pix_d)up <= busp->bm_vsarea.r_c.p_y) {

		/*
		 * The virtual screen area is already in the work area.
		 * Set appropriate values to add to the graphic cursor
		 * position.
		 */
		busp->bm_offs.p_x = Gv_hw.fg_usr.cf_wrk.r_o.p_x - busp->bm_vsarea.r_o.p_x;
		busp->bm_offs.p_y = Gv_hw.fg_usr.cf_wrk.r_o.p_y - busp->bm_vsarea.r_o.p_y;

		/*
		 * Set the clipping area.
		 */
		busp->bm_cliparea.r_o.p_x = busp->bm_offs.p_x + left;
		busp->bm_cliparea.r_o.p_y = busp->bm_offs.p_y + down;
		busp->bm_cliparea.r_c.p_x = busp->bm_offs.p_x + right;
		busp->bm_cliparea.r_c.p_y = busp->bm_offs.p_y + up;
		ACCWEMPTY();
		AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
		AWTCMD(busp->bm_cliparea.r_o.p_x, cmdreg);
		AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
		AWTCMD(busp->bm_cliparea.r_o.p_y, cmdreg);
		AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
		AWTCMD(busp->bm_cliparea.r_c.p_x, cmdreg);
		AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
		AWTCMD(busp->bm_cliparea.r_c.p_y, cmdreg);
		ACCWEMPTY();
		AWTCMD(Rmove(), cmdreg);
		AWTCMD(0, cmdreg);
		AWTCMD(0, cmdreg);

		/*
		 * Set the number of areas the drawing operation must be
		 * divided into and also the current area.
		 */
		busp->bm_rows = busp->bm_cols = 1;
		busp->bm_crow = busp->bm_ccol = 1;

		/*
		 * Set flag saying that the work area is used.
		 */
		busp->bm_flags |= BM_WAUSED;
	}
	else {

		/*
		 * We need to copy the bitmap in chunks from the bitmap save
		 * area to the work area.
		 * First check if we have to copy the old contents of the work
		 * area to a bitmap save area.
		 */
		v_bmuwa();

		/*
		 * Check if the bitmap save area for the window is updated.
		 */
		if (wsp->iw_stat & BMNUPD) {
			wsp->iw_stat &= ~BMNUPD;

			/*
			 * If the pixels in the window on the screen are not
			 * aligned compared to the bitmap save area we have to
			 * align them. This is done by copying the window area
			 * (perhaps in chunks) to the work area, and from the
			 * work area copy the bitmap to the CPU memory.
			 */
			v_ftocalgn(wsp, wsp->iw_mod.r_o.p_x, wsp->iw_mod.r_c.p_x,
				   wsp->iw_mod.r_o.p_y, wsp->iw_mod.r_c.p_y,
				   wsp->iw_mod.r_o.p_x + wsp->iw_vir.r_o.p_x,
				   wsp->iw_mod.r_o.p_y + wsp->iw_vir.r_o.p_y);
		}

		/*
		 * Compute the number of areas we have to divide the area into.
		 */
		busp->bm_cols = (busp->bm_ralign - busp->bm_lalign + 1 +
		                 Gv_hw.fg_usr.cf_wrk.r_s.s_x - 1) / Gv_hw.fg_usr.cf_wrk.r_s.s_x;
		busp->bm_rows = (up - down + 1 + Gv_hw.fg_usr.cf_wrk.r_s.s_y - 1) /
				Gv_hw.fg_usr.cf_wrk.r_s.s_y;

		/*
		 * Start with the first area.
		 */
		busp->bm_crow = busp->bm_ccol = 1;

		/*
		 * Now set up the first work area.
		 */
		busp->bm_vsarea.r_o.p_x = busp->bm_lalign;
		if (busp->bm_cols > 1) {
			busp->bm_vsarea.r_c.p_x = busp->bm_vsarea.r_o.p_x + Gv_hw.fg_wrkm1.s_x;
		}
		else {
			busp->bm_vsarea.r_c.p_x = busp->bm_ralign;
		}
		busp->bm_vsarea.r_o.p_y = down;
		if (busp->bm_rows > 1) {
			busp->bm_vsarea.r_c.p_y = busp->bm_vsarea.r_o.p_y + Gv_hw.fg_wrkm1.s_y;
		}
		else {
			busp->bm_vsarea.r_c.p_y = up;
		}

		/*
		 * Set up the work area.
		 */
		setupwa(wsp);

		/*
		 * Remember the window number of the contents in the work area.
		 */
		busp->bm_wn = wsp->iw_wn;

		/*
		 * Set flag saying that the work area is used.
		 */
		busp->bm_flags |= BM_WAUSED;
	}

	return(YES);
}	/* end of v_bmfirst() */



/*
 * This function sets up for the next area to draw in when drawing in a
 * window.
 * Returns YES if drawing shall be performed, otherwise NO.
 * To obtain the first area to draw in the v_bmfirst() function must be used.
 */

int
v_bmnext(wsp)
Register iwindow *wsp;		/* pointer to internal window status */
{
	Register struct	bmustat	*busp;	/* pointer to drawing status */

	if ((wsp->iw_flags & W_SBMAP) == 0) {

		/*
		 * The bitmap is not saved.
		 */
		return(nxtarea());
	}

	busp = &Gv_bmu;

	/*
	 * Check if anything left.
	 */
	if (busp->bm_ccol == busp->bm_cols && busp->bm_crow == busp->bm_rows) {
		return(NO);	/* the drawing is ready */
	}

	/*
	 * Save the contents of the work area.
	 */
	v_frametocpu(wsp, busp->bm_vsarea.r_o.p_x, busp->bm_vsarea.r_c.p_x,
		busp->bm_vsarea.r_o.p_y, busp->bm_vsarea.r_c.p_y,
		Gv_hw.fg_usr.cf_wrk.r_o.p_x, Gv_hw.fg_usr.cf_wrk.r_o.p_y);

	/*
	 * The next area.
	 */
	if (++(busp->bm_ccol) <= busp->bm_cols) {
		busp->bm_vsarea.r_o.p_x = busp->bm_vsarea.r_c.p_x + 1;
	}
	else {
		busp->bm_ccol = 1;
		busp->bm_vsarea.r_o.p_x = busp->bm_lalign;
		busp->bm_crow++;	/* next area row */
		busp->bm_vsarea.r_o.p_y = busp->bm_vsarea.r_c.p_y + 1;
		if (busp->bm_crow < busp->bm_rows) {
			busp->bm_vsarea.r_c.p_y = busp->bm_vsarea.r_o.p_y + Gv_hw.fg_wrkm1.s_y;
		}
		else {
			busp->bm_vsarea.r_c.p_y = busp->bm_oarea.r_c.p_y;
		}
	}

	if (busp->bm_ccol < busp->bm_cols) {
		busp->bm_vsarea.r_c.p_x = busp->bm_vsarea.r_o.p_x + Gv_hw.fg_wrkm1.s_x;
	}
	else {
		busp->bm_vsarea.r_c.p_x = busp->bm_ralign;
	}

	/*
	 * Set up the work area.
	 */
	setupwa(wsp);

	return(YES);
}	/* end of v_bmnext() */



/*
 * Copy the contents of the work area out in the window on the screen (if the
 * work area is being used).
 */

void
v_bmuscr(wsp)
Register iwindow *wsp;	/* pointer to internal window status */
{
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  tmpleft;	/* temporary left side */
	Register	  int	  tmpright;	/* temporary right side */
	Register	  int	  tmpdown;	/* temporary lower side */
	Register	  int	  tmpup;	/* temporary upper side */
	Register	  int	  left;		/* left side of contents in work area */
	Register	  int	  right;	/* right side */
	int			  down;		/* lower side */
	int			  up;		/* upper side */
	int			  n;		/* number of window parts */

	busp = &Gv_bmu;
	if (busp->bm_flags & BM_WAUSED) {

		/*
		 * The work area is being used.
		 */
		left = busp->bm_vsarea.r_o.p_x + wsp->iw_vir.r_o.p_x;
		right = busp->bm_vsarea.r_c.p_x + wsp->iw_vir.r_o.p_x;
		down = busp->bm_vsarea.r_o.p_y + wsp->iw_vir.r_o.p_y;
		up = busp->bm_vsarea.r_c.p_y + wsp->iw_vir.r_o.p_y;

		wrp = busp->bm_wrp;
		n = busp->bm_npart;
		cmdreg = GCADDR();

		while (--n >= 0) {
			if (wrp->wp_flg & B_NOTEMPTY) {

				/*
				 * This rectangle is not empty.
				 */
				tmpleft = wrp->wp_nb.r_o.p_x;
				if (tmpleft < left) {
					tmpleft = left;
				}
				tmpright = wrp->wp_nb.r_c.p_x;
				if (tmpright > right) {
					tmpright = right;
				}
				tmpdown = wrp->wp_nb.r_o.p_y;
				if (tmpdown < down) {
					tmpdown = down;
				}
				tmpup = wrp->wp_nb.r_c.p_y;
				if (tmpup > up) {
					tmpup = up;
				}
				if (tmpleft <= tmpright && tmpdown <= tmpup) {

					/*
					 * The received area is not empty.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(tmpleft, cmdreg);
					AWTCMD(tmpdown, cmdreg);
					AWTCMD(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
					AWTCMD(Gv_hw.fg_usr.cf_wrk.r_o.p_x + tmpleft - left, cmdreg);
					AWTCMD(Gv_hw.fg_usr.cf_wrk.r_o.p_y + tmpdown - down, cmdreg);
					AWTCMD(tmpright - tmpleft, cmdreg);
					AWTCMD(tmpup - tmpdown, cmdreg);
				}
			}

			/*
			 * Next window part.
			 */
			wrp++;
		}
	}

	return;
}	/* end of v_bmuscr() */



/*
 * Update the bitmap save area for the specified window if drawing has been
 * done directly in the window without updating the bitmap save area.
 */

void
v_bmupd1(wsp)
Register iwindow *wsp;	/* pointer to internal window status */
{
	if (wsp->iw_stat & BMNUPD) {
		wsp->iw_stat &= ~BMNUPD;
		if (Gv_bmu.bm_wn == wsp->iw_wn) {

			/*
			 * First update the bitmap save area with the possible
			 * contents of the work area.
			 */
			v_bmuwa();
		}

		/*
		 * If the pixels in the window on the screen are not aligned
		 * compared to the bitmap save area we have to align them.
		 * This is done by copying the window area (perhaps in chunks)
		 * to the work area, and from the work area copy the bitmap to
		 * the CPU memory.
		 */
		v_ftocalgn(wsp, wsp->iw_mod.r_o.p_x, wsp->iw_mod.r_c.p_x,
			   wsp->iw_mod.r_o.p_y, wsp->iw_mod.r_c.p_y,
			   wsp->iw_mod.r_o.p_x + wsp->iw_vir.r_o.p_x,
			   wsp->iw_mod.r_o.p_y + wsp->iw_vir.r_o.p_y);
	}

	return;
}	/* end of v_bmupd1() */



/*
 * This function founds the next area when making drawing operations into
 * a window whose bitmap is not saved.
 * The function sets up an appropriate clipping area.
 * YES is returned if there are any more area, otherwise no.
 */

static int
nxtarea()
{
	Register struct	  bmustat *busp;	/* pointer to bitmap update status */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  pix_d	  left;		/* left side af area */
	Register	  pix_d	  right;	/* right side of area */
	Register	  pix_d	  down;		/* lower side af area */
	Register	  pix_d	  up;		/* upper side of area */

	busp = &Gv_bmu;
	wrp = busp->bm_wrp;
	cmdreg = GCADDR();

	while (--(busp->bm_npart) >= 0) {
		if (wrp->wp_flg & B_NOTEMPTY) {

			/*
			 * This window part is not empty.
			 * Compute which area of it is inside the specified
			 * area.
			 */
			left = wrp->wp_nb.r_o.p_x;
			if (left < busp->bm_absarea.r_o.p_x) {
				left = busp->bm_absarea.r_o.p_x;
			}
			right = wrp->wp_nb.r_c.p_x;
			if (right > busp->bm_absarea.r_c.p_x) {
				right = busp->bm_absarea.r_c.p_x;
			}
			down = wrp->wp_nb.r_o.p_y;
			if (down < busp->bm_absarea.r_o.p_y) {
				down = busp->bm_absarea.r_o.p_y;
			}
			up = wrp->wp_nb.r_c.p_y;
			if (up > busp->bm_absarea.r_c.p_y) {
				up = busp->bm_absarea.r_c.p_y;
			}

			if (left <= right && down <= up) {

				/*
				 * Save window part pointer.
				 */
				busp->bm_wrp = wrp + 1;

				/*
				 * Set up this area as clipping area.
				 */
				busp->bm_cliparea.r_o.p_x = left;
				busp->bm_cliparea.r_o.p_y = down;
				busp->bm_cliparea.r_c.p_x = right;
				busp->bm_cliparea.r_c.p_y = up;
				ACCWEMPTY();
				AWTCMD(Wpr(RN_ADR0), cmdreg);	/* min x */
				AWTCMD(left, cmdreg);
				AWTCMD(Wpr(RN_ADR1), cmdreg);	/* min y */
				AWTCMD(down, cmdreg);
				AWTCMD(Wpr(RN_ADR2), cmdreg);	/* max x */
				AWTCMD(right, cmdreg);
				AWTCMD(Wpr(RN_ADR3), cmdreg);	/* max y */
				AWTCMD(up, cmdreg);
				ACCWEMPTY();
				AWTCMD(Rmove(), cmdreg);
				AWTCMD(0, cmdreg);
				AWTCMD(0, cmdreg);

				return(YES);
			}
		}
		wrp++;		/* next window part */
	}

	/*
	 * No more areas left.
	 */
	return(NO);
}	/* end of nxtarea() */



/*
 * Copy the work area to the virtual bitmap save area for the corresponding
 * window if it has not been done before.
 */

void
v_bmuwa()
{
	Register struct	bmustat	*busp;	/* pointer to drawing status */

	busp = &Gv_bmu;
	if (busp->bm_flags & BM_WAMOD) {
		v_frametocpu((iwindow *)m_find(MR_WINDOW, busp->bm_wn),
			busp->bm_vsarea.r_o.p_x, busp->bm_vsarea.r_c.p_x,
			busp->bm_vsarea.r_o.p_y, busp->bm_vsarea.r_c.p_y,
			Gv_hw.fg_usr.cf_wrk.r_o.p_x, Gv_hw.fg_usr.cf_wrk.r_o.p_y);
		busp->bm_flags &= ~BM_WAMOD;
	}

	return;
}	/* end of v_bmuwa() */



/*
 * This function sets up the work area when drawing in a window.
 * It uses the values in the 'Gv_bmu' structure when deciding which area to
 * put in the work area.
 */

static void
setupwa(wsp)
iwindow	*wsp;		/* pointer to internal window status for window to draw in */
{
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register struct	  iconfig *hwp;		/* pointer to hardware-dependent things */

	busp = &Gv_bmu;
	hwp = &Gv_hw;

	/*
	 * Compute appropriate values to add to the graphic cursor
	 * position.
	 */
	busp->bm_offs.p_x = hwp->fg_usr.cf_wrk.r_o.p_x - busp->bm_vsarea.r_o.p_x;
	busp->bm_offs.p_y = hwp->fg_usr.cf_wrk.r_o.p_y - busp->bm_vsarea.r_o.p_y;

	/*
	 * Copy the contents of the bitmap save area to the work area.
	 */
	v_cputoframe(wsp, busp->bm_vsarea.r_o.p_x, busp->bm_vsarea.r_c.p_x,
		busp->bm_vsarea.r_o.p_y, busp->bm_vsarea.r_c.p_y,
		hwp->fg_usr.cf_wrk.r_o.p_x, hwp->fg_usr.cf_wrk.r_o.p_y);

	/*
	 * Set up the clipping area.
	 */
	cmdreg = GCADDR();
	busp->bm_cliparea.r_o.p_x = hwp->fg_usr.cf_wrk.r_o.p_x;
	if (busp->bm_ccol == 1) {
		busp->bm_cliparea.r_o.p_x += busp->bm_oarea.r_o.p_x - busp->bm_lalign;
	}
	busp->bm_cliparea.r_o.p_y = hwp->fg_usr.cf_wrk.r_o.p_y;
	busp->bm_cliparea.r_c.p_x = hwp->fg_usr.cf_wrk.r_o.p_x + busp->bm_vsarea.r_c.p_x -
				    busp->bm_vsarea.r_o.p_x;
	if (busp->bm_ccol == busp->bm_cols) {
		busp->bm_cliparea.r_c.p_x += busp->bm_oarea.r_c.p_x - busp->bm_ralign;
	}
	busp->bm_cliparea.r_c.p_y = hwp->fg_usr.cf_wrk.r_o.p_y + busp->bm_vsarea.r_c.p_y -
				    busp->bm_vsarea.r_o.p_y;
	ACCWEMPTY();
	AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
	AWTCMD(busp->bm_cliparea.r_o.p_x, cmdreg);
	AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
	AWTCMD(busp->bm_cliparea.r_o.p_y, cmdreg);
	AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
	AWTCMD(busp->bm_cliparea.r_c.p_x, cmdreg);
	AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
	AWTCMD(busp->bm_cliparea.r_c.p_y, cmdreg);
	ACCWEMPTY();
	AWTCMD(Rmove(), cmdreg);
	AWTCMD(0, cmdreg);
	AWTCMD(0, cmdreg);

	/*
	 * Set the flag indicating that the work area has not been copied to
	 * bitmap save area.
	 */
	busp->bm_flags |= BM_WAMOD;

	return;
}	/* end of setupwa() */
