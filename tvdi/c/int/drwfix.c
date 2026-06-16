/* drwfix.c */

/*
 * This file contains functions to remove the mouse pointer, an inverted icon,
 * and the symbol cursor and then prepare the ACRTC for drawing when we know
 * that we have to do graphical operations.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_drwfix()
 *	v_fixcp()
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
 * Remove (if necessary) the mouse pointer, an inverted icon, and the symbol
 * cursor and then set up the ACRTC.
 */

v_drwfix()
{
#ifdef BLINK
	/*
	 * Stop symbol cursor blink.
	 */
	v_offblnk();
#endif BLINK

	/*
	 * Remove mouse pointer.
	 */
	v_mpoff();

	/*
	 * Remove symbol cursor.
	 */
	v_curoff();

	/*
	 * Set a flag indicating that we have done the above things.
	 */
	gt_draw.ds_flags |= DS_DRRDY;

	return;
}	/* end of v_drwfix() */



/*
 * This function loads the colour registers, the pattern registers, and the
 * pattern RAM for drawing on the terminal.
 */

v_fixcp()
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  word	  *pp;		/* used to load pattern RAM */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  int	  n;		/* counter */

	gt_draw.ds_flags |= DS_CPTN;	/* mark registers and pattern RAM to have been loaded */
	tsp = &gt_ts;
	cmdreg = Gcaddr();
	n = PRAMHEIGHT;
	pp = &tsp->t_pattrn[0];

	Accwempty();
	Awtcmd(Wpr(RN_CL0), cmdreg);
	Awtcmd(tsp->t_mtbcol, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);
	Awtcmd(tsp->t_mtfcol, cmdreg);
	Awtcmd(Wpr(RN_CCMP), cmdreg);
	Awtcmd(tsp->t_ccmp, cmdreg);
	Awtcmd(Wpr(RN_PRC1), cmdreg);
	Awtcmd(tsp->t_prc1, cmdreg);
	Accwempty();
	Awtcmd(Wpr(RN_PRC2), cmdreg);
	Awtcmd(tsp->t_prc2, cmdreg);
	Awtcmd(Wpr(RN_ADR0), cmdreg);
	Awtcmd(tsp->t_clar.r_o.p_x, cmdreg);
	Awtcmd(Wpr(RN_ADR1), cmdreg);
	Awtcmd(tsp->t_clar.r_o.p_y, cmdreg);
	Awtcmd(Wpr(RN_ADR2), cmdreg);
	Awtcmd(tsp->t_clar.r_c.p_x, cmdreg);
	Facwempty();
	Awtcmd(Wpr(RN_ADR3), cmdreg);
	Awtcmd(tsp->t_clar.r_c.p_y, cmdreg);
	Awtcmd(Wptn(0), cmdreg);
	Awtcmd(n, cmdreg);
	do {
		Facwempty();
		Awtcmd(*pp++, cmdreg);
	} while (--n > 0);

	return;
}	/* end of v_fixcp() */
