/* wsh.h */

/*
 * This file contains constant definitions and structures used by the window
 * shell - wsh, and the window shell preprocessor - wshpp.
 */

/* 1986-08-20, Peter Andersson, Dataindustrier DIAB AB */



#define		MAGIC		(short)0xffdf	/* magic number of data file */

/*
 * File header.
 */
struct	wshhead {
	short	wh_magic;	/* magic number */
	long	wh_size;	/* total size of file (in bytes) */
	int	wh_init;	/* index to init actions */
	int	wh_win;		/* number of window data items */
	int	wh_alt;		/* number of alter window data items */
	int	wh_flg;		/* number of flags data items */
	int	wh_head;	/* number of header data items */
	int	wh_icon;	/* number of icon data items */
	int	wh_pnt;		/* number of pointer data items */
	int	wh_bg;		/* number of background data items */
	int	wh_cmap;	/* number of colour map table data items */
	int	wh_fmap;	/* number of font map table data items */
	int	wh_pal;		/* number of palette table data items */
	int	wh_ign;		/* number of signal ignore data items */
	int	wh_menu;	/* number of menu data items */
	int	wh_cho;		/* number of choice data items */
	int	wh_term;	/* number of terminal data items */
	int	wh_alsz;	/* size of action list area (in unit of actlist structures) */
	int	wh_cisz;	/* size of character string index area (in unit of int's) */
	int	wh_cssz;	/* size of character string area (in unit of characters) */
	int	wh_pad1;	/* pad */
	int	wh_pad2;	/* pad */
	int	wh_pad3;	/* pad */
	int	wh_pad4;	/* pad */
	int	wh_pad5;	/* pad */
};

/*
 * Data item flags.
 */
#define		FD_ONLY		(1 << 0)	/* ignore if no file data */

/*
 * Window data item.
 */
struct	winitm {
	short		wi_flags;	/* flags */
	int		wi_file;	/* index to filename */
	short		wi_fd;		/* file descriptor if menu window */
	short		wi_menu;	/* menu number if menu window */
	struct	windat	wi_win;		/* window data */
};

/*
 * Window alter data item.
 */
struct	altitm {
	short		ai_flags;	/* flags */
	int		ai_file;	/* index to filename */
	struct	waltdat	ai_alt;		/* alter window data */
};

/*
 * Window flags data item.
 */
struct	flagitm {
	short		fi_flags;	/* flags */
	int		fi_file;	/* index to filename */
	struct	flgdata	fi_flg;		/* window flags */
};

/*
 * Window header data item.
 */
struct	headitm {
	short		hi_flags;	/* flags */
	int		hi_file;	/* index to filename */
	struct	headata	hi_hd;		/* header data */
};

/*
 * Icon data item.
 */
struct	iconitm {
	short		ii_flags;	/* flags */
	int		ii_file;	/* index to filename */
	struct	icondat	ii_ic;		/* icon data */
};

/*
 * Mouse pointer data item.
 */
struct	pntitm {
	short		pi_flags;	/* flags */
	int		pi_file;	/* index to filename */
	struct	mousdat	pi_pnt;		/* mouse pointer data */
};

/*
 * Background data item.
 */
struct	bgnditm {
	short		bi_flags;	/* flags */
	int		bi_file;	/* index to filename */
	struct	bgdata	bi_bg;		/* background data */
};

/*
 * Colour map table data item.
 */
struct	cmapitm {
	short		ci_flags;	/* flags */
	int		ci_file;	/* index to filename */
	struct	colmap	ci_map;		/* colour map data */
};

/*
 * Font map table data item.
 */
struct	fmapitm {
	short		fi_flags;	/* flags */
	int		fi_file;	/* index to file name */
	struct	fontmap	fi_map;		/* font map data */
};

/*
 * Palette table data item.
 */
struct	palitm {
	short		pi_flags;	/* flags */
	int		pi_file;	/* index to filename */
	unsigned char	pi_tbl[3*256];	/* palette data */
};

/*
 * Signal ignore data item.
 */
#define		SIGCNT		32

struct	signitm {
	short	si_sigs[SIGCNT];
};

/*
 * Menu data item.
 */
struct	menuitm {
	short	mi_win;		/* menu window number */
	short	mi_hd;		/* menu window header number */
	short	mi_pnt;		/* menu window pointer number */
	int	mi_act;		/* index to list of actions */
	int	mi_list;	/* index to list of strings and choices */
};

/*
 * Choice data item.
 */
struct	choitm {
	short	ci_icon;	/* the number of the icon */
	int	ci_act;		/* index to actions */
};

/*
 * Terminal data item.
 */
#define		TD_SUPER	(1 << 0)	/* keep "super channel" open */
#define		TD_WAIT		(1 << 1)	/* wait for process to terminate */
#define		TD_FMSK		(1 << 2)	/* filemask specified */
#define		TD_PTY		(1 << 3)	/* priority specified */
#define		TD_WLOG		(1 << 4)	/* enable window as "log window" */

struct	termitm {
	short	ti_win;		/* window number */
	short	ti_hd;		/* header number */
	short	ti_mp;		/* mouse pointer number */
	short	ti_cmap;	/* colour map table number */
	short	ti_fmap;	/* font map table number */
	short	ti_pal;		/* palette table number */
	short	ti_ign;		/* signal ignore table number */
	int	ti_fmsk;	/* filemask mask */
	int	ti_pty;		/* priority increment */
	int	ti_dir;		/* index to directory pathname */
	int	ti_list;	/* index to list of strings, environments, and icons */
	int	ti_cmd;		/* index to command strings indices */
	short	ti_flags;	/* flags */
};

/*
 * An action list is an array consisting of elements of the following type.
 */
struct	actlist {
	int	al_code;	/* action code */
	int	al_par;		/* optional parameter */
};

/*
 * Codes of different actions in an action list.
 */
#define		AL_END		0		/* end of list */
#define		AL_CLOSE	1		/* close window */
#define		AL_FLAGS	2		/* new window flags */
#define		AL_RESTORE	3		/* restore screen */
#define		AL_LOGOUT	4		/* log out */
#define		AL_DIR		5		/* change directory for wsh */
#define		AL_TERM		6		/* open terminal window */
#define		AL_MENU		7		/* next menu */
#define		AL_TOP		8		/* move window to top level */
#define		AL_BG		9		/* alter background pattern */
#define		AL_STRING	10		/* string */
#define		AL_CHOICE	11		/* a choice */
#define		AL_ICON		12		/* an icon */
#define		AL_PNT		13		/* a mouse pointer */
#define		AL_ENV		14		/* environment variables */
#define		AL_ERROR	15		/* error actions */
#define		AL_ALTER	16		/* alter window action */
#define		AL_SLEEP	17		/* sleep action */
