/* fill.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a filled rectangle with one corner at x1,y1 and the
 * opposite corner at x2,y2.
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
v_fill(x1, y1, x2, y2)
int	x1;		/* x coordinate of first corner */
int	y1;		/* y coordinate of first corner */
int	x2;		/* x coordinate of opposite corner */
int	y2;		/* y coordinate of opposite corner */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  x1tmp;	/* used when filling using lines (start point) */
	Register	  int	  x2tmp;	/* used when filling using lines (end point) */
	Register	  int	  ytmp;		/* used when filling using lines (coordinate of line) */
	Register	  pix_d	  ppy;		/* current pattern pointer - y */
	Register	  int	  step;		/* what to add to 'ytmp' when drawing next line */
	Register	  int	  cnt;		/* counter */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}
	cmdreg = Gcaddr();
	if ((tsp->t_stat & BPLANES) == 0) {
		Accwempty();
		Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		Awtcmd(tsp->t_prc0, cmdreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(x1, cmdreg);
		Awtcmd(y1, cmdreg);
		Awtcmd(Afrct(AR_DCON, tsp->t_opclr, 0), cmdreg);
		Awtcmd(x2, cmdreg);
		Awtcmd(y2, cmdreg);
	}
	else {

		/*
		 * We must do replace in some of the bitplanes.
		 * This means the we first have to clear the
		 * area occupied by the rectangle using the
		 * AND drawing operation and then fill the
		 * area using the OR drawing operation. To make
		 * this look smoother, the rectangle is drawn
		 * using lines.
		 */
		x1tmp = x1;
		x2tmp = x2;
		ytmp = y1;
		step = 1;
		if ((cnt = y2 - y1) < 0) {
			cnt = -cnt;
			step = -1;
		}
		ppy = tsp->t_cpp.p_y;
		do {
			Accwempty();
			Awtcmd(Wpr(RN_CL0), cmdreg);
			Awtcmd(tsp->t_ibmask, cmdreg);
			Awtcmd(Wpr(RN_CL1), cmdreg);
			Awtcmd(tsp->t_ibmask, cmdreg);
			Awtcmd(Amove(), cmdreg);
			Awtcmd(x1tmp, cmdreg);
			Awtcmd(ytmp, cmdreg);
			Awtcmd(Aline(AR_DCON, tsp->t_andclr, 0), cmdreg);
			Accwempty();
			Awtcmd(x2tmp, cmdreg);
			Awtcmd(ytmp, cmdreg);
			Awtcmd(Dot(AR_DCON, tsp->t_andclr, 0), cmdreg);
			Awtcmd(Wpr(RN_PRC0), cmdreg);
			Awtcmd(Ptncoord(tsp->t_cpp.p_x, ppy), cmdreg);
			Awtcmd(Wpr(RN_CL0), cmdreg);
			Awtcmd(tsp->t_mtbcol, cmdreg);
			Awtcmd(Wpr(RN_CL1), cmdreg);
			if (++ppy > tsp->t_pep.p_y) {
				ppy = tsp->t_psp.p_y;
			}
			Accwempty();
			Awtcmd(tsp->t_mtfcol, cmdreg);
			Awtcmd(Amove(), cmdreg);
			Awtcmd(x1tmp, cmdreg);
			Awtcmd(ytmp, cmdreg);
			Awtcmd(Aline(AR_DCON, tsp->t_opclr, 0), cmdreg);
			Awtcmd(x2tmp, cmdreg);
			Awtcmd(ytmp, cmdreg);
			Awtcmd(Dot(AR_DCON, tsp->t_opclr, 0), cmdreg);
			ytmp += step;
		} while (--cnt >= 0);
	}

	return(DRW_OK);
}	/* end of v_fill() */
