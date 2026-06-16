/* defs.h */

/*
 * This file contains global declarations for the "WDI".
 */

/* 1985-09-03, Peter Andersson, Dataindustrier DIAB AB */


/*
 * If this is not an ANSI C compiler it will not understand the 'const'
 * type.
 */
#ifndef __STDC__
#ifndef const
#define const /* as empty */
#endif
#ifndef volatile
#define volatile /* as empty */
#endif
#endif  /* __STDC__ */

/*
 * Number of different border types.
 */
#define		MAXBORDER	17

/*
 * The maximal size of a window (in order to avoid overflow).
 */
/* #define	MAXWINSIZE	((unsigned pix_d)(~0)/4) */
#define		MAXWINSIZE	16383

/*
 * The maximal total number of rectangles which the windows and the background
 * can be divided into.
 * WARNING: This number has been chosen ad hoc. I have not found an expression
 * for it.
 */
#define		PARTOTMAX	(MAXWINS * MAXWINS)

/*
 * The maximal number of rectangles that may be obtained temporarely when
 * dividing a window into rectangles.
 * WARNING: This number has been chosen ad hoc. I have not found an expression
 * for it.
 */
#define		PARTMPMAX	((MAXWINS - 1) * (MAXWINS - 1))

/*
 * The size of the paint FIFO buffer. Each entry consists of 3 words.
 */
#define		PAINTBSZ	((PARTMPMAX * sizeof(winpart)) / (3 * sizeof(word)))

/*
 * Number of different border boxes.
 */
#define		BOXCOUNT	7

/*
 * The width of the different borders and some other constants concerning
 * borders.
 */
#define		NOBWIDTH	0	/* width of no border */
#define		SLBWIDTH	3	/* width of single line border */
#define		DOUTBLINE	1	/* distance from outer side of border
					   to the outer border line
					   (double lines border) */
#define		DINBLINE	2	/* distance from inner side of border
					   to the inner border line
					   (double lines border) */

/*
 * Flags used to indicate which parts of the border that can hold a box.
 */
#define		BD_LEFT		BITPOS(0)	/* left side */
#define		BD_RIGHT	BITPOS(1)	/* right side */
#define		BD_UP		BITPOS(2)	/* upper side */
#define		BD_DOWN		BITPOS(3)	/* lower side */
#define		BD_ULC		BITPOS(4)	/* upper left corner */
#define		BD_URC		BITPOS(5)	/* upper right corner */
#define		BD_DLC		BITPOS(6)	/* lower left corner */
#define		BD_DRC		BITPOS(7)	/* lower right corner */

/*
 * Flags used to indicate if the visible part indicators are visible.
 */
#define		BXI_VIND	BITPOS(BX_LAST + 1)	/* vertical visible indicator */
#define		BXI_HIND	BITPOS(BX_LAST + 2)	/* horizontal visible indicator */

/*
 * Icon flags used internally by the WDI.
 */
#define		II_PSND		BITPOS(I_LAST + 1)	/* icon is pending to be sent */

/*
 * Constants used when determining which action to be taken when a border
 * box has been used.
 */
#define		BA_CLOS		0		/* close window */
#define		BA_MOVE		1		/* move window */
#define		BA_SIZE		2		/* change size of window */
#define		BA_USCR		3		/* scroll up */
#define		BA_DSCR		4		/* scroll down */
#define		BA_LSCR		5		/* scroll left */
#define		BA_RSCR		6		/* scroll right */

/*
 * Mouse status flags.
 */
#define		PD_OLAP		BITPOS(0)	/* overlap computed or not */
#define		PD_ON		BITPOS(1)	/* mouse pointer enabled flag */
#define		PD_MPOFF	BITPOS(2)	/* mouse pointer not visible for this window */
#define		PD_HCROSS	BITPOS(3)	/* haircross mouse pointer */
#define		PD_ICSND	BITPOS(4)	/* icons pending to be sent */

/*
 * Status flags for the internal window status.
 */
#define		OFFEP		BITPOS(0)	/* do not draw last point in line */
#define		BPLANES		BITPOS(1)	/* just some of the bitplanes
						   shall be affected by drawing */
#define		SPECOMOD	BITPOS(2)	/* special colour operation mode */
#define		PTNCLR		BITPOS(3)	/* all bits cleared in pattern */
#define		PTNSET		BITPOS(4)	/* all bits set in pattern */
#define		UNDLINE		BITPOS(5)	/* underline symbol attribute enabled */
#define		BMNUPD		BITPOS(6)	/* bitmap save not updated */
#define		MPOVER		BITPOS(7)	/* overlapped by mouse pointer */
#define		HCROSS		BITPOS(8)	/* haircross area set */
#define		MPOFF		BITPOS(9)	/* mouse pointer not visible */
#define		INVHEAD		BITPOS(10)	/* invert header */
#define		INVTOP		BITPOS(11)	/* invert top window header */
#define		SZHINT		BITPOS(12)	/* size hint given */

/*
 * Symbol attribute flags used when saving the text contents of a window.
 */
#define		AT_ULIN		BITPOS(0)	/* underline attribute */

/*
 * Flags indicating if the border (and if so which border) is included in
 * a rectangle.
 */
#define		B_LEFT		BITPOS(0)
#define		B_RIGHT		BITPOS(1)
#define		B_UP		BITPOS(2)
#define		B_LOW		BITPOS(3)
#define		B_MASK		(B_LEFT | B_RIGHT | B_UP | B_LOW)
#define		B_NOTEMPTY	BITPOS(4)
#define		B_SCROLL	BITPOS(5)	/* flag saying that this part has been scrolled */

/*
 * Flags in the 'bm_flags' member of the bmustat structure.
 */
#define		BM_WAMOD	BITPOS(0)	/* work area has not been saved */
#define		BM_WAUSED	BITPOS(1)	/* work area is used */

/*
 * Flags in the 'ds_flags' member of the drawstat structure.
 */
#define		DS_DRRDY	BITPOS(0)	/* we are prepared for drawing flag */
#define		DS_MPON		BITPOS(1)	/* mouse pointer removed */
#define		DS_INVON	BITPOS(2)	/* inverted icon removed */
#define		DS_CURON	BITPOS(3)	/* symbol cursor removed */
#define		DS_CPTN		BITPOS(4)	/* colour regs and pattern param. set up */

/*
 * Flags in the 'cs_flags' member of the symbol cursor status structure.
 */
#define		CS_CURON	BITPOS(0)	/* cursor on in window */
#define		CS_BLNKON	BITPOS(1)	/* blink on in window */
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
#define		NOTSETUP	(MAXWINS + 1)	/* pattern not set up for window */
#define		BYTEBITS	8		/* number of bits in a byte */
#define		NOT_DEF		0		/* not defined until init */
#define		VOID		0		/* void value */

/*
 * Names of different linked lists used when accessing the MMR routines.
 * NOTE: If more lists are added, the MR_LISTS constant in the file wdi.h
 *       MUST be increased.
 */
#define		MR_WINDOW	0	/* window status structures */
#define		MR_BITMAP	1	/* window bitmap save areas */
#define		MR_SAVTXT	2	/* window text save areas */
#define		MR_ICON		3	/* icons */
#define		MR_SGEN		4	/* symbol sets (bitmaps) */
#define		MR_GSYMB	5	/* graphic symbol sets */
#define		MR_CPTXT	6	/* text copy buffer */
#define		MR_TEMP		7	/* temporary */
