/* polyl.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a polyline through all specified points.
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
v_polyl(n, bp)
int	n;		/* number of coordinate pairs in polyline */
pix_d	*bp;		/* coordinate pairs in polyline */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  pix_d	  *bptmp;	/* tempory pointer to corners */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  ntmp;		/* temporary corner count */
	Register	  int	  cnt;		/* counter */

	tsp = &gt_ts;
	if (n <= 1) {
		return(DRW_ERR);	/* illegal parameter */
	}

	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	cmdreg = Gcaddr();
	if (tsp->t_stat & BPLANES) {
		ntmp = n - 1;
		bptmp = bp;
		Accwempty();
		Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		Awtcmd(tsp->t_prc0, cmdreg);
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(*bptmp++, cmdreg);
		Awtcmd(*bptmp++, cmdreg);
		Awtcmd(Apll(AR_DCON, tsp->t_andclr, 0), cmdreg);
		Awtcmd(ntmp, cmdreg);
		do {
			Accwempty();
			cnt = FIFOSIZE / 2;
			if (cnt > ntmp) {
				cnt = ntmp;
			}
			ntmp -= cnt;
			do {
				Awtcmd(*bptmp++, cmdreg);
				Awtcmd(*bptmp++, cmdreg);
			} while (--cnt > 0);
		} while (ntmp > 0);
		Accwempty();
		if ((tsp->t_stat & OFFEP) == 0) {
			Awtcmd(Dot(AR_DCON, tsp->t_andclr, 0), cmdreg);
		}
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}
	ntmp = n - 1;
	bptmp = bp;
	Accwempty();
	Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
	Awtcmd(tsp->t_prc0, cmdreg);
	Awtcmd(Amove(), cmdreg);
	Awtcmd(*bptmp++, cmdreg);
	Awtcmd(*bptmp++, cmdreg);
	Awtcmd(Apll(AR_DCON, tsp->t_opclr, 0), cmdreg);
	Awtcmd(ntmp, cmdreg);
	do {
		Accwempty();
		cnt = FIFOSIZE / 2;
		if (cnt > ntmp) {
			cnt = ntmp;
		}
		ntmp -= cnt;
		do {
			Awtcmd(*bptmp++, cmdreg);
			Awtcmd(*bptmp++, cmdreg);
		} while (--cnt > 0);
	} while (ntmp > 0);
	if ((tsp->t_stat & OFFEP) == 0) {
		Wtwcmd(Dot(AR_DCON, tsp->t_opclr, 0));
	}

	return(DRW_OK);
}	/* end of v_polyl() */
