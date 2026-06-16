/* wicon.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Add an icon to window 'wn'. An icon id. is returned.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_wicon(wn, icp)
Register int	wn;		/* window to add icon to */
Register icon	*icp;		/* data for new icon */
{
	Register	int	 i;		/* loop index */
	Register	int	 xorig;		/* x origin of icon */
	Register	int	 yorig;		/* y origin */
	Register	int	 xsize;		/* x size of icon */
	Register	int	 ysize;		/* y size of icon */
	Register	iwindow	 *wsp;		/* pointer to window status */
	Register	iicon	 *iconp;	/* pointer into icon save area */
	Register struct	pntstruc *pdp;		/* pointer to mouse status */
	symbgen			 *sgp;		/* pointer to symbol generator */

	pdp = &Gv_mpnt;
	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);	/* the window is not open */
	}

	xorig = icp->i_area.r_o.p_x;
	yorig = icp->i_area.r_o.p_y;
	xsize = icp->i_area.r_s.s_x;
	ysize = icp->i_area.r_s.s_y;

	/*
	 * If the size and position of the icon have been given in units of
	 * symbol boxes, convert to pixels.
	 */
	if (icp->i_flags & I_TXTSZ) {
		sgp = (symbgen *)m_find(MR_SGEN, wsp->iw_symb);
		xorig *= sgp->sg_fbs.s_x;
		yorig = wsp->iw_vir.r_s.s_y - (yorig + ysize) * sgp->sg_fbs.s_y;
		xsize *= sgp->sg_fbs.s_x;
		ysize *= sgp->sg_fbs.s_y;
	}

	/*
	 * Check if the icon will fit in the virtual screen and that it does
	 * not overlap another icon (not allowed if neither of the I_ENTER or
	 * I_LEAVE flags are set).
	 */
	if (xorig < 0 || xsize <= 0 || xorig + xsize > wsp->iw_vir.r_s.s_x ||
	    yorig < 0 || ysize <= 0 || yorig + ysize > wsp->iw_vir.r_s.s_y) {
		return(V_ILPARA);		/* illegal position or size */
	}
	if (icp->i_flags & (I_ENTER | I_LEAVE)) {
		icp->i_flags &= ~(I_IEXBF | I_BEGIN | I_END);
		icp->i_invmsk = 0;
	}
	else {
		iconp = (iicon *)m_find(MR_ICON, wn);
		while (iconp != NULL) {
			if ((iconp->ii_flags & (I_ENTER | I_LEAVE)) == 0 &&
			    iconp->ii_area.r_o.p_x < (pix_d)(xorig + xsize) &&
			    iconp->ii_area.r_o.p_x + iconp->ii_area.r_s.s_x > (pix_d)xorig &&
			    iconp->ii_area.r_o.p_y < (pix_d)(yorig + ysize) &&
			    iconp->ii_area.r_o.p_y + iconp->ii_area.r_s.s_y > (pix_d)yorig) {
				return(V_ONICON);	/* it would overlap another icon */
			}
			iconp = (iicon *)m_fnext((char *)iconp);
		}
	}

	/*
	 * Allocate memory to store the icon.
	 */
	if ((iconp = (iicon *)m_alloc((long)sizeof(iicon), MR_ICON, wn)) == NULL) {
		return(V_NOMEM);
	}
	iconp->ii_area.r_o.p_x = xorig;
	iconp->ii_area.r_o.p_y = yorig;
	iconp->ii_area.r_s.s_x = xsize;
	iconp->ii_area.r_s.s_y = ysize;
	iconp->ii_id = wsp->iw_icid;
	if (++(wsp->iw_icid) < 0) {
		wsp->iw_icid = 0;
	}
	iconp->ii_invmsk = 0;
	if (icp->i_invmsk != 0) {
		iconp->ii_invmsk = (*Gv_trcol)(icp->i_invmsk);
	}
	iconp->ii_flags = icp->i_flags;

	i = 0;
	while (i < ISEQLEN && (iconp->ii_seq[i] = icp->i_seq[i])) {
		i++;
	}
	iconp->ii_len = i;
	iconp->ii_wn = wn;
	if ((iconp->ii_flags & (I_BEGIN | I_END | I_ENTER | I_LEAVE)) == 0) {
		iconp->ii_flags |= I_BEGIN;
	}

	/*
	 * Adjust the invert icon count and the I_ENTER/I_LEAVE count.
	 */
	if (iconp->ii_flags & (I_ENTER | I_LEAVE)) {
		pdp->pd_acnt++;
	}
	else if ((iconp->ii_flags & I_IEXBF) || iconp->ii_invmsk != 0) {
		pdp->pd_icnt++;
	}
#ifdef BLINK

	/*
	 * Stop text cursor blink.
	 */
	v_offblnk();
#endif BLINK

	/*
	 * Invert the icon if we already point to it.
	 */
	if (Gv_inv.inv_flg == OFF) {
		v_invon(wsp);
	}

	/*
	 * Check if the icon sequence shall be sent immediately.
	 */
	if (iconp->ii_flags & I_SETCK) {
		xorig += wsp->iw_vir.r_o.p_x;
		yorig += wsp->iw_vir.r_o.p_y;
		if (pdp->pd_mpos.p_x >= (pix_d)xorig && pdp->pd_mpos.p_x < (pix_d)(xorig + xsize) &&
		    pdp->pd_mpos.p_y >= (pix_d)yorig && pdp->pd_mpos.p_y < (pix_d)(yorig + ysize)) {
			if (iconp->ii_flags & I_ENTER) {
				v_sndicon(iconp);
			}
		}
		else if (iconp->ii_flags & I_LEAVE) {
			v_sndicon(iconp);
		}
	}
#ifdef BLINK

	/*
	 * Enable text cursor blink again.
	 */
	v_onblnk();
#endif BLINK

	return(iconp->ii_id);
}	/* end of v_wicon() */
