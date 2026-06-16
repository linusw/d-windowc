/* gfreesgen.c */

/* 1986-05-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function frees a graphic symbol generator.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_gfresg(gsgn)
Register int	gsgn;		/* the number of the graphic symbol generator to free */
{
	if (gsgn < 0) {
		return(V_ILPARA);	/* illegal parameter */
	}
	if ((gsymghd *)m_find(MR_GSYMB, gsgn) == NULL) {
		return(V_NOTDEF);	/* symbol generator not defined */
	}

	/*
	 * Free the graphic symbol generator.
	 */
	m_free(MR_GSYMB, gsgn);

	return(gsgn);
}	/* end of v_gfresg() */
