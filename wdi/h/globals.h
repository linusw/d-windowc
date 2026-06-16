/* globals.h */

/* 1985-09-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This file contains global declarations for the "WDI".
 */

#ifdef MAIN
#define		COMMON		/* */
#else
#define		COMMON		extern
#endif


/*
 * Pointer to function used to transform a colour so the colour bit pattern
 * will be repeated multiple times to fill up a word.
 */
COMMON	col_t	(*Gv_trcol)();

/*
 * Number of windows currently open.
 */
COMMON	int	Gv_nwin;

/*
 * Number of non-special windows currently open (always less than or equal
 * to 'Gv_nwin').
 */
COMMON	int	Gv_nnswin;

/*
 * Flags indicating if a certain window is in use.
 * If a window is not used the corresponding flag is NOTUSED.
 */
COMMON	char	Gv_wn[MAXWINS];

/*
 * Structures holding the information about which parts of the windows that
 * are visible. Here space for MAXWINS+1 windows is reserved. The extra
 * window is the background. The array Gv_wpp[] is used as pointers into this
 * array.
 * NOTE: IT IS NOT ABSOLUTELY SURE THAT THIS IS THE MAXIMAL AMOUNT OF
 * RECTANGLES THAT CAN BE OBTAINED. HAS TO BE INVESTIGATED!!
 */
COMMON	winpart	Gv_wp[PARTOTMAX];

/*
 * Pointers for each window into the Gv_wp[] array. The extra window is the
 * background. The window number shall be used as index into this array.
 */
COMMON	winpart	*Gv_wpp[MAXWINS+1];

/*
 * The total number of rectangles which the background and the windows are
 * divided into.
 */
COMMON	int	Gv_rtot;

/*
 * Number of rectangles that each window is divided into. The extra entry is
 * for the background. The window number shall be used as index into this
 * array.
 */
COMMON	int	Gv_rcnt[MAXWINS+1];

/*
 * Array used to map the level number to the window number, i.e. with the
 * level number as index the window number is obtained. The background is
 * always at the lowest level and has window number MAXWINS.
 */
COMMON	int	Gv_ltow[MAXWINS+1];

/*
 * Array used to map the window number to the level number, i.e. with the
 * window number as index the level is obtained.
 * The background is always window MAXWINS and it is always at a lower level
 * than all other windows.
 */
COMMON	int	Gv_wtol[MAXWINS+1];

/*
 * Array containing the width and some flags concerning the different border
 * types.
 */
#ifdef MAIN
struct	borddst	Gv_bordat[] = {
	{
		NOBWIDTH,	/* bd_left */
		NOBWIDTH,	/* bd_right */
		NOBWIDTH,	/* bd_up */
		NOBWIDTH,	/* bd_down */
		0,		/* bd_flags */
		VOID
	},
	{
		SLBWIDTH,
		SLBWIDTH,
		SLBWIDTH,
		SLBWIDTH,
		0,
		VOID
	},
	{
		NOT_DEF,
		NOT_DEF,
		NOT_DEF,
		NOT_DEF,
		BD_LEFT | BD_RIGHT | BD_UP | BD_DOWN | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		NOT_DEF,
		SLBWIDTH,
		SLBWIDTH,
		SLBWIDTH,
		BD_LEFT | BD_ULC | BD_DLC,
		VOID
	},
	{
		SLBWIDTH,
		NOT_DEF,
		SLBWIDTH,
		SLBWIDTH,
		BD_RIGHT | BD_URC | BD_DRC,
		VOID
	},
	{
		SLBWIDTH,
		SLBWIDTH,
		NOT_DEF,
		SLBWIDTH,
		BD_UP | BD_ULC | BD_URC,
		VOID
	},
	{
		SLBWIDTH,
		SLBWIDTH,
		SLBWIDTH,
		NOT_DEF,
		BD_DOWN | BD_DLC | BD_DRC,
		VOID
	},
	{
		NOT_DEF,
		NOT_DEF,
		SLBWIDTH,
		SLBWIDTH,
		BD_LEFT | BD_RIGHT | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		NOT_DEF,
		SLBWIDTH,
		NOT_DEF,
		SLBWIDTH,
		BD_LEFT | BD_UP | BD_ULC | BD_URC | BD_DLC,
		VOID
	},
	{
		NOT_DEF,
		SLBWIDTH,
		SLBWIDTH,
		NOT_DEF,
		BD_LEFT | BD_DOWN | BD_ULC | BD_DLC | BD_DRC,
		VOID
	},
	{
		SLBWIDTH,
		NOT_DEF,
		NOT_DEF,
		SLBWIDTH,
		BD_RIGHT | BD_UP | BD_ULC | BD_URC | BD_DRC,
		VOID
	},
	{
		SLBWIDTH,
		NOT_DEF,
		SLBWIDTH,
		NOT_DEF,
		BD_RIGHT | BD_DOWN | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		SLBWIDTH,
		SLBWIDTH,
		NOT_DEF,
		NOT_DEF,
		BD_UP | BD_DOWN | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		NOT_DEF,
		NOT_DEF,
		NOT_DEF,
		SLBWIDTH,
		BD_LEFT | BD_RIGHT | BD_UP | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		NOT_DEF,
		NOT_DEF,
		SLBWIDTH,
		NOT_DEF,
		BD_LEFT | BD_RIGHT | BD_DOWN | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		NOT_DEF,
		SLBWIDTH,
		NOT_DEF,
		NOT_DEF,
		BD_LEFT | BD_UP | BD_DOWN | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	},
	{
		SLBWIDTH,
		NOT_DEF,
		NOT_DEF,
		NOT_DEF,
		BD_RIGHT | BD_UP | BD_DOWN | BD_ULC | BD_URC | BD_DLC | BD_DRC,
		VOID
	}
};
#else
extern	struct	borddst	Gv_bordat[];
#endif

/*
 * Array containing source and destination areas, sizes, and actions for the
 * border boxes.
 */
#ifdef MAIN
struct	boxactd	Gv_boxdat[] = {
	{				/* close box */
		BX_CLOS,		/* ba_flags */
		BA_CLOS,		/* ba_act */
		NOT_DEF,		/* ba_srcp */
		{			/* ba_size */
			NOT_DEF,
			NOT_DEF
		},
		{			/* ba_offs */
			NOT_DEF,
			NOT_DEF
		}
	},
	{				/* move box */
		BX_MOVE,
		BA_MOVE,
		NOT_DEF,
		{
			NOT_DEF,
			NOT_DEF
		},
		{
			NOT_DEF,
			NOT_DEF
		}
	},
	{				/* size box */
		BX_SIZE,
		BA_SIZE,
		NOT_DEF,
		{
			NOT_DEF,
			NOT_DEF
		},
		{
			NOT_DEF,
			NOT_DEF
		}
	},
	{				/* scroll up box */
		BX_VSCR,
		BA_USCR,
		NOT_DEF,
		{
			NOT_DEF,
			NOT_DEF
		},
		{
			NOT_DEF,
			NOT_DEF
		}
	},
	{				/* scroll down box */
		BX_VSCR,
		BA_DSCR,
		NOT_DEF,
		{
			NOT_DEF,
			NOT_DEF
		},
		{
			NOT_DEF,
			NOT_DEF
		}
	},
	{				/* scroll left box */
		BX_HSCR,
		BA_LSCR,
		NOT_DEF,
		{
			NOT_DEF,
			NOT_DEF
		},
		{
			NOT_DEF,
			NOT_DEF
		}
	},
	{				/* scroll right box */
		BX_HSCR,
		BA_RSCR,
		NOT_DEF,
		{
			NOT_DEF,
			NOT_DEF
		},
		{
			NOT_DEF,
			NOT_DEF
		}
	}
};
#else  NOT MAIN
extern	struct	boxactd	Gv_boxdat[];
#endif MAIN

/*
 * Background pattern data.
 */
#ifdef MAIN
struct	bgdstruc Gv_bgd = {
	0,						/* bd_bcol */
	NOT_DEF,					/* bd_fcol */
	0,						/* bd_ccol */
	{						/* bd_ptn[] */
		0xaaaa, ~0xaaaa, 0xaaaa, ~0xaaaa,
		0xaaaa, ~0xaaaa, 0xaaaa, ~0xaaaa,
		0xaaaa, ~0xaaaa, 0xaaaa, ~0xaaaa,
		0xaaaa, ~0xaaaa, 0xaaaa, ~0xaaaa
	}
};
#else  NOT MAIN
extern	struct	bgdstruc Gv_bgd;
#endif MAIN

/*
 * Data about the current status of the mouse.
 */
#ifdef MAIN
struct	pntstruc Gv_mpnt = {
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
	MAXWINS,		/* pd_wn */
	VOID,			/* pd_msk */
	0,			/* pd_flags */
	0,			/* pd_icnt */
	0			/* pd_acnt */
};
#else  NOT MAIN
extern	struct	pntstruc Gv_mpnt;
#endif MAIN

/*
 * Data for the layout of the global mouse pointer.
 */
#ifdef MAIN
imouse	Gv_mpd = {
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
extern	imouse	Gv_mpd;
#endif MAIN

/*
 * Flags and data indicating an inverted icon.
 */
#ifdef MAIN
struct	invstruc Gv_inv = {
	OFF,			/* inv_flg */
	VOID,			/* inv_msk */
	VOID,			/* inv_wn */
	{			/* inv_area */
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
extern	struct	invstruc Gv_inv;
#endif MAIN

/*
 * Structure containing the status of the symbol cursor.
 */
#ifdef MAIN
struct	curstat	Gv_curdat = {
	0,			/* cs_flags */
	0,			/* cs_ccnt */
#ifdef BLINK
	0,			/* cs_bcnt */
#endif BLINK
	{			/* cs_clip */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	{			/* cs_carea */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	VOID			/* cs_msk */
};
#else  NOT MAIN
extern	struct	curstat	Gv_curdat;
#endif MAIN

/*
 * The status when writing to a window and the bitmap save area.
 */
#ifdef MAIN
struct	bmustat	Gv_bmu = {
	{			/* bm_oarea */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	{			/* bm_absarea */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	{			/* bm_cliparea */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	VOID,			/* bm_lalign */
	VOID,			/* bm_ralign */
	VOID,			/* bm_alalign */
	VOID,			/* bm_aralign */
	{			/* bm_offs */
		VOID,
		VOID
	},
	VOID,			/* bm_rows */
	VOID,			/* bm_cols */
	VOID,			/* bm_crow */
	VOID,			/* bm_ccol */
	{			/* bm_vsarea */
		{
			VOID,
			VOID
		},
		{
			VOID,
			VOID
		}
	},
	NOTSETUP,		/* bm_wn */
	VOID,			/* bm_wrp */
	VOID,			/* bm_npart */
	0			/* bm_flags */
};
#else  NOT MAIN
extern	struct	bmustat	Gv_bmu;
#endif MAIN

/*
 * Drawing status.
 */
COMMON	struct	drawstat Gv_draw;

/*
 * Buffer used as work area.
 * WARNING: Be careful so the use of this area does not collide.
 */
COMMON	wrkarea	Gv_work;

/*
 * Temporary area. Enough space to divide a rectangle by overlaying it with
 * one window.
 */
COMMON	winpart	Gv_wpt1r[4];

/*
 * Structure containing hardware-dependent things.
 */
COMMON	struct	iconfig	Gv_hw;
