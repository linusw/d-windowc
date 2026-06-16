/* invicon.c */

/* 1985-09-20, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Invert the icon indicated by the 'inv_area' member of the invstruc
 * structure.
 */

#include	<wdi.h>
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

void
v_invicon()
{
	Register struct	  invstruc *invp;	/* pointer to icon to invert data */
	Register	  winpart  *wrp;	/* pointer to window parts */
	Register volatile word	   *cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	   n;		/* number of window parts for window */

	invp = &Gv_inv;

	/*
	 * Remove mouse pointer if not done before.
	 */
	v_mpoff();
	wrp = Gv_wpp[invp->inv_wn];
	n = Gv_rcnt[invp->inv_wn];
	cmdreg = GCADDR();

	/*
	 * Go through all the window parts and execute a fill command on each
	 * of them.
	 */
	while (--n >= 0) {
		if (wrp->wp_flg & B_NOTEMPTY) {

			/*
			 * Set up the clipping area to this window part.
			 */
			ACCWEMPTY();
			AWTCMD(Wpr(RN_ADR0), cmdreg);		/* min x */
			AWTCMD(wrp->wp_nb.r_o.p_x, cmdreg);
			AWTCMD(Wpr(RN_ADR1), cmdreg);		/* min y */
			AWTCMD(wrp->wp_nb.r_o.p_y, cmdreg);
			AWTCMD(Wpr(RN_ADR2), cmdreg);		/* max x */
			AWTCMD(wrp->wp_nb.r_c.p_x, cmdreg);
			AWTCMD(Wpr(RN_ADR3), cmdreg);		/* max y */
			AWTCMD(wrp->wp_nb.r_c.p_y, cmdreg);

			/*
			 * Invert the colour bit pattern in a special way.
			 */
			ACCWEMPTY();
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(invp->inv_msk, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(invp->inv_msk, cmdreg);
			FACWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(invp->inv_area.r_o.p_x, cmdreg);
			AWTCMD(invp->inv_area.r_c.p_y, cmdreg);
			AWTCMD(Afrct(AR_DCON, COL_01, OPM_EOR), cmdreg);
			AWTCMD(invp->inv_area.r_c.p_x, cmdreg);
			AWTCMD(invp->inv_area.r_o.p_y, cmdreg);
		}

		/*
		 * Next window part.
		 */
		wrp++;
	}

	/*
	 * Turn the mouse pointer on if we turned it off above.
	 */
	v_mpon();

	return;
}	/* end of v_invicon() */
