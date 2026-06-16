/* drawbg.c */

/* 1985-10-28, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function draws the background.
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_drawbg()
{
	Register winpart *wrp;	/* pointer to background parts */
	Register int	 i;	/* counter */

	i = Gv_rcnt[MAXWINS];
	wrp = Gv_wpp[MAXWINS];
#ifdef BLINK
	v_offblnk();
#endif BLINK
	v_mpoff();
	while (--i >= 0) {
		v_clrbgr(wrp++);
	}
	v_mpon();
#ifdef BLINK
	v_onblnk();
#endif BLINK

	return;
}	/* end of v_drawbg() */
