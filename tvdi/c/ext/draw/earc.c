/* earc.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw an ellipse arc starting at xs,ys and ending at xe,ye. The center of
 * the arc is at xc,yc and a/b specifies the ratio between the squared x and y
 * radiuses.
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
v_earc(a, b, xc, yc, xs, ys, xe, ye, dir)
int	a;
int	b;
int	xc;		/* x coordinate of center of arc */
int	yc;		/* y coordinate of center of arc */
int	xs;		/* x coordinate of starting point */
int	ys;		/* y coordinate of starting point */
int	xe;		/* x coordinate of ending point */
int	ye;		/* y coordinate of ending point */
int	dir;		/* drawing direction */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	tsp = &gt_ts;
	if (dir == 0) {
		dir = C_CCW;
	}
	else {
		dir = C_CW;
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
		Awtcmd(xs, cmdreg);
		Accwempty();
		Awtcmd(ys, cmdreg);
		Awtcmd(Aearc(dir, AR_DCON, tsp->t_andclr, 0), cmdreg);
		Awtcmd(a, cmdreg);
		Awtcmd(b, cmdreg);
		Awtcmd(xc, cmdreg);
		Awtcmd(yc, cmdreg);
		Awtcmd(xe, cmdreg);
		Awtcmd(ye, cmdreg);
		Accwempty();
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
	Awtcmd(Amove(), cmdreg);
	Awtcmd(xs, cmdreg);
	Awtcmd(ys, cmdreg);
	Accwempty();
	Awtcmd(Aearc(dir, AR_DCON, tsp->t_opclr, 0), cmdreg);
	Awtcmd(a, cmdreg);
	Awtcmd(b, cmdreg);
	Awtcmd(xc, cmdreg);
	Awtcmd(yc, cmdreg);
	Awtcmd(xe, cmdreg);
	Awtcmd(ye, cmdreg);
	if ((tsp->t_stat & OFFEP) == 0) {
		Awtcmd(Dot(AR_DCON, tsp->t_opclr, 0), cmdreg);
	}

	return(DRW_OK);
}	/* end of v_earc() */
