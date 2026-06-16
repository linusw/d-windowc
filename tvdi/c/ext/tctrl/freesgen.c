/* freesgen.c */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function frees a symbol generator if it is not currently used by the
 * terminal.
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
v_freesgen(sgn)
Register int	sgn;		/* number of symbol generator to free */
{
	char		 *m_find();

	if (sgn < 0) {
		return(V_ILPARA);	/* illegal parameter */
	}
	if ((symbgen *)m_find(MR_SGEN, sgn) == NULL) {
		return(V_NOSYMB);	/* symbol generator not defined */
	}

	/*
	 * Check so the symbol generator is not currently used by the
	 * terminal.
	 */
	if (gt_ts.t_symb == sgn) {
		return(V_USED);
	}

	/*
	 * Free the symbol generator.
	 */
	m_free(MR_SGEN, sgn);

	return(sgn);
}	/* end of v_freesgen() */
