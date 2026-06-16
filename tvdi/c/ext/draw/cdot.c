/* cdot.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a dot at the specified coordinate and with the specified colour.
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
v_cdot(x, y, col)
Register int	x;		/* x coordinate of dot */
Register int	y;		/* y coordinate of dot */
Register col_t	col;		/* colour of dot */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	cmdreg = Gcaddr();
	if ((tsp->t_stat & SPECOMOD) == 0) {
		col &= tsp->t_bmask;
	}
	col = (*gt_trcol)(col);
	if (tsp->t_stat & BPLANES) {
		Accwempty();
		Awtcmd(Wpr(RN_CL0), cmdreg);	/* background colour */
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);	/* foreground colour */
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(x, cmdreg);
		Awtcmd(y, cmdreg);
		Awtcmd(Dot(AR_DCON, OPM_AND, COL_01), cmdreg);
	}
	Accwempty();
	Awtcmd(Wpr(RN_CL0), cmdreg);	/* background colour */
	Awtcmd(col, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);	/* foreground colour */
	Awtcmd(col, cmdreg);
	Awtcmd(Amove(), cmdreg);
	Awtcmd(x, cmdreg);
	Awtcmd(y, cmdreg);
	Awtcmd(Dot(AR_DCON, tsp->t_opclr & ~(WD_CMAX << 3), COL_01), cmdreg);

	/*
	 * Colours and pattern are not set up.
	 */
	gt_draw.ds_flags &= ~DS_CPTN;

	return(DRW_OK);
}	/* end of v_cdot() */
