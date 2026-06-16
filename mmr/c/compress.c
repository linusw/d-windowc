/* compress.c */

/*
 * This file contains functions used to compress memory. I.e. copy allocated
 * blocks so they all are adjacent and the free memory is at the top.
 * The freed memory are given back to another resource (through u_sbrk()).
 */

/* 1985-11-01, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	m_compress()
 *	m_wrdcpy()
 */

#include	<mmr.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef ANSICC
#ifdef __STDC__
#ifndef ASM
static
#endif /* ASM */
void	m_wrdcpy(word *, word *, long);
#endif /* __STDC__ */
#endif /* ANSICC */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Compress memory.
 */

void
m_compress()
{
	Register memblk	*flp1;		/* pointer into free list */
	Register memblk	*alptmp;	/* temporary pointer into allocated list */
	Register memblk	*alp2;		/* various uses */
	Register memblk	*alpsav;	/* save of start of allocated blocks chunk */
	memblk		*alp1;		/* pointer to last block in chunk */
	memblk		*alplst;	/* pointer into list type array */
	memblk		*flpnext;	/* save of next block in free list */
	word		*sp;		/* source pointer for copy */
	word		*dp;		/* destination pointer for copy */
	Register int	i;		/* loop index */
	Register long	freesz;		/* total free size */
	Register long	size;		/* size to copy */

	freesz = 0;
	flp1 = Gm_sfree.m_next;

	/*
	 * Find the last allocated block before the first free block.
	 */
	alp1 = &Gm_salloc;
	while ((alp2 = alp1->m_next) != NULL && alp2 < flp1) {
		alp1 = alp2;
	}

	/*
	 * Go through all the blocks in the free list.
	 */
	while (flp1 != NULL) {
		freesz += flp1->m_size;
		flpnext = flp1->m_next;	/* this value may be destroyed so save it */

		/*
		 * Find the next chunk of allocated blocks.
		 */
		alpsav = alp1;		/* save pointer to last block in last chunk */
		while ((alp2 = alp1->m_next) != NULL && (flp1->m_next == NULL || alp2 < flp1->m_next)) {
			alp1 = alp2;
		}

		if (alp1 != alpsav) {

			/*
			 * There are allocated blocks here to copy. First
			 * save pointers and size for the area to copy.
			 */
			sp = (word *)alpsav->m_next;
			dp = (word *)((char *)sp - freesz);
			size = (long)((char *)alp1 - (char *)alpsav->m_next + alp1->m_size);

			/*
			 * Adjust pointers in the linked list.
			 */
			alp2 = alpsav;
			while (alp2 == &Gm_salloc || (alp2 != NULL && alp2 < alp1)) {
				alptmp = alp2;
				alp2 = alp2->m_next;
				alptmp->m_next = (memblk *)((char *)alptmp->m_next - freesz);
			}

			/*
			 * Go through all the type lists and adjust pointers
			 * there if they point into the area to be copied.
			 */
			alplst = Gm_lstp;
			for (i = 0 ; i < Gm_lcnt ; i++) {
				alp2 = alplst;
				while (alp2->m_ntype != NULL) {
					alptmp = alp2;
					alp2 = alp2->m_ntype;
					if (alptmp->m_ntype > flp1 && alptmp->m_ntype <= alp1) {
						alptmp->m_ntype =
							(memblk *)((char *)alptmp->m_ntype - freesz);
					}
				}
				alplst++;
			}

			/*
			 * Copy the memory downwards.
			 */
			m_wrdcpy(sp, dp, size);

			/*
			 * Adjust pointer to the last allocated block in the
			 * moved memory.
			 */
			alp1 = (memblk *)((char *)alp1 - freesz);
		}
		flp1 = flpnext;
	}

	/*
	 * Find the last allocated block.
	 */
	alp1 = &Gm_salloc;
	while ((alp2 = alp1->m_next) != NULL) {
		alp1 = alp2;
	}
	Gm_eallocp = alp1;

	/*
	 * Give any freed memory back to another resource.
	 */
	if (freesz != 0) {
		u_sbrk((long)(-freesz));
		Gm_sfree.m_next = NULL;
		Gm_efreep = &Gm_sfree;
		Gm_szfr = 0;		/* no free list */
		Gm_szal -= freesz;	/* adjust total allocated size */
	}

	return;
}	/* end of m_compress() */



#ifndef ASM

/*
 * Copy the specified number of bytes from one area to another. The size
 * must be even.
 */

static void
m_wrdcpy(sp, dp, size)
Register word	*sp;		/* source pointer */
Register word	*dp;		/* destination pointer */
long		size;		/* number of bytes to copy */
{
	Register long	sizw;	/* number of words to copy */

	sizw = size / sizeof(word);
	while (--sizw >= 0) {
		*dp++ = *sp++;
	}

	return;
}	/* end of wrdcpy() */

#endif ASM
