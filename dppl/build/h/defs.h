/* defs.h */

/*
 * This file contains define's for the Interactive Picture Building program.
 */

/* 1986-04-16, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Mnemonic constants.
 */
#ifndef NULL
#define		NULL		0	/* null pointer */
#endif  NULL
#define		STDIN		0	/* standard input */
#define		STDOUT		1	/* standard output */
#define		STDERR		2	/* standard error output */
#define		OK		0
#define		ERROR		1
#define		NO		0
#define		YES		1
#define		VOID		0	/* void value */
#define		NOTDEF		0	/* not defined value */
#define		NOTUSED		(-2)
#define		USED		(-1)

/*
 * Constants regarding character handling.
 */
#define		CMASK		255	/* avoid negative values */

/*
 * Size constants.
 */
#define		PRIMBLK		32	/* number of primitives to allocate space for each time */
#define		OBJBLK		32	/* number of objects to allocate space for each time */
#define		CBUFSZ		4096	/* size of output buffer, must not be decreased */
#define		ENTBUFSZ	256	/* size of string primitive input buffer */
#define		RDBUFSZ		64	/* size of read buffer */

/*
 * Different types used when accessing the MMR.
 */
#define		MR_PCODE	0	/* picture pseudo code */
#define		MR_STBL		1	/* symbol table */
#define		MR_CONST	2	/* constant table */
#define		MR_STRT		3	/* string table */
#define		MR_LVAR		4	/* local variables area */
#define		MR_ASTK		5	/* arithmetic stack */
#define		MR_LSTK		6	/* logical stack */
#define		MR_SVAL		7	/* string values temporary buffer */
#define		MR_DOT		8	/* dot graphic primitives */
#define		MR_PAINT	9	/* paint graphic primitives */
#define		MR_STRING	10	/* string primitives */
#define		MR_LINE		11	/* line graphic primitives */
#define		MR_BOX		12	/* box graphic primitives */
#define		MR_FBOX		13	/* fillbox graphic primitives */
#define		MR_ELLIP	14	/* ellipse graphic primitives */
#define		MR_PRCNT	15	/* array holding primitive counts */
#define		MR_DATA		16	/* buffer to hold data for picture arguments */
#define		MR_OBJECT	17	/* objects in the drawing area */
#define		MR_STRSAV	18	/* save of entered strings */

#define		MR_COUNT	19	/* number of different types */

/*
 * Error codes returned by the intpict() function. OK is returned if no errors.
 */
#define		MEMERR		1	/* failed to allocate memory */
#define		RECURERR	2	/* recursion */
#define		FLOATERR	3	/* floating point error */
#define		LOOPERR		4	/* infinite loop, i.e. timeout */

/*
 * The different objects in the drawing area.
 */
#define		OB_DOT		0	/* dot */
#define		OB_LINE		1	/* line */
#define		OB_BOX		2	/* box */
#define		OB_FBOX		3	/* fillbox */
#define		OB_ELLIP	4	/* ellipse */
#define		OB_PAINT	5	/* paint */
#define		OB_STR		6	/* string */
#define		OB_PICT		7	/* subpicture */
