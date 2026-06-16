/* gdefsgen.c */

/*
 * This file contains functions to define and redefine graphic symbol
 * generators.
 */

/* 1986-05-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_gdefsg()
 *	v_defgsym()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function defines a new graphic symbol generator and initializes all
 * symbols in it to be empty (i.e. no polylines).
 */

int
v_gdefsg(gsgp)
Register gsymghd *gsgp;		/* pointer to graphic symbol generator data */
{
	Register gsymghd *gsgp2;	/* pointer to internal symbol generator data */
	Register int	 *ip;		/* used to copy the index array */
	Register pix_d	 *cpp;		/* used to copy the coordinate pairs */
	Register int	 gscnt;		/* number of graphic symbols in generator */
	Register int	 gsgn;		/* graphic symbol generator number */

	gscnt = gsgp->gsg_max - gsgp->gsg_min + 1;
	if (gsgp->gsg_min < 0 || gsgp->gsg_max > 255 || gscnt <= 0) {
		return(V_ILPARA);	/* illegal parameters */
	}

	/*
	 * Find a free graphic symbol generator number.
	 */
	for (gsgn = 0 ; (gsymghd *)m_find(MR_GSYMB, gsgn) != NULL ; gsgn++)
		;

	/*
	 * Allocate memory for the graphic symbol generator.
	 */
	if ((gsgp2 = (gsymghd *)m_alloc((long)(sizeof(gsymghd) + gscnt * sizeof(int) +
	     gsgp->gsg_csz * sizeof(pix_d)), MR_GSYMB, gsgn)) == NULL) {
		return(V_NOMEM);	/* failed to allocate memory */
	}
	gsgp2->gsg_csz = gsgp->gsg_csz;
	gsgp2->gsg_min = gsgp->gsg_min;
	gsgp2->gsg_max = gsgp->gsg_max;

	/*
	 * Clear the index area.
	 */
	ip = (int *)(gsgp2 + 1);
	do {
		*ip++ = 0;
	} while (--gscnt > 0);

	/*
	 * Clear the coordinate pairs area.
	 */
	cpp = (pix_d *)ip;
	gscnt = gsgp2->gsg_csz;
	do {
		*cpp++ = 0;
	} while (--gscnt > 0);

	return(gsgn);
}	/* end of v_gdefsg() */



/*
 * Define the symbols in a graphic symbol generator.
 */

int
v_defgsym(gsgn, ip, cpp)
int		gsgn;		/* graphic symbol generator number */
Register int	*ip;		/* pointer to index array */
Register pix_d	*cpp;		/* pointer to coordinate pairs array */
{
	gsymghd		*gsgp;		/* pointer to graphic symbol generator header */
	Register int	scnt;		/* number of symbols in generator */
	Register int	scnt1;		/* number of symbols in generator */
	Register int	cnt;		/* counter */
	Register int	*ip1;		/* pointer into index array */
	Register pix_d	*cpp1;		/* pointer into coordinate pairs array */
	pix_d		*cpplast;	/* pointer beyond coordinate pairs array */

	if ((gsgp = (gsymghd *)m_find(MR_GSYMB, gsgn)) == NULL) {
		return(V_NOTDEF);	/* graphic symbol generator is not defined */
	}

	/*
	 * Make sure that the structure of the graphic symbol data is correct.
	 */
	scnt = scnt1 = gsgp->gsg_max - gsgp->gsg_min + 1;
	cpplast = cpp + gsgp->gsg_csz;
	ip1 = ip;
	do {
		if (*ip1 < 0) {
			goto ilpara;
		}
		cpp1 = cpp + *ip1++;
		for ( ; ; ) {
			if (cpp1 >= cpplast) {
				goto ilpara;
			}
			if ((cnt = *cpp1++) <= 0) {
				break;		/* end of symbol */
			}
			if (cpp1 + 2 * cnt >= cpplast) {
				goto ilpara;
			}

			/*
			 * Check for correct coordinates.
			 */
			do {
				if (*cpp1 < 0 || *cpp1 >= GSYMBNSZ ||
				    *(cpp1 + 1) < 0 || *(cpp1 + 1) >= GSYMBNSZ) {
					goto ilpara;
				}
				cpp1 += 2;
			} while (--cnt > 0);
		}
	} while (--scnt > 0);

	/*
	 * Copy the indices and the coordinates.
	 */
	ip1 = (int *)(gsgp + 1);
	do {
		*ip1++ = *ip++;
	} while (--scnt1 > 0);
	cpp1 = (pix_d *)ip1;
	cnt = gsgp->gsg_csz;
	do {
		*cpp1++ = *cpp++;
	} while (--cnt > 0);

	return(gsgn);

ilpara:		/* come here if the structure of the data is incorrect */
	return(V_ILPARA);
}	/* end of v_defgsym() */
