/* defs.h */

/*
 * This file contains global declarations for the "TVDI".
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Mouse status flags.
 */
#define		PD_ON		BITPOS(0)	/* mouse pointer enabled flag */
#define		PD_HCROSS	BITPOS(1)	/* haircross mouse pointer */

/*
 * Status flags for the internal terminal status.
 */
#define		CURON		BITPOS(0)	/* symbol cursor enabled */
#define		BLNKON		BITPOS(1)	/* symbol cursor blink enabled */
#define		OFFEP		BITPOS(2)	/* do not draw last point in line */
#define		HCROSS		BITPOS(3)	/* haircross area set */
#define		BPLANES		BITPOS(4)	/* just some of the bitplanes
						   shall be affected by drawing */
#define		SPECOMOD	BITPOS(5)	/* special colour operation mode */
#define		NOSYMB		BITPOS(6)	/* no symbol generator assigned to terminal */

/*
 * Flags in the 'ds_flags' member of the drawstat structure.
 */
#define		DS_DRRDY	BITPOS(0)	/* we are prepared for drawing flag */
#define		DS_CPTN		BITPOS(1)	/* colour regs and pattern param. set up */

/*
 * Flags in the 'cs_flags' member of the symbol cursor status structure.
 */
#define		CS_CURON	BITPOS(0)	/* cursor on */
#define		CS_BLNKON	BITPOS(1)	/* cursor blink on */
#define		CS_OKBLNK	BITPOS(2)	/* OK to blink cursor flag */
#define		CS_CPRES	BITPOS(3)	/* state of blinking cursor */

/*
 * Mnemonic constants.
 */
#define		NULL		0		/* null pointer */
#define		NO		0
#define		YES		1
#define		OFF		0
#define		ON		1
#define		OK		0
#define		ERROR		1
#define		NOTUSED		0
#define		USED		1
#define		BYTEBITS	8		/* number of bits in a byte */
#define		NOT_DEF		0		/* not defined until init */
#define		VOID		0		/* void value */

/*
 * Names of different linked lists used when accessing the MMR routines.
 * NOTE: If more lists are added, the MR_LISTS constant in the file wdi.h
 *       MUST be increased.
 */
#define		MR_SGEN		0	/* symbol sets (bitmaps) */
#define		MR_GSYMB	1	/* graphic symbol sets */
#define		MR_TEMP		2	/* temporary */
