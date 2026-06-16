/* invmsk.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the colour invert mask (i.e. the XOR mask used when e.g. inverting
 * the symbol cursor).
 */

#include	<tvdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_invmsk(imsk)
col_t	imsk;		/* new invert mask */
{
	Register col_t	newmsk;		/* new colour invert mask */

	newmsk = (*gt_trcol)(imsk);
	if (newmsk != gt_ts.t_invmsk) {
		if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
			v_drwfix();
		}
		gt_ts.t_invmsk = newmsk;
	}

	return(DRW_OK);
}	/* end of v_invmsk() */
