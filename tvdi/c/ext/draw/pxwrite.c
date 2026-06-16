/* pxwrite.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function fills the pixels of a part of a pixel row with the supplied
 * colours.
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
v_pxwrt(xs, xe, y, colp)
int	xs;	/* x coordinate of first pixel */
int	xe;	/* x coordinate of last pixel */
int	y;	/* coordinate for pixel row */
col_t	*colp;	/* pointer to array containing colour data */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  col_t	  *colp2;	/* pointer into colour data array */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  col_t	  col;		/* colour */
	Register	  int	  opm;		/* operation mode */
	Register	  int	  offs;		/* offset between pixels (1 or -1) */
	Register	  int	  n;		/* pixel counter */
	Register	  int	  axs;		/* absolute coordinate of start point */
	Register	  int	  ay;		/* absolute coordinate of pixel row */

	tsp = &gt_ts;
	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	opm = tsp->t_opclr & ~(WD_CMAX << 3);
	cmdreg = Gcaddr();
	Accwempty();
	Awtcmd(Wptn(0), cmdreg);
	Awtcmd(1, cmdreg);
	Awtcmd(~0, cmdreg);
	Awtcmd(Wpr(RN_PRC0), cmdreg);
	Awtcmd(Ptncoord(0, 0), cmdreg);
	Awtcmd(Wpr(RN_PRC1), cmdreg);
	Awtcmd(Ptncoord(0, 0), cmdreg);
	Accwempty();
	Awtcmd(Wpr(RN_PRC2), cmdreg);
	Awtcmd(Ptncoord(PRAMWIDTH - 1, 0), cmdreg);

	/*
	 * Now do the pixel drawing.
	 */
	axs = xs;
	ay = y;
	if (tsp->t_stat & BPLANES) {
		Accwempty();
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(tsp->t_ibmask, cmdreg);
		Awtcmd(Amove(), cmdreg);
		Awtcmd(axs, cmdreg);
		Awtcmd(ay, cmdreg);
		Accwempty();
		Awtcmd(Aline(AR_DCON, OPM_AND, COL_01), cmdreg);
		Awtcmd(xe, cmdreg);
		Awtcmd(ay, cmdreg);
		Awtcmd(Dot(AR_DCON, OPM_AND, COL_01), cmdreg);
	}
	if (xs <= xe) {
		n = xe - xs;
		offs = 1;
	}
	else {
		n = xs - xe;
		offs = -1;
	}
	colp2 = colp;
	Accwempty();
	Awtcmd(Amove(), cmdreg);
	Awtcmd(axs, cmdreg);
	Awtcmd(ay, cmdreg);
	do {
		if ((tsp->t_stat & SPECOMOD) == 0) {
			col = (*gt_trcol)(*colp2 & tsp->t_bmask);
		}
		else {
			col = (*gt_trcol)(*colp2);
		}
		colp2++;
		Accwempty();
		Awtcmd(Wpr(RN_CL1), cmdreg);
		Awtcmd(col, cmdreg);
		Awtcmd(Dot(AR_DCON, opm, COL_01), cmdreg);
		Awtcmd(Rmove(), cmdreg);
		Awtcmd(offs, cmdreg);
		Awtcmd(0, cmdreg);
	} while (--n >= 0);

	/*
	 * Colours and pattern are not set up.
	 */
	gt_draw.ds_flags &= ~DS_CPTN;

	return(DRW_OK);
}	/* end of v_pxwrt() */
