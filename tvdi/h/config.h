/* config.h */

/*
 * This file contains definitions to customize the "TVDI".
 * It also contains hardware-dependent things.
 * The file tvdi.h also contains some of these things, and should also be
 * modified if necessary.
 */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Macros that may be hardware or compiler dependent.
 *
 * Extract the most significant word from a double word (long).
 */
#define		Hiword(x)	((x) >> 16)

/*
 * Generate the x coordinate of the first pixel in the same word as the
 * pixel specified.
 */
#define		Wholeword(px)	((px) & gt_hw.fg_wwmsk)

/*
 * Macros used to directly access the hardware.
 *
 * Read one word.
 */
#define		Inw(addr)	*((volatile word *)(addr))

/*
 * Write one word.
 */
#define		Outw(val,addr)	(*((volatile word *)(addr))=(word)(val))
