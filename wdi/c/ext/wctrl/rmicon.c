/* rmicon.c */

/* 1985-09-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Remove all icons for window 'wn'.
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
v_rmicon(wn)
Register int	wn;	/* window number */
{
	Register iwindow *wsp;		/* pointer to internal window status */
	Register iicon	 *iconp;	/* pointer to icon data structures */

	if ((wsp = (iwindow *)m_find(MR_WINDOW, wn)) == NULL) {
		return(V_NOTOPN);
	}
	wsp->iw_icid = 0;

	/*
	 * If an icon is inverted in this window, restore it to normal.
	 */
	if (Gv_inv.inv_wn == wn) {
#ifdef BLINK
		v_offblnk();
#endif BLINK
		v_invoff();
#ifdef BLINK
		v_onblnk();
#endif BLINK
	}

	/*
	 * Adjust the invert icon count and the I_ENTER/I_LEAVE count.
	 */
	iconp = (iicon *)m_find(MR_ICON, wn);
	while (iconp != NULL) {
		if (iconp->ii_flags & (I_ENTER | I_LEAVE)) {
			Gv_mpnt.pd_acnt--;
		}
		else if ((iconp->ii_flags & I_IEXBF) || iconp->ii_invmsk != 0) {
			Gv_mpnt.pd_icnt--;
		}
		iconp = (iicon *)m_fnext((char *)iconp);
	}

	/*
	 * Free all the memory blocks occupied by the icons.
	 */
	m_free(MR_ICON, wn);

	return(wn);
}	/* end of v_rmicon() */
