/* sparea.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the pattern area for the window currently drawn into.
 */

#include	<wdi.h>
#include	<wdidraw.h>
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
	Register	  iwindow *wsp;		/* pointer to internal window status */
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
	wsp = Gv_draw.ds_wsp;
	wsp->iw_psp.p_x = psx;
	wsp->iw_psp.p_y = psy;
	wsp->iw_cpp = wsp->iw_psp;
	wsp->iw_pep.p_x = pex;
	wsp->iw_pep.p_y = pey;
	wsp->iw_prc0 = wsp->iw_prc1 = Ptncoord(psx, psy);
	wsp->iw_prc2 = Ptncoord(pex, pey);
	v_ckptn(wsp);

	/*
	 * Set up the new pattern start and end points.
	 */
	if (Gv_draw.ds_flags & DS_CPTN) {
		ACCWEMPTY();
		cmdreg = GCADDR();
		AWTCMD(Wpr(RN_PRC1), cmdreg);
		AWTCMD(wsp->iw_prc1, cmdreg);
		AWTCMD(Wpr(RN_PRC2), cmdreg);
		AWTCMD(wsp->iw_prc2, cmdreg);
	}

	return(DRW_OK);
}	/* end of v_sparea() */
