/* stat.c */

/* 1986-04-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function is used to find out the total size of the allocated memory
 * (through u_sbrk()) and the total size of the free list.
 */

#include	<mmr.h>
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
m_stat(ap, fp)
long	*ap;	/* pointer to where to put total allocated size */
long	*fp;	/* pointer to where to put size of free list */
{
	*ap = Gm_szal;
	*fp = Gm_szfr;

	return;
}	/* end of m_stat() */
