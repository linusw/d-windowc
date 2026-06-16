/* find.c */

/* 1985-09-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function finds the first memory block in the linked list indicated
 * by 'type' and with identification 'id'.
 * A pointer to the memory block is returned or NULL if no such block
 * exist.
 */

#include	<mmr.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

char *
m_find(type, id)
int	type;		/* linked list to search */
int	id;		/* identification */
{
	Register memblk	*memp;		/* pointer into linked list */

	memp = (Gm_lstp + type)->m_ntype;
	while (memp != NULL) {
		if (memp->m_id == id) {

			/*
			 * Found the memory block.
			 */
			return((char *)(memp + 1));
		}
		memp = memp->m_ntype;
	}

	return(NULL);		/* no such block exist */
}	/* end of m_find() */
