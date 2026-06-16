/* wsh_glbl.h */

/*
 * This file contains global variables for the window shell - wsh.
 */

/* 1986-08-24, Peter Andersson, Dataindustrier DIAB AB */

#ifdef MAIN
#define COMMON /* */
#else  NOT MAIN
#define COMMON extern
#endif MAIN



/*
 * This structure contains most of the global variables used in the window
 * shell.
 */
struct	globals {
	char		*cmdname;	/* name of this command */
	char		*mntname;	/* mount file for the window handler */
	int		language;	/* language flag */
	short		sigflag;	/* signal received flag */
	short		n_opt;		/* '-n' option flag */
	short		erract;		/* error action */
	struct	winitm	*l_win;		/* pointer to window items */
	struct	altitm	*l_alt;		/* pointer to window alter items */
	struct	flagitm	*l_flg;		/* pointer to window flags items */
	struct	headitm	*l_hd;		/* pointer to header items */
	struct	iconitm	*l_icon;	/* pointer to icon items */
	struct	pntitm	*l_pnt;		/* pointer to mouse pointer items */
	struct	bgnditm	*l_bg;		/* pointer to background items */
	struct	cmapitm	*l_cmap;	/* pointer to colour map table items */
	struct	fmapitm	*l_fmap;	/* pointer to font map table items */
	struct	palitm	*l_pal;		/* pointer to palette table items */
	struct	signitm	*l_ign;		/* pointer to signal ignore items */
	struct	menuitm	*l_menu;	/* pointer to menu items */
	struct	choitm	*l_cho;		/* pointer to choice items */
	struct	termitm	*l_term;	/* pointer to terminal items */
	struct	actlist	*l_act;		/* pointer to action list area */
	int		*l_ind;		/* pointer to string indices area */
	char		*l_str;		/* pointer to string area */
};

COMMON	struct	globals	Glbl;

/*
 * The window menu file header.
 */
COMMON	struct	wshhead	Filehead;

/*
 * Flags indicating which channels are open. YES if open, NO if not.
 * The fact that this array is initialized to NO by the compiler is used.
 */
COMMON	char	Openflg[_NFILE];

/*
 * Structure used to remove window headers from menu windows.
 */
#ifdef MAIN
struct	headata Emptyhead = {
	"",
	0,
	0
};
#else  NOT MAIN
extern	struct	headata	Emptyhead;
#endif MAIN

/*
 * Structure used to set the TTY flags of the menu windows.
 */
COMMON struct	termio	Menutty;
	
/*
 * Error messages.
 */
#ifdef MAIN
char	*Msg[] = {
	"failed to open data file\n",			/* M_FOIF */
	"misslyckades |ppna data-fil\n",
	"cannot allocate memory\n",			/* M_NOMEM */
	"kan ej allokera minne\n",
	"illegal format of data file\n",		/* M_ILLFORM */
	"felaktigt format p} data-fil\n",
	"cannot activate the window handler\n",		/* M_CANTINIT */
	"kan ej aktivera f|nster-hanteraren\n",
	"failed to set up menu window\n",		/* M_UNREC */
	"misslyckades att |ppna menyf|nster\n",
	"usage: ",					/* M_SYNTAX */
	"syntax: "
};
#else  NOT MAIN
extern	char	*Msg[];
#endif MAIN
