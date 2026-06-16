/* sndicon.c */

/* 1985-10-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Put an icon sequence in the keyboard buffer for a window if appropriate.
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
v_sndicon(iconp)
Register iicon	*iconp;		/* pointer to icon data */
{
	if (((iconp->ii_flags & I_RQST) == 0 || u_siconck(iconp->ii_wn) != 0) &&
	    ((iconp->ii_flags & I_LZERO) == 0 || Gv_wtol[iconp->ii_wn] == 0)) {

		/*
		 * The sequence shall be put on the keyboard buffer for the
		 * window.
		 */
		u_inchar(iconp->ii_wn, &iconp->ii_seq[0], iconp->ii_len, 1);
	}

	return;
}	/* end of v_sndicon() */
