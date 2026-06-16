/* defs.h */

/*
 * This file contains definitions for the DPPL linker.
 */

/* 1985-12-12, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Mnemonic constants.
 */
#define		NULL		0	/* null pointer */
#define		VOID		0	/* void value */
#define		OK		0
#define		ERROR		1
#define		NO		0
#define		YES		1
#define		STATIC		0
#define		DYNAMIC		1
#define		FALSE		STATIC
#define		TRUE		(DYNAMIC + 1)
#define		FNDDYN		0	/* find dynamic part pass */
#define		STATGEN		1	/* generate static part pass */

/*
 * Size constants.
 */
#define		SBLKSIZE	2048	/* size of a block holding the static part */
#define		DBLKSIZE	1024	/* size of block holding the dynamic part */

/*
 * Additional symbol flags used internally in the compiler.
 */
#define		F_ERROR		(F_LAST << 1)

/*
 * Flag used to indicate that a picture reference must be included in the
 * dynamic part.
 */
#define		CF_DYNAMIC	(1 << 6)
