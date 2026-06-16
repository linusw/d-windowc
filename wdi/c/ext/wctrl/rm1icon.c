/* rm1icon.c */

/* 1985-11-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Remove the icon with the specified id. in window 'wn'.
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
v_rm1icon(wn, id)
Register int	wn;	/* window number */
int		id;	/* icon identification */
{
	Register iicon	*iconp;		/* pointer to icon data */

	if (wn < 0 || wn >= MAXWINS || id < 0) {
		return(V_ILPARA);
	}
	if (Gv_wn[wn] == NOTUSED) {
		return(V_NOTOPN);
	}
	iconp = (iicon *)m_find(MR_ICON, wn);
	while (iconp != NULL) {
		if (iconp->ii_id == id) {

			/*
			 * Adjust the invert icon count and the
			 * I_ENTER/I_LEAVE count.
			 */
			if (iconp->ii_flags & (I_ENTER | I_LEAVE)) {
				Gv_mpnt.pd_acnt--;
			}
			else if ((iconp->ii_flags & I_IEXBF) || iconp->ii_invmsk != 0) {
				Gv_mpnt.pd_icnt--;
			}

			/*
			 * Found the icon to remove.
			 */
			m_free1((char *)iconp);
			if (Gv_inv.inv_wn == wn) {
#ifdef BLINK
				v_offblnk();
#endif BLINK
				v_invoff();
				v_invon((iwindow *)m_find(MR_WINDOW, wn));
#ifdef BLINK
				v_onblnk();
#endif BLINK
			}
			return(id);
		}
		iconp = (iicon *)m_fnext((char *)iconp);
	}

	return(V_NOTDEF);	/* no icon with that id */
}	/* end of v_rm1icon() */
