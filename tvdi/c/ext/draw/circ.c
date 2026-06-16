/* circ.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a circle with the center at the given point and with the given radius.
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
v_circ(xc, yc, r)
int		xc;		/* x coordinate of center */
int		yc;		/* y coordinate of center */
Register int	r;		/* circle radius */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  dir;		/* drawing direction */

	tsp = &gt_ts;
	if (r == 0) {
		return(DRW_ERR);	/* illegal parameter */
	}
	if (r > 0) {
		dir = C_CW;	/* draw clockwise */
	}
	else {
		dir = C_CCW;	/* draw counterclockwise */
		r = -r;
	}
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
		Awtcmd(Amove(), cmdreg);
		Awtcmd(xc, cmdreg);
		Accwempty();
		Awtcmd(yc, cmdreg);
		Awtcmd(Crcl(dir, AR_DCON, tsp->t_andclr, 0), cmdreg);
		Awtcmd(r, cmdreg);
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_mtbcol, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_mtfcol, cmdreg);
	}
	Accwempty();
	Awtcmd(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
	Awtcmd(tsp->t_prc0, cmdreg);
	Awtcmd(Amove(), cmdreg);
	Awtcmd(xc, cmdreg);
	Awtcmd(yc, cmdreg);
	Awtcmd(Crcl(dir, AR_DCON, tsp->t_opclr, 0), cmdreg);
	Awtcmd(r, cmdreg);

	return(DRW_OK);
}	/* end of v_circ() */
