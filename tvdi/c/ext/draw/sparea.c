/* sparea.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the pattern area for the terminal.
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
v_sparea(psx, psy, pex, pey)
Register int	psx;		/* pattern starting point - x */
Register int	psy;		/* pattern starting point - y */
Register int	pex;		/* pattern ending point - x */
Register int	pey;		/* pattern ending point - y */
{
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	/*
	 * Check if the specified points are legal.
	 */
	if (psx < 0 || psy < 0 || pex > WD_XPSIZ - 1 || pey > WD_YPSIZ - 1 || psx > pex || psy > pey) {
		return(DRW_ERR);
	}

	/*
	 * The points are ok.
	 */
	tsp = &gt_ts;
	tsp->t_psp.p_x = tsp->t_cpp.p_x = psx;
	tsp->t_psp.p_y = tsp->t_cpp.p_y = psy;
	tsp->t_pep.p_x = pex;
	tsp->t_pep.p_y = pey;
	tsp->t_prc0 = tsp->t_prc1 = Ptncoord(psx, psy);
	tsp->t_prc2 = Ptncoord(pex, pey);

	/*
	 * Set up the new pattern start and end points.
	 */
	if (gt_draw.ds_flags & DS_CPTN) {
		Accwempty();
		cmdreg = Gcaddr();
		Awtcmd(Wpr(RN_PRC1), cmdreg);
		Awtcmd(tsp->t_prc1, cmdreg);
		Awtcmd(Wpr(RN_PRC2), cmdreg);
		Awtcmd(tsp->t_prc2, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_sparea() */
