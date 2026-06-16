/* cfill.c */

/* 1985-10-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Fill a rectangle with one corner at x1,y1 and the opposite corner at x2,y2
 * using the specified colour.
 */

#include	<wdi.h>
#include	<wdidraw.h>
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
v_cfill(x1, y1, x2, y2, col)
int		x1;		/* x coordinate of first corner */
int		y1;		/* y coordinate of first corner */
int		x2;		/* x coordinate of opposite corner */
int		y2;		/* y coordinate of opposite corner */
Register col_t	col;		/* colour to be used for filling */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	wsp = Gv_draw.ds_wsp;
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	if (v_bmfirst(wsp, x1, x2, y1, y2) != NO) {

		/*
		 * We have to fill the area.
		 */
		if ((wsp->iw_stat & SPECOMOD) == 0) {
			col &= wsp->iw_bmask;
		}
		col = (*Gv_trcol)(col);
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);	/* background colour */
		AWTCMD(col, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);	/* foreground colour */
		AWTCMD(col, cmdreg);

		/*
		 * Now perform the area fill.
		 */
		busp = &Gv_bmu;
		do {
			if (wsp->iw_opm != WD_ORPL) {
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(x1 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(y1 + busp->bm_offs.p_y, cmdreg);
				AWTCMD(Afrct(AR_DCON, wsp->iw_opclr & ~(WD_CMAX << 3), COL_01), cmdreg);
				AWTCMD(x2 + busp->bm_offs.p_x, cmdreg);
				AWTCMD(y2 + busp->bm_offs.p_y, cmdreg);
			}
			else {

				/*
				 * The drawing operation mode is replace, hence
				 * we can do it more efficiently if we use the
				 * CLR and SCLR commands of the ACRTC.
				 */
				v_afrct(busp->bm_cliparea.r_o.p_x, busp->bm_cliparea.r_c.p_x,
					busp->bm_cliparea.r_o.p_y, busp->bm_cliparea.r_c.p_y,
					(word)col, (word)wsp->iw_bmask);
			}

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);

		/*
		 * Colours and pattern are not set up.
		 */
		Gv_draw.ds_flags &= ~DS_CPTN;
	}

	return(DRW_OK);
}	/* end of v_cfill() */
