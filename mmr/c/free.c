/* free.c */

/* 1985-09-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Free all memory blocks in the linked list indicated by 'type' and with
 * identification 'id'.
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

void
m_free(type, id)
int	type;		/* linked list type */
int	id;		/* identification */
{
	Register memblk	*memp1;		/* pointer into linked list */
	Register memblk	*memp2;		/* pointer into linked list */

	memp1 = (Gm_lstp + type)->m_ntype;
	while (memp1 != NULL) {
		memp2 = memp1->m_ntype;
		if (memp1->m_id == id) {

			/*
			 * This memory block shall be freed.
			 */
			m_free1((char *)(memp1 + 1));
		}
		memp1 = memp2;
	}

	return;
}	/* end of m_free() */
