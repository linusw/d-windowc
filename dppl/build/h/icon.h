/* icon.h */

/*
 * This file contains various constants used to set up icons in the different
 * windows.
 */

/* 1986-04-24, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Macro used to check if the input comes from an icon.
 */
#define	ICONTEST(c)	((c) & 128)

/*
 * Data for all the icons in the main window.
 *
 * Data for the icons in the Picture Menu.
 */
#define		SPICTCOD	128			/* code for first icon */
#define		SPICTCNT	12			/* number of icons */
#define		XCPICT		(XOPMENU + XSPMBORD)	/* x coordinate of first icon */
#define		YCPICT		(YOPMENU + YSPMBORD)	/* y coordinate of first icon */
#define		XDPICT		(XSUBPSZ + XSPMBORD)	/* x distance between icons */
#define		YDPICT		0			/* y distance between icons */

/*
 * Data for the icons in the Primitive Menu.
 */
#define		PRIMCOD		(SPICTCOD + SPICTCNT)	/* code for first icon */
#define		PRIMCNT		8			/* number of icons */
#define		DOTCOFFS	0			/* offset to dot */
#define		LINCOFFS	1			/* offset to line */
#define		BOXCOFFS	2			/* offset to box */
#define		FBXCOFFS	3			/* offset to fillbox */
#define		ELPCOFFS	4			/* offset to ellipse */
#define		PNTCOFFS	5			/* offset to paint */
#define		STRCOFFS	6			/* offset to string */
#define		PRCOLCOD	(PRIMCOD + PRIMCNT - 1)	/* code for color icon */
#define		XCPRIM		(XOPRMENU + XSPRMBRD)	/* x coordinate of first icon */
#define		YCPRIM		(YOPRMENU + YSPRMENU - 1 - YSPRMBRD - YPRIMSZ)
							/* y coordinate of first icon */
#define		XDPRIM		0			/* x distance between icons */
#define		YDPRIM		(-YPRIMSZ - YSPRMBRD)	/* y distance between icons */

/*
 * Data for the icons in the Colour Menu.
 */
#define		CWINCOD		(PRIMCOD + PRIMCNT)	/* code when choosing colour */
#define		CWLVCOD		(CWINCOD + 1)		/* code when leaving menu */

/*
 * Data for the icons in the Picture Menu Scroll Bar.
 */
#define		PMSBCOD		(CWLVCOD + 1)	/* first code in this group */
#define		PMSBCNT		4		/* number of codes in this group */
#define		SLLCOFFS	0		/* offset to scroll long left */
#define		SSLCOFFS	1		/* offset to scroll short left */
#define		SLRCOFFS	2		/* offset to scroll long right */
#define		SSRCOFFS	3		/* offset to scroll short right */
