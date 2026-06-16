/* talloc.c */

/* 1986-01-31, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function allocates memory to save the symbol (text) contents of a
 * virtual screen.
 * Returns OK if we succeeded to allocate memory, else ERROR.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_talloc(wsp)
Register iwindow *wsp;		/* pointer to internal window status */
{
	Register	int	cnt;		/* counter */
	Register	int	index;		/* index */
	Register struct	txtsav	*sp;
	Register	int	*ip;

	if ((wsp->iw_tsiz.s_x = wsp->iw_vir.r_s.s_x / (wsp->iw_scsiz.s_x + 1)) == 0 ||
	    (wsp->iw_tsiz.s_y = wsp->iw_vir.r_s.s_y / (wsp->iw_scsiz.s_y + 1)) == 0) {
		return(V_SMALL);	/* no text will fit in the virtual screen */
	}

	/*
	 * Allocate memory. Each symbol in the virtual screen occupies a
	 * structure containing the code for the symbol, attribute, and
	 * background and foreground colour for the symbol.
	 */
	if ((ip = (int *)m_alloc(wsp->iw_tsiz.s_y * (wsp->iw_tsiz.s_x * sizeof(struct txtsav) + sizeof(int)),
	    MR_SAVTXT, wsp->iw_wn)) == NULL) {
		return(V_NOMEM);	/* failed to allocate memory */
	}

	/*
	 * Set up indices to the different lines and then fill the
	 * text area with spaces.
	 */
	cnt = wsp->iw_tsiz.s_y;
	index = cnt * sizeof(int);
	do {
		*ip++ = index;
		index += wsp->iw_tsiz.s_x * sizeof(struct txtsav);
	} while (--cnt > 0);
	cnt = wsp->iw_tsiz.s_x * wsp->iw_tsiz.s_y;
	sp = (struct txtsav *)ip;
	do {
		sp->ts_code = ' ';
		sp->ts_attr = 0;
		sp->ts_bcol = wsp->iw_cbcol;
		(sp++)->ts_fcol = wsp->iw_cfcol;
	} while (--cnt > 0);

	return(OK);
}	/* end of v_talloc() */
