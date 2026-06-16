/* macros.h */

/*
 * This file contains macros used internally by the WDI.
 */

/* 1985-09-05, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Min and max macros.
 */
#define	MIN(a,b)	(((a) <= (b)) ? (a) : (b))
#define	MAX(a,b)	(((a) >= (b)) ? (a) : (b))

/*
 * Absolute value macro.
 */
#define	ABS(x)		((x >= 0) ? (x) : -(x))
