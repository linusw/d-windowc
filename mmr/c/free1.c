/* free1.c */

/* 1985-09-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Free the memory block pointed to by 'pnt'.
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
m_free1(pnt)
char	*pnt;		/* pointer to memory block to free */
{
	Register memblk	*unlp;	/* pointer to header of block to free */
	Register memblk	*llmp1;	/* pointer into linked list */
	Register memblk	*llmp2;	/* pointer into linked list */

	unlp = (memblk *)pnt - 1;	/* point to header */

	/*
	 * Remove the memory block from the type linked list.
	 */
	llmp1 = Gm_lstp + unlp->m_type;
	while ((llmp2 = llmp1->m_ntype) != NULL) {
		if (llmp2 == unlp) {

			/*
			 * Found it.
			 */
			llmp1->m_ntype = llmp2->m_ntype;
			break;
		}
		llmp1 = llmp2;
	}

	/*
	 * Unlink the block from the allocated list and insert it in the free
	 * list.
	 * First find the previous block in the allocated list.
	 */
	llmp1 = &Gm_salloc;
	while ((llmp2 = llmp1->m_next) != NULL) {
		if (llmp2 == unlp) {

			/*
			 * Found the block, unlink it.
			 */
			if ((llmp1->m_next = llmp2->m_next) == NULL) {
				Gm_eallocp = llmp1;	/* update last pointer */
			}

			/*
			 * Adjust the size of the free list.
			 */
			Gm_szfr += unlp->m_size;

			/*
			 * Insert the block in the free list.
			 */
			llmp1 = &Gm_sfree;
			if (llmp1->m_next == NULL) {

				/*
				 * The free list is empty.
				 */
				llmp1->m_next = unlp;
				unlp->m_next = NULL;
				Gm_efreep = unlp;	/* update last pointer */
			}
			else {
				while ((llmp2 = llmp1->m_next) != NULL && llmp2 < unlp) {
					llmp1 = llmp2;
				}

				/*
				 * Insert it in the list. However try to
				 * concatenate the block with adjacent blocks.
				 */
				if (unlp > Gm_sfree.m_next &&
				    (char *)llmp1 + llmp1->m_size == (char *)unlp) {

					/*
					 * The freed block can be appened
					 * behind an old free block.
					 */
					llmp1->m_size += unlp->m_size;
					unlp = llmp1;
				}
				else {
					if ((unlp->m_next = llmp2) == NULL) {
						Gm_efreep = unlp;	/* update last pointer */
					}
					llmp1->m_next = unlp;
				}
				if (unlp < Gm_efreep && (char *)unlp + unlp->m_size == (char *)llmp2) {

					/*
					 * An already free block can be appened
					 * behind the newly freed block.
					 */
					unlp->m_size += llmp2->m_size;
					if ((unlp->m_next = llmp2->m_next) == NULL) {
						Gm_efreep = unlp;	/* update last pointer */
					}
				}
			}
			break;		/* exit while loop */
		}
		llmp1 = llmp2;
	}

	return;
}	/* end of m_free1() */
