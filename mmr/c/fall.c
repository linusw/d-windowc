/* fall.c */

/* 1985-10-13, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function finds the first memory block of type 'type'.
 * A pointer to the memory block is returned or NULL if no such block exist.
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
m_fall(type)
int	type;		/* linked list */
{
	memblk	*memp;		/* pointer to linked list */

	if ((memp = (Gm_lstp + type)->m_ntype) != NULL) {
		return((char *)(memp + 1));
	}

	return(NULL);	/* no such block */
}	/* end of m_fall() */
