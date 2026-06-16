/* config.h */

/*
 * This file contains definitions to customize the "WDI".
 * It also contains hardware-dependent things.
 * The file wdi.h also contains some of these things, and should also be
 * modified if necessary.
 */

/* 1985-09-03, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Macros that may be hardware or compiler dependent.
 *
 * Extract the most significant word from a double word (long).
 */
#define		HIWORD(x)	((x) >> 16)

/*
 * Generate the x coordinate of the first pixel in the same word as the
 * pixel specified.
 */
#define		WHOLEWORD(px)	((px) & Gv_hw.fg_wwmsk)

/*
 * Macros used to directly access the hardware.
 *
 * Read one word.
 */
#define		INW(addr)	*((volatile word *)(addr))

/*
 * Write one word.
 */
#define		OUTW(val,addr)	(*((volatile word *)(addr))=(word)(val))
