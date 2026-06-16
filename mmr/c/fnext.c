/* fnext.c */

/* 1985-09-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function finds the next memory block with the same identification as
 * that used in the last call to m_find(). 'pnt' must has been received from
 * an earlier call to m_find() or m_fnext().
 * A pointer to the memory block is returned or NULL if no such block
 * exist.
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
m_fnext(pnt)
char	*pnt;
{
	Register memblk	*memp;		/* pointer into linked list */
	Register int	id;		/* identification */

	memp = (memblk *)pnt - 1;
	id = memp->m_id;
	while ((memp = memp->m_ntype) != NULL) {
		if (memp->m_id == id) {

			/*
			 * Found the memory block.
			 */
			return((char *)(memp + 1));
		}
	}

	return(NULL);		/* no more such block exist */
}	/* end of m_fnext() */
