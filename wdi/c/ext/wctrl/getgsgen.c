/* getgsgen.c */

/* 1986-05-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is used to obtain the current data for a graphic symbol
 * generator from the WDI.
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
v_getgsg(gsgn, gsgp, ip, cpp)
Register int	gsgn;		/* the number of the graphic symbol generator */
gsymghd		*gsgp;		/* pointer to header to obtain data */
Register int	*ip;		/* pointer to index array to obtain data */
Register pix_d	*cpp;		/* pointer to coordinate pairs array to obtain data */
{
	gsymghd		*gsgp1;		/* pointer to internal graphic symbol generator header */
	Register int	*ip1;		/* pointer into internal index array */
	Register pix_d	*cpp1;		/* pointer into internal coordinate pairs array */
	Register int	cnt;		/* counter */

	if ((gsgp1 = (gsymghd *)m_find(MR_GSYMB, gsgn)) == NULL) {
		return(V_NOTDEF);	/* graphic symbol generator is not defined */
	}
	gsgp->gsg_csz = gsgp1->gsg_csz;
	gsgp->gsg_min = gsgp1->gsg_min;
	gsgp->gsg_max = gsgp1->gsg_max;

	/*
	 * Copy the index array.
	 */
	ip1 = (int *)(gsgp1 + 1);
	cnt = gsgp->gsg_max - gsgp->gsg_min;
	do {
		*ip++ = *ip1++;
	} while (--cnt >= 0);

	/*
	 * Copy the coordinate pairs array.
	 */
	cpp1 = (pix_d *)ip1;
	cnt = gsgp->gsg_csz;
	do {
		*cpp++ = *cpp1++;
	} while (--cnt > 0);

	return(gsgn);
}	/* end of v_getgsg() */
