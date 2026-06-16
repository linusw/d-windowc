/* globals.h */

/*
 * Global declarations for the memory management routines.
 */

/* 1985-09-11, Peter Andersson, Dataindustrier DIAB AB */


#ifdef MAIN
#define		COMMON
#else
#define		COMMON		extern
#endif MAIN


/*
 * Dummy headers used as starts of the allocated list and the free list.
 */
COMMON	memblk	Gm_salloc;	/* start of allocated list */
COMMON	memblk	Gm_sfree;	/* start of free list */

/*
 * Total size of memory allocated from u_sbrk() and total size of free list.
 */
COMMON	long	Gm_szal;
COMMON	long	Gm_szfr;

/*
 * Pointers to last block in the allocated list and the free list.
 */
#ifdef MAIN
memblk	*Gm_eallocp = &Gm_salloc;
memblk	*Gm_efreep = &Gm_sfree;
#else
extern	memblk	*Gm_eallocp;
extern	memblk	*Gm_efreep;
#endif MAIN

/*
 * Pointer to dummy headers used as starts of the different list types.
 */
COMMON	memblk	*Gm_lstp;
COMMON	int	Gm_lcnt;	/* number of lists */
