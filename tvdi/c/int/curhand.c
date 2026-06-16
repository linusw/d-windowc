/* curhand.c */

/*
 * This file contains routines to handle the symbol cursor.
 */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_cblink()
 *	v_curon()
 *	v_curoff()
 *	v_onblnk()
 *	v_offblnk()
 *	invcur()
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



/*
 * This function blinks the symbol cursor. It shall for example be called
 * by a user interrupt routine.
 * NOTE that a new interrupt MUST NOT occur while this function is being
 * executed.
 */

#ifdef BLINK
v_cblink()
{
	if (gt_curdat.cs_flags & CS_OKBLNK) {
		invcur();
		gt_curdat.cs_flags ^= CS_CPRES;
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

v_curon()
{
	Register struct	curstat	*cdp;	/* pointer to symbol cursor status */
	Register	trmstat	*tsp;	/* pointer to internal terminal status */
	char			*m_find();

	cdp = &gt_curdat;
	if (--(cdp->cs_ccnt) == 0) {

		/*
		 * It is time to turn on the symbol cursor.
		 */
		tsp = &gt_ts;
		cdp->cs_flags &= ~(CS_CURON | CS_BLNKON);
		if (tsp->t_stat & CURON) {
			if (tsp->t_stat & BLNKON) {
				cdp->cs_flags |= CS_BLNKON;
			}
			cdp->cs_carea.r_o.p_x = tsp->t_scur.p_x;
			cdp->cs_carea.r_o.p_y = tsp->t_scur.p_y;
			cdp->cs_carea.r_c.p_x = cdp->cs_carea.r_o.p_x + tsp->t_scsiz.s_x;
			cdp->cs_carea.r_c.p_y = cdp->cs_carea.r_o.p_y + tsp->t_scsiz.s_y;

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

v_curoff()
{
	if (gt_curdat.cs_ccnt++ == 0 && (gt_curdat.cs_flags & CS_CURON)) {

		/*
		 * Remove the symbol cursor.
		 */
		invcur();
		gt_curdat.cs_flags &= ~CS_CURON;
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

v_onblnk()
{
	Register struct	curstat	*cdp;	/* pointer to symbol cursor status */

	cdp = &gt_curdat;
	if (--(cdp->cs_bcnt) == 0 && (cdp->cs_flags & CS_BLNKON)) {
		cdp->cs_flags |= CS_CPRES;
		cdp->cs_flags |= CS_OKBLNK;
	}

	return;
}	/* end of v_onblnk() */



/*
 * Routine to stop symbol cursor blink. See comments for v_onblnk().
 */

v_offblnk()
{
	Register struct	curstat	*cdp;	/* pointer to symbol cursor status */

	cdp = &gt_curdat;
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
 * Routine to invert the symbol cursor.
 */

static
invcur()
{
	Register struct	  curstat *cdp;		/* pointer to symbol cursor status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	cdp = &gt_curdat;
	cmdreg = Gcaddr();

	/*
	 * Set up the clipping area to the whole screen.
	 */
	Accwempty();
	Awtcmd(Wpr(RN_ADR0), cmdreg);		/* min x */
	Awtcmd(0, cmdreg);
	Awtcmd(Wpr(RN_ADR1), cmdreg);		/* min y */
	Awtcmd(0, cmdreg);
	Awtcmd(Wpr(RN_ADR2), cmdreg);		/* max x */
	Awtcmd(gt_hw.fg_scm1.s_x, cmdreg);
	Awtcmd(Wpr(RN_ADR3), cmdreg);		/* max y */
	Awtcmd(gt_hw.fg_scm1.s_y, cmdreg);

	/*
	 * Invert the cursor by inverting the colour bit patterns in a special
	 * way.
	 */
	Accwempty();
	Awtcmd(Wpr(RN_CL0), cmdreg);
	Awtcmd(gt_ts.t_invmsk, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);
	Awtcmd(gt_ts.t_invmsk, cmdreg);
	Facwempty();
	Awtcmd(Amove(), cmdreg);
	Awtcmd(cdp->cs_carea.r_o.p_x, cmdreg);
	Awtcmd(cdp->cs_carea.r_c.p_y, cmdreg);
	Awtcmd(Afrct(AR_DCON, COL_01, OPM_EOR), cmdreg);
	Awtcmd(cdp->cs_carea.r_c.p_x, cmdreg);
	Awtcmd(cdp->cs_carea.r_o.p_y, cmdreg);

	return;
}	/* end of invcur() */
