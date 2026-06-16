/* fanext.c */

/* 1985-10-13, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function finds the next memory block of the same type as that used
 * in the last call to m_fall(). 'pnt' must has been received from an earlier
 * call to m_fall() or m_fanext().
 * A pointer to the memory block is returned or NULL if no such block exist.
 */

#include	<mmr.h>
#include	"../h/defs.h"
#include	"../h/types.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

char *
m_fanext(pnt)
char	*pnt;
{
	Register memblk	*memp;	/* pointer to memory block */

	if ((memp = ((memblk *)pnt - 1)->m_ntype) != NULL) {
		return((char *)(memp + 1));
	}

	return(NULL);		/* no more memory block */
}	/* end of m_fanext() */
