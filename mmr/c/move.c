/* move.c */

/* 1986-06-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Change the type and id. of all memory blocks of type 'stype' and id. 'sid'
 * to 'dtype' and 'did' respectively.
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
m_move(stype, sid, dtype, did)
int	stype;		/* type of the memory blocks to move */
int	sid;		/* id. of the memory blocks to move */
int	dtype;		/* new type */
int	did;		/* new id. */
{
	Register memblk	*memp1;		/* pointer into linked list */
	Register memblk	*memp2;		/* pointer into linked list */

	if (stype != dtype || sid != did) {
		memp1 = (Gm_lstp + stype);
		while (memp1 != NULL) {
			memp2 = memp1->m_ntype;
			if (memp1->m_id == sid) {

				/*
				 * This memory block shall be moved.
				 */
				m_move1((char *)(memp1 + 1), dtype, did);
			}
			memp1 = memp2;
		}
	}

	return;
}	/* end of m_move() */
