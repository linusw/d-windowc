/* wshpp_glbl.h */

/*
 * This file contains global variables for the window shell preprocessor -
 * wshpp.
 */

/* 1986-08-20, Peter Andersson, Dataindustrier DIAB AB */

#ifdef MAIN
#define	COMMON	/* */
#else  NOT MAIN
#define	COMMON	extern
#endif MAIN



/*
 * This structure contains most of the global variables used in the window
 * shell preprocessor.
 */
struct	globals {
	char		*cmdname;	/* name of this command */
	char		*outfile;	/* output file */
	char		*infile;	/* input file */
	short		nopt;		/* '-n' option present flag */
	short		qopt;		/* '-q' option present flag */
	struct	xdata	*xstart;	/* pointer to list of single structures to write out */
	int		inputfd;	/* file descriptor for input file */
	short		errflag;	/* error has occured flag */
	short		tmperr;		/* temporary error flag */
	short		experr;		/* error in expression flag */
	short		diverr;		/* division by zero error flag */
	short		udeferr;	/* undefined constant error flag */
	short		lblflag;	/* item label given flag */
	short		inumber;	/* item number */
	short		exptype;	/* expression type (SIGNED or UNSIGNED) */
	long		resexpr;	/* result of expression evaluation */
	long		lineno;		/* number of currently processed line */
	int		language;	/* language flag */
	struct	winlst	*wdstart;	/* pointer to first window structure */
	struct	winlst	*wdcur;		/* pointer to current window structure */
	struct	altlst	*altstart;	/* pointer to first window alter structure */
	struct	altlst	*altcur;	/* pointer to current window alter structure */
	struct	flaglst	*flgstart;	/* pointer to first flag structure */
	struct	flaglst	*flgcur;	/* pointer to current flag structure */
	struct	headlst	*hdstart;	/* pointer to first header structure */
	struct	headlst	*hdcur;		/* pointer to current header structure */
	struct	iconlst	*icstart;	/* pointer to first icon structure */
	struct	iconlst	*iccur;		/* pointer to current icon structure */
	struct	pntlst	*pntstart;	/* pointer to first mouse pointer structure */
	struct	pntlst	*pntcur;	/* pointer to current mouse pointer structure */
	struct	bgndlst	*bgstart;	/* start of background patterns */
	struct	bgndlst	*bgcur;		/* current background data */
	struct	cmaplst	*cmapstart;	/* pointer to first colour map structure */
	struct	cmaplst	*cmapcur;	/* pointer to current colour map structure */
	struct	fmaplst	*fmapstart;	/* pointer to first font map structure */
	struct	fmaplst	*fmapcur;	/* pointer to current font map structure */
	struct	pallst	*palstart;	/* pointer to first palette table structure */
	struct	pallst	*palcur;	/* pointer to current palette table structure */
	struct	strlst	*strstart;	/* pointer to first string */
	struct	strlst	*strcur;	/* pointer to current string */
	struct	dirlst	*dirstart;	/* pointer to first pathname */
	struct	dirlst	*dircur;	/* pointer to current pathname */
	struct	cmdlst	*cmdstart;	/* pointer to first command */
	struct	cmdlst	*cmdcur;	/* pointer to current command */
	struct	envlst	*envstart;	/* pointer to first environment variable */
	struct	envlst	*envcur;	/* pointer to current environment variable */
	struct	menulst	*menustart;	/* pointer to first menu */
	struct	menulst	*menucur;	/* pointer to current menu */
	struct	cholst	*chostart;	/* pointer to first choice */
	struct	cholst	*chocur;	/* pointer to current choice */
	struct	actlst	*actstart;	/* pointer to first action */
	struct	actlst	*actcur;	/* pointer to current action */
	struct	termlst	*termstart;	/* pointer to first terminal */
	struct	termlst	*termcur;	/* pointer to current terminal */
	struct	slplst	*slpstart;	/* pointer to first sleep data */
	struct	slplst	*slpcur;	/* pointer to current sleep data */
	struct	fmsklst	*fmskstart;	/* pointer to first filemask data */
	struct	fmsklst	*fmskcur;	/* pointer to current filemask data */
	struct	ignlst	*ignstart;	/* pointer to first ignore data */
	struct	ignlst	*igncur;	/* pointer to current ignore data */
	struct	ptylst	*ptystart;	/* pointer to first priority data */
	struct	ptylst	*ptycur;	/* pointer to current priority data */
	struct	errlst	*errstart;	/* pointer to first error action */
	struct	errlst	*errcur;	/* pointer to current error action */
	struct	strblk	*sblkfirst;	/* pointer to first strings area block */
	struct	strblk	*sblkcur;	/* pointer to current strings area block */
	char		*sblknxt;	/* where to put next character */
	int		sblkleft;	/* number of entries left in current string block */
	struct	siblk	*siblkfirst;	/* pointer to first strings indices area block */
	struct	siblk	*siblkcur;	/* pointer to current strings indices area block */
	int		*siblknxt;	/* where to put next string index */
	int		siblkleft;	/* number of entries left in current string index block */
	struct	actblk	*ablkfirst;	/* pointer to first action area block */
	struct	actblk	*ablkcur;	/* pointer to current action area block */
	struct	actlist	*ablknxt;	/* where to put next action */
	int		ablkleft;	/* number of entries left in current action block */
	struct	labeldt	*lblstart;	/* pointer to first label description */
	struct	labeldt	*lblcur;	/* pointer to current label description */
	struct	constdt	*cdstart;	/* pointer to first constant description */
	struct	constdt	*cdcur;		/* pointer to current constant description */
};

COMMON	struct	globals	Glbl;

/*
 * The output file header.
 */
COMMON	struct	wshhead	Filehead;

/*
 * This array contains the names of all the different items together with
 * an internal code.
 */
#ifdef MAIN
struct	itemlst	Items[] = {
	D_WINDOW, WIN_ITM,
	D_ALTER, ALT_ITM,
	D_FLAGS, FLG_ITM,
	D_HEADER, HEAD_ITM,
	D_ICON, ICON_ITM,
	D_POINTER, PNT_ITM,
	D_BGROUND, BG_ITM,
	D_COLMAP, CMAP_ITM,
	D_FONTMAP, FMAP_ITM,
	D_PAL, PAL_ITM,
	D_STRING, STR_ITM,
	D_DIR, DIR_ITM,
	D_CMD, CMD_ITM,
	D_INIT, INIT_ITM,
	D_MENU, MENU_ITM,
	D_CHOICE, CHO_ITM,
	D_ACTION, ACT_ITM,
	D_TERM, TERM_ITM,
	D_ENVIRON, ENV_ITM,
	D_SLEEP, SLP_ITM,
	D_FMASK, FMSK_ITM,
	D_IGNORE, IGN_ITM,
	D_PRIOR, PTY_ITM,
	D_ERROR, ERR_ITM,
	A_CLOSE, CLOS_ITM,
	A_RESTORE, REST_ITM,
	A_LOGOUT, LOUT_ITM,
	A_SUPER, SUP_ITM,
	A_TOP, TOP_ITM,
	A_WAIT, WAIT_ITM,
	A_LOG, LOG_ITM,
	P_CONST, CNST_ITM,
	NULL, 0
};
#else  NOT MAIN
extern	struct	itemlst	Items[];
#endif MAIN

/*
 * This array contains the predefined constants.
 */
#ifdef MAIN
struct	pconst	Prcon[] = {
	"T_VG100", T_VG100,
	"T_VG200", T_VG200,
	"T_T4105", T_T4105,
	"T_T4010", T_T4010,
	"T_ADM3A", T_ADM3A,
	"NOBORDER", NOBORDER,
	"SLBORDER", SLBORDER,
	"DLBORDER", DLBORDER,
	"DSSSBORD", DSSSBORD,
	"SDSSBORD", SDSSBORD,
	"SSDSBORD", SSDSBORD,
	"SSSDBORD", SSSDBORD,
	"DDSSBORD", DDSSBORD,
	"DSDSBORD", DSDSBORD,
	"DSSDBORD", DSSDBORD,
	"SDDSBORD", SDDSBORD,
	"SDSDBORD", SDSDBORD,
	"SSDDBORD", SSDDBORD,
	"DDDSBORD", DDDSBORD,
	"DDSDBORD", DDSDBORD,
	"DSDDBORD", DSDDBORD,
	"SDDDBORD", SDDDBORD,
	"SIGHUP", SIGHUP,
	"SIGINT", SIGINT,
	"SIGQUIT", SIGQUIT,
	"SIGILL", SIGILL,
	"SIGTRAP", SIGTRAP,
	"SIGIOT", SIGIOT,
	"SIGEMT", SIGEMT,
	"SIGFPE", SIGFPE,
	"SIGKILL", SIGKILL,
	"SIGBUS", SIGBUS,
	"SIGSEGV", SIGSEGV,
	"SIGSYS", SIGSYS,
	"SIGPIPE", SIGPIPE,
	"SIGALRM", SIGALRM,
	"SIGTERM", SIGTERM,
	"SIGUSR1", SIGUSR1,
	"SIGUSR2", SIGUSR2,
	NULL, 0
};
#else  NOT MAIN
extern	struct	pconst	Prcon[];
#endif MAIN

/*
 * Message strings.
 */
#ifdef MAIN
char	*Msg[] = {
	"data type missing",					/* M_DTM */
	"data-typ saknas",
	"file name missing",					/* M_FNM */
	"filnamn saknas",
	"illegal data type",					/* M_IDT */
	"felaktig data-typ",
	"failed to open input file",				/* M_FOIF */
	"kan ej |ppna in-filen",
	"Saved",						/* M_SAVFIL */
	"Sparat",
	"cannot create",					/* M_FTCF */
	"kan ej skapa",
	"cannot write",						/* M_FTWF */
	"kan ej skriva",
	"line",							/* M_LINE */
	"rad",
	"failed to allocate memory",				/* M_FAM */
	"misslyckades att allokera minne",
	"unexpected end of file",				/* M_UEOF */
	"ov{ntat filslut",
	"illegal syntax",					/* M_ILLSX */
	"felaktig syntax",
	"illegal or missing 'window' label",			/* M_IMWN */
	"'window'-namn saknas eller {r felaktigt",
	"'illegal or missing 'icon' label",			/* M_IMIN */
	"'icon'-namn saknas eller {r felaktigt",
	"illegal or missing 'header' label",			/* M_IMHN */
	"'header'-namn saknas eller {r felaktigt",
	"illegal or missing 'flags' label",			/* M_IMFN */
	"'flags'-namn saknas eller {r felaktigt",
	"illegal or missing 'alter' label",			/* M_IMWAL */
	"'alter'-namn saknas eller {r felaktigt",
	"illegal or missing 'palette' label",			/* M_IMPALL */
	"'palette'-namn saknas eller {r felaktigt",
	"illegal or missing 'string' label",			/* M_IMSN */
	"'string'-namn saknas eller {r felaktigt",
	"illegal or missing 'directory' label",			/* M_IMDN */
	"'directory'-namn saknas eller {r felaktigt",
	"illegal or missing 'command' label",			/* M_IMCN */
	"'command'-namn saknas eller {r felaktigt",
	"illegal or missing 'pointer' label",			/* M_IMPN */
	"'pointer'-namn saknas eller {r felaktigt",
	"illegal or missing 'background' label",		/* M_IMBGN */
	"'background'-namn saknas eller {r felaktigt",
	"multiple 'background' patterns",			/* M_MBP */
	"flera 'background'-m|nster",
	"illegal or missing 'choice' label",			/* M_IMCHN */
	"'choice'-namn saknas eller {r felaktigt",
	"multiple 'icons'",					/* M_MULIC */
	"flera 'icon'",
	"illegal or missing 'action' label",			/* M_IMAN */
	"'action'-namn saknas eller {r felaktigt",
	"multiple 'actions'",					/* M_MULAC */
	"flera 'action'",
	"'init' label is not allowed",				/* M_INNA */
	"'init'-namn {r ej till}tet",
	"multiple 'init' descriptions",				/* M_MID */
	"flera 'init'-beskrivningar",
	"multiple 'pointers'",					/* M_MPNT */
	"flera 'pointer'",
	"illegal or missing 'menu' label",			/* M_IMMN */
	"'menu'-namn saknas eller {r felaktigt",
	"multiple 'menus'",					/* M_MULMU */
	"flera 'menu'",
	"illegal or missing 'action' label",			/* M_IMACTN */
	"'action'-namn saknas eller {r felaktigt",
	"'close' label is not allowed",				/* M_CNNA */
	"'close'-namn {r ej till}tet",
	"'restore' label is not allowed",			/* M_RNNA */
	"'restore'-namn {r ej till}tet",
	"illegal or missing 'colormap' label",			/* M_IMCML */
	"'colormap'-namn saknas eller {r felaktigt",
	"illegal or missing 'fontmap' label",			/* M_IMFML */
	"'fontmap'-namn saknas eller {r felaktigt",
	"'logout' label is not allowed",			/* M_LOUTNA */
	"'logout'-namn {r ej till}tet",
	"illegal or missing 'terminal' label",			/* M_IMTERM */
	"'terminal'-namn saknas eller {r felaktigt",
	"multiple 'windows'",					/* M_MULWIN */
	"flera 'window'",
	"multiple 'headers'",					/* M_MULHD */
	"flera 'header'",
	"multiple 'directories'",				/* M_MULDIR */
	"flera 'directory'",
	"multiple 'commands'",					/* M_MULCMD */
	"flera 'command'",
	"illegal option",					/* M_ILLOPT */
	"felaktig option",
	"'super' label is not allowed",				/* M_NSUPNO */
	"'super'-namn {r ej till}tet",
	"illegal or missing 'error' label",			/* M_IMERRL */
	"'error'-namn saknas eller {r felaktigt",
	"multiple 'colormaps'",					/* M_MCMT */
	"flera 'colormap'",
	"multiple defined",					/* M_MULDEF */
	"multipelt definierad",
	"'top' label is not allowed",				/* M_TOPNA */
	"'top'-namn {r ej till}tet",
	"illegal or missing 'sleep' label",			/* M_IMSLPL */
	"'sleep'-namn saknas eller {r felaktigt",
	"'init' missing",					/* M_MINIT */
	"'init' saknas",
	"undefined",						/* M_UNDEF */
	"ej definierad",
	"(warning)",						/* M_WARN */
	"(varning)",
	"not specified in",					/* M_NSPEC */
	"ej specificerad i",
	"(warning) 'menu' not at the end of",			/* M_ACT1 */
	"(varning) 'menu' ej i slutet p}",
	"no 'menu' in",						/* M_ACT2 */
	"'menu' saknas i",
	"(warning) multiple 'menus' in",			/* M_ACT3 */
	"(varning) flera 'menu' i",
	"multiple 'fontmaps'",					/* M_MFMT */
	"flera 'fontmap'",
	"multiple 'palettes'",					/* M_MPAL */
	"flera 'palette'",
	"redefined",						/* M_REDEF */
	"omdefinierad",
	"(warning) both 'choice' and 'action' in 'menu",	/* M_BACMU */
	"(varning) b}de 'choice' och 'action' i 'menu",
	"illegal or missing 'environ' label",			/* M_IMENVN */
	"'environ'-namn saknas eller {r felaktigt",
	"illegal expression",					/* M_EXPERR */
	"felaktigt uttryck",
	"undefined constant",					/* M_UNCON */
	"odefinierad konstant",
	"division by zero",					/* M_ZDIV */
	"division med noll",
	"'wait' label is not allowed",				/* M_NWTNO */
	"'wait'-namn {r ej till}tet",
	"illegal or missing 'filemask' label",			/* M_IMFLML */
	"'filemask'-namn saknas eller {r felaktigt",
	"illegal or missing 'ignore' label",			/* M_IMIGNL */
	"'ignore'-namn saknas eller {r felaktigt",
	"illegal or missing 'priority' label",			/* M_IMPTYL */
	"'priority'-namn saknas eller {r felaktigt",
	"multiple 'filemasks'",					/* M_MFMSK */
	"flera 'filemask'",
	"multiple 'ignores'",					/* M_MSIGN */
	"flera 'ignore'",
	"multiple 'priorities'",				/* M_MULPTY */
	"flera 'priority'",
	"'logging' label is not allowed",			/* M_NLOGNO */
	"'logging'-namn {r ej till}tet"
};
#else  NOT MAIN
extern	char	*Msg[];
#endif MAIN

/*
 * List of the different data items that can be specified to be saved in the
 * command line.
 */
#ifdef MAIN
int	Argitems[] = {
	WIN_ITM,
	ALT_ITM,
	FLG_ITM,
	HEAD_ITM,
	ICON_ITM,
	PNT_ITM,
	BG_ITM,
	CMAP_ITM,
	FMAP_ITM,
	PAL_ITM,
	-1
};
#else  NOT MAIN
extern	int	Argitems[];
#endif MAIN
