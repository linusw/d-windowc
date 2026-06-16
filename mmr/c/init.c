/* init.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function initializes everything for the MMR.
 */

#define		MAIN	/* */

#include	<mmr.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
m_init(lists)
Register int	lists;		/* number of different lists */
{
	Register memblk	*memp;		/* pointer to memory block header */

	if ((Gm_lcnt = lists) <= 0) {
		return(M_ILPARA);
	}
	Gm_salloc.m_next = NULL;
	Gm_sfree.m_next = NULL;
	Gm_eallocp = &Gm_salloc;
	Gm_efreep = &Gm_sfree;
	Gm_szal = 0;
	Gm_szfr = 0;
	if ((Gm_lstp = memp = (memblk *)u_sbrk((long)(lists * sizeof(memblk)))) == NULL) {
		return(M_NOMEM);
	}
	do {
		(memp++)->m_ntype = NULL;
	} while (--lists > 0);

	return(0);
}	/* end of m_init() */
