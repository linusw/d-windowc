/* move1.c */

/* 1986-06-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Move the memory block pointed to by 'pnt' so the new type becomes 'dtype'
 * and the new id. 'did'.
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
m_move1(pnt, dtype, did)
char	*pnt;		/* pointer to memory block to move */
int	dtype;		/* the new type */
int	did;		/* the new id. */
{
	Register memblk	*mvlp;	/* pointer to header of block to move */
	Register memblk	*memp1;	/* pointer into linked list */
	Register memblk	*memp2;	/* pointer into linked list */

	mvlp = (memblk *)pnt - 1;	/* point to header */

	/*
	 * Remove the memory block from the old type linked list.
	 */
	memp1 = Gm_lstp + mvlp->m_type;
	while ((memp2 = memp1->m_ntype) != NULL) {
		if (memp2 == mvlp) {

			/*
			 * Found it.
			 */
			memp1->m_ntype = memp2->m_ntype;

			/*
			 * Insert the block in the desired linked list.
			 */
			mvlp->m_type = dtype;
			mvlp->m_id = did;
			memp1 = Gm_lstp + dtype;
			while ((memp2 = memp1->m_ntype) != NULL) {
				memp1 = memp2;
			}
			mvlp->m_ntype = NULL;
			memp1->m_ntype = mvlp;
			break;
		}
		memp1 = memp2;
	}

	return;
}	/* end of m_move1() */
