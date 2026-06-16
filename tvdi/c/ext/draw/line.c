/* line.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a line from the point x1,y1 to the point x2,y2.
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
v_line(x1, y1, x2, y2)
int	x1;		/* x coordinate of starting point */
int	y1;		/* y coordinate of starting point */
int	x2;		/* x coordinate of ending point */
int	y2;		/* y coordinate of ending point */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	cmdreg = Gcaddr();
	if (tsp->t_stat & BPLANES) {
		Accwempty();
		Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		Awtcmd(tsp->t_prc0, cmdreg);
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(x1, cmdreg);
		Awtcmd(y1, cmdreg);
		Accwempty();
		Awtcmd(Aline(AR_DCON, tsp->t_andclr, 0), cmdreg);
		Awtcmd(x2, cmdreg);
		Awtcmd(y2, cmdreg);
		if ((tsp->t_stat & OFFEP) == 0) {
			Awtcmd(Dot(AR_DCON, tsp->t_andclr, 0), cmdreg);
		}
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}
	Accwempty();
	Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
	Awtcmd(tsp->t_prc0, cmdreg);
	Accwempty();
	Awtcmd(Amove(), cmdreg);
	Awtcmd(x1, cmdreg);
	Awtcmd(y1, cmdreg);
	Awtcmd(Aline(AR_DCON, tsp->t_opclr, 0), cmdreg);
	Awtcmd(x2, cmdreg);
	Awtcmd(y2, cmdreg);
	if ((tsp->t_stat & OFFEP) == 0) {
		Awtcmd(Dot(AR_DCON, tsp->t_opclr, 0), cmdreg);
	}

	return(DRW_OK);
}	/* end of v_line() */
