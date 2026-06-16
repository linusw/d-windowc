/* globals.h */

/*
 * This file contains global declarations for the "TVDI".
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */


#ifdef MAIN
#define		COMMON		/* */
#else
#define		COMMON		extern
#endif


/*
 * Internal data structure for the "terminal".
 */
COMMON	trmstat	gt_ts;

/*
 * The layout of the mouse pointer.
 */
#ifdef MAIN
imouse	gt_mpd = {
	{						/* im_size */
		1,
		1
	},
	{						/* im_point */
		0,
		0
	},
	{						/* im_bg[] */
		0x01, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,

		VOID, VOID, VOID, VOID,	/* start of the 16 rightmost pixels */
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID
	},
	{						/* im_fg[] */
		0x00, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,

		VOID, VOID, VOID, VOID,	/* start of the 16 rightmost pixels */
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID,
		VOID, VOID, VOID, VOID
	},
	0,						/* im_bcol */
	NOT_DEF						/* im_fcol */
};
#else  NOT MAIN
extern imouse	gt_mpd;
#endif MAIN

/*
 * Pointer to function used to transform a colour so the colour bit pattern
 * will be repeated multiple times to fill up a word.
 */
COMMON	col_t	(*gt_trcol)();

/*
 * Data about the current status of the mouse.
 */
#ifdef MAIN
struct	pntstruc gt_mpnt = {
	0,			/* pd_cnt */
	{			/* pd_mpos */
		NOT_DEF,
		NOT_DEF
	},
	{			/* pd_area */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	{			/* pd_offs */
		VOID,
		VOID
	},
	0			/* pd_flags */
};
#else  NOT MAIN
extern	struct	pntstruc gt_mpnt;
#endif MAIN

/*
 * Structure containing the status of the symbol cursor.
 */
#ifdef MAIN
struct	curstat	gt_curdat = {
	0,			/* cs_flags */
	0,			/* cs_ccnt */
#ifdef BLINK
	0,			/* cs_bcnt */
#endif BLINK
	{			/* cs_carea */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	}
};
#else  NOT MAIN
extern	struct	curstat	gt_curdat;
#endif MAIN

/*
 * Drawing status.
 */
COMMON	struct	drawstat gt_draw;

/*
 * Structure containing hardware-dependent things.
 */
COMMON	struct	iconfig	gt_hw;
