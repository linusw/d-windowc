/* cline.c */

/* 1986-06-23, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Draw a line from the point x1,y1 to the point x2,y2 using the specified
 * colour.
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
v_cline(x1, y1, x2, y2, col)
int		x1;		/* x coordinate of first point */
int		y1;		/* y coordinate of first point */
int		x2;		/* x coordinate of second point */
int		y2;		/* y coordinate of second point */
Register col_t	col;		/* colour of the line */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	  opm;		/* operation mode */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((tsp->t_stat & SPECOMOD) == 0) {
		col &= tsp->t_bmask;
	}
	col = (*gt_trcol)(col);
	opm = tsp->t_opclr & ~(WD_CMAX << 3);

	/*
	 * Now perform the line drawing.
	 */
	cmdreg = Gcaddr();
	if (tsp->t_stat & BPLANES) {
		Accwempty();
		Awtcmd(Wpr(RN_CL0), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(x1, cmdreg);
		Awtcmd(y1, cmdreg);
		Awtcmd(Aline(AR_DCON, OPM_AND, COL_01), cmdreg);
		Awtcmd(x2, cmdreg);
		Awtcmd(y2, cmdreg);
		if ((tsp->t_stat & OFFEP) == 0) {
			Awtcmd(Dot(AR_DCON, OPM_AND, COL_01), cmdreg);
		}
	}
	Accwempty();
	Awtcmd(Wpr(RN_CL0), cmdreg);
	Awtcmd(col, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);
	Awtcmd(col, cmdreg);
	Accwempty();
	Awtcmd(Amove(), cmdreg);
	Awtcmd(x1, cmdreg);
	Awtcmd(y1, cmdreg);
	Awtcmd(Aline(AR_DCON, opm, COL_01), cmdreg);
	Awtcmd(x2, cmdreg);
	Awtcmd(y2, cmdreg);
	if ((tsp->t_stat & OFFEP) == 0) {
		Awtcmd(Dot(AR_DCON, opm, COL_01), cmdreg);
	}

	/*
	 * Colours and pattern are no set up.
	 */
	gt_draw.ds_flags &= ~DS_CPTN;

	return(DRW_OK);
}	/* end of v_cline() */
