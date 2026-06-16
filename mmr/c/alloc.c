/* alloc.c */

/* 1985-09-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Function used to allocate a continuous block of memory.
 * A pointer to the allocted memory is returned or NULL if we failed to
 * allocate the memory.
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
m_alloc(bsize, type, id)
Register long	bsize;		/* number of bytes to allocate */
int		type;		/* linked list type */
int		id;		/* identification */
{
	Register memblk	*amemp1;	/* pointer into allocated list */
	Register memblk	*amemp2;	/* pointer into allocated list */
	Register memblk	*fmemp1;	/* pointer into free list */
	Register memblk	*fmemp2;	/* pointer into free list */
	memblk		*fmempsav;	/* save of pointer to next from the end of free list */
	Register long	left;		/* number of bytes left at the end */

	if (bsize <= 0) {
		return(NULL);
	}

	/*
	 * Always allocate memory chunks whose sizes are multiples of the
	 * size of the memory block header.
	 */
	bsize += 2 * sizeof(memblk) - 1;	/* also add space for the header */
	bsize /= sizeof(memblk);
	bsize *= sizeof(memblk);

	/*
	 * First try to find a big enough memory block in the free list.
	 */
	fmempsav = fmemp1 = &Gm_sfree;
	while ((fmemp2 = fmemp1->m_next) != NULL) {
		if (fmemp2->m_size >= bsize) {

			/*
			 * We have found a big enough block.
			 * Remove the block from the free list.
			 */
			Gm_szfr -= bsize;	/* adjust free list size */
			if (fmemp2->m_size == bsize) {

				/*
				 * It fits exactly.
				 */
				if ((fmemp1->m_next = fmemp2->m_next) == NULL) {
					Gm_efreep = fmemp1;	/* update last pointer */
				}
			}
			else {

				/*
				 * Divide the old free block into one allocated
				 * and one free block.
				 */
				fmemp1->m_next = (memblk *)((char *)fmemp2 + bsize);
				fmemp1 = fmemp1->m_next;
				fmemp1->m_next = fmemp2->m_next;
				fmemp1->m_size = fmemp2->m_size - bsize;
				fmemp2->m_size = bsize;
				if (fmemp1 > Gm_efreep) {
					Gm_efreep = fmemp1;	/* update last pointer */
				}
			}

			/*
			 * Find out where to put the block in the allocated
			 * list (we want to have the list sorted).
			 */
			amemp1 = &Gm_salloc;
			while ((amemp2 = amemp1->m_next) != NULL && amemp2 < fmemp2) {
				amemp1 = amemp2;
			}

			if (amemp2 == NULL) {
				Gm_eallocp = fmemp2;	/* adjust last pointer */
			}
			fmemp2->m_next = amemp2;
			amemp1->m_next = fmemp2;

			/*
			 * Insert the block in the desired linked list.
			 */
			fmemp2->m_type = type;
			fmemp2->m_id = id;
			amemp1 = Gm_lstp + type;
			while ((amemp2 = amemp1->m_ntype) != NULL && amemp2 < fmemp2) {
				amemp1 = amemp2;
			}
			fmemp2->m_ntype = amemp2;
			amemp1->m_ntype = fmemp2;

			return((char *)(fmemp2 + 1));
		}	/* if (fmemp2->m_size >= bsize) */

		fmempsav = fmemp1;	/* when we exit the loop 'fmempsav'
					   will contain a pointer to the
					   block next from the end */
		fmemp1 = fmemp2;
	}	/* while */

	/*
	 * There does not exist a big enough free block. We have to allocate
	 * more memory.
	 * Note that the already allocated and the newly allocated memory must
	 * be continuous.
	 */
	left = 0;
	if (Gm_efreep > Gm_eallocp && Gm_efreep != &Gm_sfree) {

		/*
		 * We already have free memory at the top.
		 */
		left = Gm_efreep->m_size;
	}
	if ((amemp1 = (memblk *)u_sbrk((long)(bsize - left))) == NULL) {
		return(NULL);		/* failed to allocate */
	}

	/*
	 * Adjust free list and total allocated sizes.
	 */
	Gm_szfr -= left;
	Gm_szal += bsize - left;

	/*
	 * If there was memory left at the end, the newly allocated block
	 * shall begin at the same address as the old last free block.
	 */
	if (left != 0) {
		amemp1 = Gm_efreep;
	}

	/*
	 * Append one part of the allocated block to the end of the allocated
	 * list.
	 */
	Gm_eallocp->m_next = amemp1;
	amemp1->m_next = NULL;
	amemp1->m_size = bsize;
	Gm_eallocp = amemp1;

	/*
	 * Insert the block in the desired linked list.
	 */
	amemp1->m_type = type;
	amemp1->m_id = id;
	fmemp1 = Gm_lstp + type;
	while ((fmemp2 = fmemp1->m_ntype) != NULL) {
		fmemp1 = fmemp2;
	}
	amemp1->m_ntype = NULL;
	fmemp1->m_ntype = amemp1;

	/*
	 * Terminate the free list one block before the old last block
	 * if a free block was at the end of the memory.
	 */
	if (left != 0) {
		fmempsav->m_next = NULL;
		Gm_efreep = fmempsav;
	}

	return((char *)(amemp1 + 1));
}	/* end of m_alloc() */
