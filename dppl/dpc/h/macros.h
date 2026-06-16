/* macros.h */

/*
 * This file contains macro definitions for the DPPL compiler.
 */

/* 1985-12-03, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Make a value consisting of both the hash value and the position in the
 * linear list.
 */
#define		MAKEHASH(val,pos)	(hashpos)(((val) | ((pos) << HASHSIZSHFT)))

/*
 * Extract the hash value from an element created by MAKEHASH().
 */
#define		GHASHVAL(x)	((x) & (HASHTABSIZE - 1))

/*
 * Extract the position in the linear list from an element created by
 * MAKEHASH().
 */
#define		GHASHPOS(x)	((x) >> HASHSIZSHFT)
