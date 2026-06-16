/* defsgen.c */

/*
 * This file contains functions to define and redefine symbol generators.
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_defsgen()
 *	v_defsymb()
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



/*
 * This function defines a new symbol generator and initializes all font
 * boxes in it to be empty (i.e. no pixels set).
 */

int
v_defsgen(sghp)
Register symbghd *sghp;		/* pointer to symbol generator header */
{
	Register symbgen *sgp;		/* pointer to internal symbol generator header */
	Register word	 *wp;		/* used to clear symbol bitmaps */
	Register int	 sgn;		/* symbol generator number */
	Register int	 fbwidth;	/* width of font box in units of words */
	Register int	 boxsize;	/* total size of font box in units of words */
	Register int	 totsize;	/* total size of symbol generator in units of words */
	char		 *m_alloc();
	char		 *m_find();

	if (sghp->sh_fbs.s_x <= 0 || sghp->sh_fbs.s_y <= 0 ||
	    sghp->sh_min < 0 || sghp->sh_max > 255 || sghp->sh_min > sghp->sh_max) {
		return(V_ILPARA);	/* illegal parameter */
	}

	/*
	 * Find a free symbol generator number.
	 */
	for (sgn = 0 ; (symbgen *)m_find(MR_SGEN, sgn) != NULL ; sgn++)
		;

	/*
	 * Do some computations.
	 */
	fbwidth = (sghp->sh_fbs.s_x + sizeof(word) * BYTEBITS - 1) / (sizeof(word) * BYTEBITS);
	boxsize = sghp->sh_fbs.s_y * fbwidth;
	totsize = (sghp->sh_max - sghp->sh_min + 1) * boxsize;

	/*
	 * Allocate memory for the symbol generator.
	 */
	if ((sgp = (symbgen *)m_alloc((long)(sizeof(symbgen) + totsize * sizeof(word)),
	     MR_SGEN, sgn)) == NULL) {
		return(V_NOMEM);	/* no memory left */
	}

	/*
	 * Initialize the symbol generator header.
	 */
	sgp->sg_fbs.s_x = sghp->sh_fbs.s_x;
	sgp->sg_fbs.s_y = sghp->sh_fbs.s_y;
	sgp->sg_mincode = sghp->sh_min;
	sgp->sg_maxcode = sghp->sh_max;
	sgp->sg_fbwidth = fbwidth;
	sgp->sg_boxsize = boxsize;

	/*
	 * Clear the font box bitmaps.
	 */
	wp = (word *)(sgp + 1);
	do {
		*wp++ = 0;
	} while (--totsize > 0);

	return(sgn);
}	/* end of v_defsgen() */



/*
 * Define one or more symbols in a symbol generator.
 */

int
v_defsymb(sgn, mincode, maxcode, sbpp)
int		sgn;		/* symbol generator number */
Register int	mincode;	/* code of first symbol to define */
Register int	maxcode;	/* code of last symbol to define */
Register word	*sbpp;		/* pointer to bitmaps for symbols */
{
	Register symbgen *sgp;		/* pointer to symbol generator */
	Register word	 *wp;		/* destination of symbol bitmaps */
	Register int	 wcnt;		/* word counter */
	char		 *m_find();

	if ((sgp = (symbgen *)m_find(MR_SGEN, sgn)) == NULL) {
		return(V_NOTDEF);	/* symbol generator not defined */
	}
	if (mincode < sgp->sg_mincode || maxcode > sgp->sg_maxcode) {
		return(V_ILPARA);
	}

	/*
	 * Copy the bitmaps of the symbols.
	 */
	wp = (word *)(sgp + 1) + (mincode - sgp->sg_mincode) * sgp->sg_boxsize;
	wcnt = (maxcode - mincode + 1) * sgp->sg_boxsize;
	do {
		*wp++ = *sbpp++;
	} while (--wcnt > 0);

	return(sgn);
}	/* end of v_defsymb() */
