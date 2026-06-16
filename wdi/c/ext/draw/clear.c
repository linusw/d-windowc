/* clear.c */

/* 1986-02-25, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function clears the specified rectangle in the window currently drawn
 * into. If the window is a text window, the rectangle is rounded to whole
 * symbol boxes and the corresponding characters in the text save area are
 * replaced by spaces.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_clear(left, right, down, up)
int	left;		/* left side of the area to clear */
int	right;		/* right side of the area to clear */
int	down;		/* lower side of the area to clear */
int	up;		/* upper side of the area to clear */
{
	Register struct	bmustat	*busp;	/* pointer to drawing status */
	Register	iwindow *wsp;	/* pointer to internal window status */
	Register struct	txtsav	*sp;	/* pointer into text save area */
	int			*ip;	/* pointer to row indices */
	Register	int	fwidth;	/* symbol box width */
	Register	int	fheight;/* symbol box height */
	Register	int	rows;	/* number of text rows to clear */
	Register	int	cols;	/* number of text columns to clear */
	Register	int	tup;	/* temporary upper side (text) */

	wsp = Gv_draw.ds_wsp;

	/*
	 * Limit the rectangle to the virtual screen.
	 */
	if (left < 0) {
		left = 0;
	}
	if (down < 0) {
		down = 0;
	}
	if (right >= wsp->iw_vir.r_s.s_x) {
		right = wsp->iw_vir.r_s.s_x - 1;
	}
	if (up >= wsp->iw_vir.r_s.s_y) {
		up = wsp->iw_vir.r_s.s_y - 1;
	}

	if (left > right || down > up) {
		return(DRW_ERR);	/* illegal parameters */
	}

	if (wsp->iw_flags & W_STEXT) {

		/*
		 * Round to whole symbol boxes and fill the corresponding
		 * text save area with spaces.
		 */
		fwidth = wsp->iw_scsiz.s_x + 1;
		fheight = wsp->iw_scsiz.s_y + 1;
		left += (unsigned)fwidth / 2;
		left /= fwidth;
		right -= (unsigned)fwidth / 2;
		right /= fwidth;
		if (right >= wsp->iw_tsiz.s_x) {
			right = wsp->iw_tsiz.s_x - 1;
		}
		up = wsp->iw_vir.r_s.s_y - 1 - up;
		up += (unsigned)fheight / 2;
		up /= fheight;
		down = wsp->iw_vir.r_s.s_y - 1 - down;
		down -= (unsigned)fheight / 2;
		down /= fheight;
		if (down >= wsp->iw_tsiz.s_y) {
			down = wsp->iw_tsiz.s_y - 1;
		}
		if (left > right || up > down) {
			return(DRW_ERR);
		}

		/*
		 * Fill the corresponding text area with spaces.
		 */
		ip = (int *)m_find(MR_SAVTXT, wsp->iw_wn);
		rows = down - up;
		tup = up;
		do {
			sp = (struct txtsav *)((char *)ip + *(ip + tup++)) + left;
			cols = right - left;
			do {
				sp->ts_code = ' ';
				sp->ts_attr = 0;
				sp->ts_bcol = wsp->iw_cbcol;
				(sp++)->ts_fcol = wsp->iw_cfcol;
			} while (--cols >= 0);
		} while (--rows >= 0);

		/*
		 * Convert back to rounded pixel coordinates.
		 */
		left *= fwidth;
		right *= fwidth;
		right += wsp->iw_scsiz.s_x;
		down *= fheight;
		down += wsp->iw_scsiz.s_y;
		down = wsp->iw_vir.r_s.s_y - 1 - down;
		up *= fheight;
		up = wsp->iw_vir.r_s.s_y - 1 - up;
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Clear the area in the frame buffer and if appropriate in the
	 * bitmap save area.
	 */
	if (v_bmfirst(wsp, left, right, down, up) != NO) {
		busp = &Gv_bmu;
		do {

			/*
			 * Clear the area.
			 */
			v_afrct(busp->bm_cliparea.r_o.p_x, busp->bm_cliparea.r_c.p_x,
				busp->bm_cliparea.r_o.p_y, busp->bm_cliparea.r_c.p_y,
				(word)wsp->iw_mcbcol, (word)wsp->iw_bmask);

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_clear() */
