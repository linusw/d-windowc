/* curhand.c */

/*
 * This file contains routines to handle the symbol cursor.
 */

/* 1985-10-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_cblink()
 *	v_curon()
 *	v_curoff()
 *	v_onblnk()
 *	v_offblnk()
 *	invcur()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	invcur(/* void */);

#else  /* NOT __STDC__ */

static	void	invcur();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function blinks the symbol cursor. It shall for example be called
 * by a user interrupt routine.
 * NOTE that a new interrupt MUST NOT occur while this function is being
 * executed.
 */

#ifdef BLINK
void
v_cblink()
{
	if (Gv_curdat.cs_flags & CS_OKBLNK) {
		invcur();
		Gv_curdat.cs_flags ^= CS_CPRES;
	}

	return;
}	/* end of v_cblink() */
#endif BLINK



/*
 * Routine to turn the symbol cursor on.
 * A count common to v_curon() and v_curoff() is kept so we know when it is
 * time to turn on the cursor again. When the count reaches zero it is time
 * to turn the cursor on.
 */

void
v_curon()
{
	Register struct	curstat	*cdp;	/* pointer to symbol cursor status */
	Register	iwindow	*wsp;	/* pointer to internal window status */

	cdp = &Gv_curdat;
	if (--(cdp->cs_ccnt) == 0 && Gv_nwin > 0) {

		/*
		 * It is time to turn on the symbol cursor.
		 */
		wsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[0]);
		cdp->cs_flags &= ~(CS_CURON | CS_BLNKON);
		if (wsp->iw_flags & W_CURON) {
			if (wsp->iw_flags & W_BLNKON) {
				cdp->cs_flags |= CS_BLNKON;
			}
			cdp->cs_clip = wsp->iw_anb;
			cdp->cs_carea.r_o.p_x = wsp->iw_vir.r_o.p_x + wsp->iw_scur.p_x;
			cdp->cs_carea.r_o.p_y = wsp->iw_vir.r_o.p_y + wsp->iw_scur.p_y;
			cdp->cs_carea.r_c.p_x = cdp->cs_carea.r_o.p_x + wsp->iw_scsiz.s_x;
			cdp->cs_carea.r_c.p_y = cdp->cs_carea.r_o.p_y + wsp->iw_scsiz.s_y;
			if (wsp->iw_flags & W_IEXBF) {
				cdp->cs_msk = (*Gv_trcol)(wsp->iw_cbcol ^ wsp->iw_cfcol);
			}
			else {
				cdp->cs_msk = wsp->iw_invmsk;
			}

			/*
			 * Invert the symbol cursor area.
			 */
			invcur();
			cdp->cs_flags |= CS_CURON;
		}
	}

	return;
}	/* end of v_curon() */



/*
 * Routine to turn the symbol cursor off. See comments for v_curon().
 */

void
v_curoff()
{
	if (Gv_curdat.cs_ccnt++ == 0 && Gv_nwin > 0 && (Gv_curdat.cs_flags & CS_CURON)) {

		/*
		 * Remove the symbol cursor.
		 */
		invcur();
		Gv_curdat.cs_flags &= ~CS_CURON;
	}

	return;
}	/* end of v_curoff() */



#ifdef BLINK

/*
 * Routine to enable symbol cursor blink.
 * A count common to v_onblnk() and v_offblnk() is kept so we know when it is
 * time to enable the blink again. When the count reaches zero it is time
 * to enable the blink.
 */

void
v_onblnk()
{
	Register struct	curstat	*cdp;	/* pointer to symbol cursor status */

	cdp = &Gv_curdat;
	if (--(cdp->cs_bcnt) == 0 && (cdp->cs_flags & CS_BLNKON)) {
		cdp->cs_flags |= CS_CPRES;
		cdp->cs_flags |= CS_OKBLNK;
	}

	return;
}	/* end of v_onblnk() */



/*
 * Routine to stop symbol cursor blink. See comments for v_onblnk().
 */

void
v_offblnk()
{
	Register struct	curstat	*cdp;	/* pointer to symbol cursor status */

	cdp = &Gv_curdat;
	cdp->cs_bcnt++;
	if (cdp->cs_flags & CS_OKBLNK) {
		cdp->cs_flags &= ~CS_OKBLNK;
		if ((cdp->cs_flags & CS_CPRES) == 0) {
			invcur();
			cdp->cs_flags |= CS_CPRES;
		}
	}

	return;
}	/* end of v_offblnk() */

#endif BLINK



/*
 * Routine to invert the symbol cursor, i.e. the current background colour in
 * the window are replaced with the current foreground colour and vice versa.
 */

static void
invcur()
{
	Register struct	  curstat *cdp;		/* pointer to symbol cursor status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	cdp = &Gv_curdat;
	cmdreg = GCADDR();

	/*
	 * Set up the clipping area.
	 */
	ACCWEMPTY();
	AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
	AWTCMD(cdp->cs_clip.r_o.p_x, cmdreg);
	AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
	AWTCMD(cdp->cs_clip.r_o.p_y, cmdreg);
	AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
	AWTCMD(cdp->cs_clip.r_c.p_x, cmdreg);
	AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
	AWTCMD(cdp->cs_clip.r_c.p_y, cmdreg);

	/*
	 * Invert the cursor by inverting the colour bit patterns in a special
	 * way.
	 */
	ACCWEMPTY();
	AWTCMD(Wpr(RN_CL0), cmdreg);
	AWTCMD(cdp->cs_msk, cmdreg);
	AWTCMD(Wpr(RN_CL1), cmdreg);
	AWTCMD(cdp->cs_msk, cmdreg);
	FACWEMPTY();
	AWTCMD(Amove(), cmdreg);
	AWTCMD(cdp->cs_carea.r_o.p_x, cmdreg);
	AWTCMD(cdp->cs_carea.r_c.p_y, cmdreg);
	AWTCMD(Afrct(AR_DCON, COL_01, OPM_EOR), cmdreg);
	AWTCMD(cdp->cs_carea.r_c.p_x, cmdreg);
	AWTCMD(cdp->cs_carea.r_o.p_y, cmdreg);

	return;
}	/* end of invcur() */
