/* display.h */

/*
 * This file contains constants describing the layout of the screen for the
 * Interactive Picture Building program.
 */

/* 1986-04-18, Peter Andersson, Dataindustrier DIAB AB */


/*
 * The origin and size of the virtual screen for the main window.
 */
#define		MVIRXORG	24	/* x origin */
#define		MVIRYORG	24	/* y origin */
#define		MVIRXSZ		918	/* width */
#define		MVIRYSZ		631	/* height */

/*
 * The origin and size of the virtual screen for the Colour Menu window.
 */
#define		CVIRXORG	(MVIRXORG + MVIRXSZ - CVIRXSZ)
#define		CVIRYORG	MVIRYORG
#define		CVIRXSZ		(XSCOLBRD + (XCOLSZ + XSCOLBRD) * COLSPROW)
#define		CVIRYSZ		(YSCOLBRD + (YCOLSZ + YSCOLBRD) * COLSPCOL)

/*
 * The Picture Menu.
 */
#define		XSUBPSZ		70			/* width of one subpicture */
#define		YSUBPSZ		70			/* height of one subpicture */
#define		XSPMBORD	6			/* border around one subpicture */
#define		YSPMBORD	6
#define		XSPMENU		MVIRXSZ			/* width of picture menu */
#define		YSPMENU		(YSUBPSZ + 2 * YSPMBORD)/* height of picture menu */
#define		XOPMENU		0			/* x origin of picture menu */
#define		YOPMENU		(MVIRYSZ - YSPMENU)	/* y origin of picture menu */

/*
 * The location and size of the Picture Menu scroll bar.
 */
#define		XSPMSB		(XSCMENU + CPMBRDW + XSPRMENU)
							/* width */
#define		YSPMSB		22			/* height */
#define		XOPMSB		XOPRMENU		/* x origin */
#define		YOPMSB		(YOPMENU - YSPMSB)	/* y origin */

/*
 * The origin relative the Picture Menu scroll bar for the for scroll arrows.
 */
#define		XOSLLB		3
#define		YOSLLB		3
#define		XOSSLB		(3 + 40 + 3)
#define		YOSSLB		3
#define		XOSLRB		(XSPMSB - 3 - 40)
#define		YOSLRB		3
#define		XOSSRB		(XSPMSB - 3 - 40 - 3 - 24)
#define		YOSSRB		3

/*
 * The location and size of the text area.
 */
#define		XSTXTA		(MVIRXSZ - XSPMSB)	/* width */
#define		YSTXTA		22			/* height */
#define		XOTXTA		0			/* x origin */
#define		YOTXTA		YOPMSB			/* y origin */

/*
 * The Command Menu.
 */
#define		XSCMENU		148			/* width */
#define		YSCMENU		(MVIRYSZ - YSPMENU - YSPMSB)
							/* height */
#define		XOCMENU		(MVIRXSZ - XSCMENU)	/* x origin */
#define		YOCMENU		0			/* y origin */

/*
 * The width of the border between the Command Menu and the Primitive Menu.
 */
#define		CPMBRDW		4

/*
 * The Primitive Menu.
 */
#define		XSPRMENU	66		/* width */
#define		YSPRMENU	YSCMENU		/* height */
#define		XSPRMBRD	6		/* border around one primitive */
#define		YSPRMBRD	6
#define		XPRIMSZ		(XSPRMENU - 2 * XSPRMBRD)
						/* width of one primitive */
#define		YPRIMSZ		37		/* height of one primitive */
#define		XOPRMENU	(XOCMENU - XSPRMENU - CPMBRDW)
						/* x origin */
#define		YOPRMENU	0		/* y origin */

/*
 * The Picture Building area.
 */
#define		PBBORDW		4		/* building area border width */
#define		XOBUILDA	PBBORDW		/* x origin */
#define		YOBUILDA	PBBORDW		/* y origin */
#define		XSBUILDA	(MVIRXSZ - XSPRMENU - CPMBRDW - XSCMENU - 2 * PBBORDW)
						/* width of building area */
#define		YSBUILDA	(MVIRYSZ - YSPMENU - YSPMSB - 2 * PBBORDW)
						/* height of building area */

/*
 * The colour menu.
 */
#define		XCOLSZ		10	/* width of one colour box */
#define		YCOLSZ		10	/* height of one colour box */
#define		XSCOLBRD	3	/* width of border between colour boxes */
#define		YSCOLBRD	3	/* height of border between colour boxes */
#define		COLSPROW	16	/* number of colour boxes per row */
#define		COLSPCOL	16	/* number of colour boxes per column */
