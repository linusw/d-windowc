/* fonted_glbl.h */

/*
 * This file contains global declarations for the "fonted" font editor.
 */

/* 1986-10-28, Peter Andersson, Dataindustrier DIAB AB */

#ifdef MAIN
#define COMMON /* */
#else
#define COMMON extern
#endif MAIN



/*
 * This structure contains most of the global variables.
 */
struct	globals {
	WINDOW		*winstream;	/* pointer to window input stream */
	WINDOW		*woutstream;	/* pointer to window output stream */
	char		*fedname;	/* the name of the font editor */
	char		*mntname;	/* window handler mount file */
	int		wwidth;		/* width of virtual screen */
	int		wheight;	/* height of virtual screen */
	int		xfontsz;	/* width of font box */
	int		yfontsz;	/* height of font box */
	int		wbcol;		/* window background colour */
	int		wfcol;		/* window foreground colour */
	int		mwidth;		/* pixel width of font editor matrix */
	int		mheight;	/* pixel height of font editor matrix */
	int		leftmenu;	/* pixel position of left side of menu area */
	int		lowmenu;	/* lower side of menu area above the font edit area */
	int		mxsz;		/* maximal size of font matrix - width */
	int		mysz;		/* maximal size of font matrix - height */
	int		xredsz;		/* current size of font matrix - width */
	int		yredsz;		/* current size of font matrix - height */
	int		xdspsymb;	/* x position of symbol displayed in real size */
	int		ydspsymb;	/* y position of symbol displayed in real size */
	int		xparpos;	/* x coordinate of numerical parameters */
	int		xpict;		/* x coordinate of "picture menu" */
	int		ypict;		/* y coordinate of "picture menu" */
	int		xdspicon;	/* x coordinate of display icon */
	int		ydspicon;	/* y coordinate of display icon */
	int		xdspicsz;	/* width of display icon */
	int		xrepicon;	/* x coordinate of repeat icon */
	int		yrepicon;	/* y coordinate of repeat icon */
	int		xrepicsz;	/* width of repeat icon */
	int		xzoom;		/* current horizontal zoom factor */
	int		yzoom;		/* current vertical zoom factor */
	int		baseline;	/* baseline */
	int		mincode;	/* min code in character generator */
	int		maxcode;	/* max code in character generator */
	int		editcode;	/* code of symbol currently being edited */
	int		nxtedit;	/* code of next symbol to edit */
	int		nxtins;		/* code of next symbol to insert into work area */
	int		nxtrtow;	/* code of next symbol to move from ref. to work */
	int		prleft;		/* left side of edit raster */
	int		prright;	/* right side of edit raster */
	int		prdown;		/* lower side of edit raster */
	int		prup;		/* upper side of edit raster */
	int		lastcmd;	/* previous command */
	short		errflag;	/* error flag (used by repeat) */
	short		qflag;		/* something written in input area flag */
	short		mflag;		/* something written in message area flag */
	short		repflag;	/* repeat turned on flag */
	short		termsig;	/* terminate signal received flag */
	short		hupsig;		/* hangup signal received flag */
	short		getquit;	/* got a quit signal flag */
	short		wamod;		/* work area modified flag */
	short		eamod;		/* edit area modified flag */
	struct	termio	ttyset;		/* used to set window to "very raw" mode */
	struct	termio	ttysav;		/* used to save window TTY parameters */
	int		ttyflg;		/* window TTY parameters saved flag */
};

COMMON	struct	globals	Glbl;

/*
 * The window output stream buffer.
 */
COMMON	char	Outbuf[OUTBSZ];

/*
 * Array containing PID's for all running diplay processes.
 */
COMMON	int	Pid[MAXPIDS];

/*
 * Data for all the icons.
 */
#ifdef MAIN
struct	iconlst	Icons[] = {
	{			/* edit-to-work area arrow icon */
		{ XAETOWPOS, YAETOWPOS },
		{ XAETOWSZ, YAETOWSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		EDTOWRK,
		PLDPICT
	},
	{			/* work-to-edit area arrow icon */
		{ XAWTOEPOS, YAWTOEPOS },
		{ XAWTOESZ, YAWTOESZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		WRKTOED,
		PLDPICT
	},
	{			/* reference-to-work area arrow icon */
		{ XARTOWPOS, YARTOWPOS },
		{ XARTOWSZ, YARTOWSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		RCTOWRK,
		PLDPICT
	},
	{			/* all-reference-to-work area arrow icon */
		{ XAATOWPOS, YAATOWPOS },
		{ XAATOWSZ, YAATOWSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		REFTOWRK,
		PLDPICT
	},
	{			/* disk-to-reference area arrow icon */
		{ XADTORPOS, YADTORPOS },
		{ XADTORSZ, YADTORSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		LOADREF,
		PLDPICT
	},
	{			/* work-to-disk area arrow icon */
		{ XAWTODPOS, YAWTODPOS },
		{ XAWTODSZ, YAWTODSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		SAVFONT,
		PLDPICT
	},
	{			/* move left/down */
		{ XMVICON + 1, YMVICON + 1 },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVLD,
		PLDMENU
	},
	{			/* move down */
		{ XMVICON + 1 + XMVICSZ + 1, YMVICON + 1 },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVDOWN,
		PLDMENU
	},
	{			/* move right/down */
		{ XMVICON + 1 + 2 * (XMVICSZ + 1), YMVICON + 1 },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVRD,
		PLDMENU
	},
	{			/* move left */
		{ XMVICON + 1, YMVICON + 1 + YMVICSZ + 1 },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVLEFT,
		PLDMENU
	},
	{			/* move right */
		{ XMVICON + 1 + 2 * (XMVICSZ + 1), YMVICON + 1 + YMVICSZ + 1 },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVRIGHT,
		PLDMENU
	},
	{			/* move left/up */
		{ XMVICON + 1, YMVICON + 1 + 2 * (YMVICSZ + 1) },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVLU,
		PLDMENU
	},
	{			/* move up */
		{ XMVICON + 1 + XMVICSZ + 1, YMVICON + 1 + 2 * (YMVICSZ + 1) },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVUP,
		PLDMENU
	},
	{			/* move right/up */
		{ XMVICON + 1 + 2 * (XMVICSZ + 1), YMVICON + 1 + 2 * (YMVICSZ + 1) },
		{ XMVICSZ, YMVICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MVRU,
		PLDMENU
	},
	{			/* zoom */
		{ XRZICON + 1 + 2 * (XRZICSZ + 1), YRZICON + 1 },
		{ XRZICSZ, YRZICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		ZOOM,
		PLDMENU
	},
	{			/* rotate clockwise */
		{ XRZICON + 1 + XRZICSZ + 1, YRZICON + 1 },
		{ XRZICSZ, YRZICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		CWROT,
		PLDMENU
	},
	{			/* rotate counter-clockwise */
		{ XRZICON + 1, YRZICON + 1 },
		{ XRZICSZ, YRZICSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		CCWROT,
		PLDMENU
	},
	{			/* code range */
		{ 0, 0 },
		{ 10, 1 },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		CRANGE,
		TRUPARA
	},
	{			/* matrix size */
		{ 0, 1 },
		{ 11, 1 },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		MATRIXSZ,
		TRUPARA
	},
	{			/* baseline */
		{ 0, 2 },
		{ 9, 1 },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		BASELINE,
		TRUPARA
	},
	{			/* zoom factor */
		{ 0, 3 }, 
		{ 11, 1 },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		SETZOOM,
		TRUPARA
	},
	{			/* set edit-to-work area code */
		{ XETOWPOS, YETOWPOS },
		{ XETOWSZ, YETOWSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		ETOWCOD,
		PLDPICT
	},
	{			/* set work-to-edit area code */
		{ XWTOEPOS, YWTOEPOS },
		{ XWTOESZ, YWTOESZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		WTOECOD,
		PLDPICT
	},
	{			/* set reference-to-work area code */
		{ XRTOWPOS, YRTOWPOS },
		{ XRTOWSZ, YRTOWSZ },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		RTOWCOD,
		PLDPICT
	},
	{			/* display */
		{ 0, 0 },
		{ 0, 0 },
		I_BEGIN | I_IEXBF | I_RQST | I_LZERO,
		DISPLAY,
		DSPPOS
	},
	{			/* repeat */
		{ 0, 0 },
		{ 0, 0 },
		I_BEGIN | I_RQST | I_LZERO,
		REPEAT,
		REPPOS
	},
	{			/* last icon */
		{ 0, 0 },
		{ 0, 0 },
		0,
		0,
		0
	}
};
#else  NOT MAIN
extern	struct	iconlst	Icons[];
#endif MAIN
