/* freesgen.c */

/* 1985-10-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function frees a symbol generator if it is not used by any window.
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
v_freesgen(sgn)
Register int	sgn;		/* number of symbol generator to free */
{
	Register int	 i;	/* loop index */
	Register iwindow *wsp;	/* pointer to internal window status */

	if (sgn < 0) {
		return(V_ILPARA);	/* illegal parameter */
	}
	if ((symbgen *)m_find(MR_SGEN, sgn) == NULL) {
		return(V_NOSYMB);	/* symbol generator not defined */
	}

	/*
	 * Check so the symbol generator is not used by any of the windows.
	 */
	for (i = 0 ; i < MAXWINS ; i++) {
		if ((wsp = (iwindow *)m_find(MR_WINDOW, i)) != NULL) {
			if (wsp->iw_symb == sgn || wsp->iw_hdsg == sgn) {
				return(V_USED);		/* symbol generator is in use */
			}
		}
	}

	/*
	 * Free the symbol generator.
	 */
	m_free(MR_SGEN, sgn);

	return(sgn);
}	/* end of v_freesgen() */
