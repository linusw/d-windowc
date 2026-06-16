/* dot.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a dot at the specified coordinate.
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
v_dot(x, y)
Register int	x;		/* x coordinate of dot */
Register int	y;		/* y coordinate of dot */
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
	Accwempty();
	if (tsp->t_stat & BPLANES) {
		Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		Awtcmd(tsp->t_prc0, cmdreg);
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(x, cmdreg);
		Accwempty();
		Awtcmd(y, cmdreg);
		Awtcmd(Dot(AR_DCON, tsp->t_andclr, 0), cmdreg);
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}
	Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
	Awtcmd(tsp->t_prc0, cmdreg);
	Awtcmd(Amove(), cmdreg);
	Awtcmd(x, cmdreg);
	Awtcmd(y, cmdreg);
	Awtcmd(Dot(AR_DCON, tsp->t_opclr, 0), cmdreg);

	return(DRW_OK);
}	/* end of v_dot() */
