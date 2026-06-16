/* fcirc.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a filled circle with the center at the given point and with the given
 * radius.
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
v_fcirc(xc, yc, r)
int	xc;		/* x coordinate of center */
int	yc;		/* y coordinate of center */
int	r;		/* circle radius */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  int	  x;		/* x coordinate relative center */
	Register	  int	  y;		/* y coordinate relative center */
	Register	  int	  tmp1;		/* temporary when computing next point of circle */
	Register	  int	  tmp2;		/* temporary when computing next point of circle */
	Register	  int	  cppx;		/* current pattern pointer x */
	Register	  int	  cppyd;	/* current pattern pointer y (down direction) */
	Register	  int	  cppyu;	/* current pattern pointer y (up direction) */
	int			  pxsz;		/* width of pattern area */
	int			  pysz;		/* height of pattern area */
	int			  r2;		/* the radius to the power of 2 */
	word			  lincmd;	/* the ACRTC line command */

	if (r < 0) {
		return(DRW_ERR);	/* illegal parameter */
	}
	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	lincmd = Aline(AR_DCON, tsp->t_opclr, 0);
	r2 = r * r;
	pxsz = tsp->t_pep.p_x - tsp->t_psp.p_x + 1;
	pysz = tsp->t_pep.p_y - tsp->t_psp.p_y + 1;
	cmdreg = Gcaddr();

	/*
	 * Do some initializations.
	 */
	x = r;
	y = 0;
	if ((cppx = tsp->t_cpp.p_x - x % pxsz) < tsp->t_psp.p_x) {
		cppx += pxsz;
	}
	cppyu = cppyd = tsp->t_cpp.p_y;

	/*
	 * Draw the middle part (in the y direction) of the
	 * filled circle.
	 */
	while (y < x) {
		if (tsp->t_stat & BPLANES) {

			/*
			 * Draw the lower line.
			 */
			Accwempty();
			Awtcmd(Wpr(RN_PRC0), cmdreg);
			Awtcmd(Ptncoord(cppx, cppyd), cmdreg);
			Awtcmd(Wpr(RN_CL0), cmdreg);
			Awtcmd(tsp->t_ibmask, cmdreg);
			Awtcmd(Wpr(RN_CL1), cmdreg);
			Awtcmd(tsp->t_ibmask, cmdreg);
			Awtcmd(Amove(), cmdreg);
			Awtcmd(xc - x, cmdreg);
			Accwempty();
			Awtcmd(yc - y, cmdreg);
			Awtcmd(Aline(AR_DCON, tsp->t_andclr, 0), cmdreg);
			Awtcmd(xc + x + 1, cmdreg);
			Awtcmd(yc - y, cmdreg);
			if (y != 0) {

				/*
				 * Draw the upper line.
				 */
				Awtcmd(Wpr(RN_PRC0), cmdreg);
				Awtcmd(Ptncoord(cppx, cppyu), cmdreg);
				Awtcmd(Amove(), cmdreg);
				Awtcmd(xc - x, cmdreg);
				Accwempty();
				Awtcmd(yc + y, cmdreg);
				Awtcmd(Aline(AR_DCON, tsp->t_andclr, 0), cmdreg);
				Awtcmd(xc + x + 1, cmdreg);
				Awtcmd(yc + y, cmdreg);
			}
			Awtcmd(Wpr(RN_CL0), cmdreg);
			Awtcmd(tsp->t_mtbcol, cmdreg);
			Awtcmd(Wpr(RN_CL1), cmdreg);
			Awtcmd(tsp->t_mtfcol, cmdreg);
		}

		/*
		 * Draw the lower line.
		 */
		Accwempty();
		Awtcmd(Wpr(RN_PRC0), cmdreg);
		Awtcmd(Ptncoord(cppx, cppyd), cmdreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc - x, cmdreg);
		Awtcmd(yc - y, cmdreg);
		Awtcmd(lincmd, cmdreg);
		Awtcmd(xc + x + 1, cmdreg);
		Awtcmd(yc - y, cmdreg);
		if (y != 0) {

			/*
			 * Draw the upper line.
			 */
			Accwempty();
			Awtcmd(Wpr(RN_PRC0), cmdreg);
			Awtcmd(Ptncoord(cppx, cppyu), cmdreg);
			Awtcmd(Amove(), cmdreg);
			Awtcmd(xc - x, cmdreg);
			Awtcmd(yc + y, cmdreg);
			Awtcmd(lincmd, cmdreg);
			Awtcmd(xc + x + 1, cmdreg);
			Awtcmd(yc + y, cmdreg);
		}

		/*
		 * Compute the next point on the circle.
		 */
		y++;
		if (++cppyu > tsp->t_pep.p_y) {
			cppyu -= pysz;
		}
		if (--cppyd < tsp->t_psp.p_y) {
			cppyd += pysz;
		}
		if ((tmp1 = x * x + y * y - r2) < 0) {
			tmp1 = -tmp1;
		}
		if ((tmp2 = (x - 1) * (x - 1) + y * y - r2) < 0) {
			tmp2 = -tmp2;
		}
		if (tmp2 < tmp1) {

			/*
			 * It is a better approximation if we
			 * decrement x.
			 */
			x--;
			if (++cppx > tsp->t_pep.p_x) {
				cppx -= pxsz;
			}
		}
	}

	/*
	 * Draw the upper and lower parts of the filled circle.
	 */
	tmp1 = YES;	/* draw lines flag */
	while (x >= 0) {
		if (tmp1 != NO) {
			if (tsp->t_stat & BPLANES) {

				/*
				 * Draw the lower line.
				 */
				Accwempty();
				Awtcmd(Wpr(RN_PRC0), cmdreg);
				Awtcmd(Ptncoord(cppx, cppyd), cmdreg);
				Awtcmd(Wpr(RN_CL0), cmdreg);
				Awtcmd(tsp->t_ibmask, cmdreg);
				Awtcmd(Wpr(RN_CL1), cmdreg);
				Awtcmd(tsp->t_ibmask, cmdreg);
				Awtcmd(Amove(), cmdreg);
				Awtcmd(xc - x, cmdreg);
				Accwempty();
				Awtcmd(yc - y, cmdreg);
				Awtcmd(Aline(AR_DCON, tsp->t_andclr, 0), cmdreg);
				Awtcmd(xc + x + 1, cmdreg);
				Awtcmd(yc - y, cmdreg);
				if (y != 0) {

					/*
					 * Draw the upper line.
					 */
					Awtcmd(Wpr(RN_PRC0), cmdreg);
					Awtcmd(Ptncoord(cppx, cppyu), cmdreg);
					Awtcmd(Amove(), cmdreg);
					Awtcmd(xc - x, cmdreg);
					Accwempty();
					Awtcmd(yc + y, cmdreg);
					Awtcmd(Aline(AR_DCON, tsp->t_andclr, 0), cmdreg);
					Awtcmd(xc + x + 1, cmdreg);
					Awtcmd(yc + y, cmdreg);
				}
				Awtcmd(Wpr(RN_CL0), cmdreg);
				Awtcmd(tsp->t_mtbcol, cmdreg);
				Awtcmd(Wpr(RN_CL1), cmdreg);
				Awtcmd(tsp->t_mtfcol, cmdreg);
			}

			/*
			 * Draw the lower line.
			 */
			Accwempty();
			Awtcmd(Wpr(RN_PRC0), cmdreg);
			Awtcmd(Ptncoord(cppx, cppyd), cmdreg);
			Awtcmd(Amove(), cmdreg);
			Awtcmd(xc - x, cmdreg);
			Awtcmd(yc - y, cmdreg);
			Awtcmd(lincmd, cmdreg);
			Awtcmd(xc + x + 1, cmdreg);
			Awtcmd(yc - y, cmdreg);
			if (y != 0) {

				/*
				 * Draw the upper line.
				 */
				Accwempty();
				Awtcmd(Wpr(RN_PRC0), cmdreg);
				Awtcmd(Ptncoord(cppx, cppyu), cmdreg);
				Awtcmd(Amove(), cmdreg);
				Awtcmd(xc - x, cmdreg);
				Awtcmd(yc + y, cmdreg);
				Awtcmd(lincmd, cmdreg);
				Awtcmd(xc + x + 1, cmdreg);
				Awtcmd(yc + y, cmdreg);
			}
		}

		/*
		 * Compute the next point on the circle.
		 */
		x--;
		if (++cppx > tsp->t_pep.p_x) {
			cppx -= pxsz;
		}
		if ((tmp1 = x * x + y * y - r2) < 0) {
			tmp1 = -tmp1;
		}
		if ((tmp2 = x * x + (y + 1) * (y + 1) - r2) < 0) {
			tmp2 = -tmp2;
		}
		if (tmp2 >= tmp1) {
			tmp1 = NO;
		}
		else {

			/*
			 * It is a better approximation if we
			 * increment y.
			 */
			y++;
			if (++cppyu > tsp->t_pep.p_y) {
				cppyu -= pysz;
			}
			if (--cppyd < tsp->t_psp.p_y) {
				cppyd += pysz;
			}
			tmp1 = YES;
		}
	}

	return(DRW_OK);
}	/* end of v_fcirc() */
