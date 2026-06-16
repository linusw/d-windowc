/* cfill.c */

/* 1985-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Fill a rectangle with one corner at x1,y1 and the opposite corner at x2,y2
 * using the specified colour.
 */

#include	<tvdi.h>
#include	<tvdidraw.h>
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
Register pix_d	x1;		/* x coordinate of first corner */
Register pix_d	y1;		/* y coordinate of first corner */
Register pix_d	x2;		/* x coordinate of opposite corner */
Register pix_d	y2;		/* y coordinate of opposite corner */
Register col_t	col;		/* colour to be used for filling */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  pix_d	  tmp;		/* temporary */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((tsp->t_stat & SPECOMOD) == 0) {
		col &= tsp->t_bmask;
	}
	col = (*gt_trcol)(col);
	cmdreg = Gcaddr();
	Accwempty();
	Awtcmd(Wpr(RN_CL0), cmdreg);	/* background colour */
	Awtcmd(col, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);	/* foreground colour */
	Awtcmd(col, cmdreg);

	/*
	 * Now perform the area fill.
	 */
	if (tsp->t_opm != WD_ORPL) {
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(x1, cmdreg);
		Awtcmd(y1, cmdreg);
		Awtcmd(Afrct(AR_DCON, tsp->t_opclr & ~(WD_CMAX << 3), COL_01), cmdreg);
		Awtcmd(x2, cmdreg);
		Awtcmd(y2, cmdreg);
	}
	else {

		/*
		 * The drawing operation mode is replace, hence
		 * we can do it more efficiently if we use the
		 * CLR and SCLR commands of the ACRTC.
		 */
		if (x1 > x2) {
			tmp = x1;
			x1 = x2;
			x2 = tmp;
		}
		if (y1 > y2) {
			tmp = y1;
			y1 = y2;
			y2 = tmp;
		}
		if (x1 < tsp->t_clar.r_o.p_x) {
			x1 = tsp->t_clar.r_o.p_x;
		}
		if (x2 > tsp->t_clar.r_c.p_x) {
			x2 = tsp->t_clar.r_c.p_x;
		}
		if (x1 <= x2) {
			if (y1 < tsp->t_clar.r_o.p_y) {
				y1 = tsp->t_clar.r_o.p_y;
			}
			if (y2 > tsp->t_clar.r_c.p_y) {
				y2 = tsp->t_clar.r_c.p_y;
			}
			if (y1 <= y2) {
				v_afrct(x1, x2, y1, y2, (word)col, (word)tsp->t_bmask);
			}
		}
	}

	/*
	 * Colours and pattern are not set up.
	 */
	gt_draw.ds_flags &= ~DS_CPTN;

	return(DRW_OK);
}	/* end of v_cfill() */
