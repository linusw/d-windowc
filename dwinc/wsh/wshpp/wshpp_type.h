/* wshpp_type.h */

/*
 * This file contains structure declarations for the window shell
 * preprocessor - wshpp.
 */

/* 1986-08-20, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Structure used to hold a linked list of window data items.
 */
struct	winlst {
	struct	winlst	*wl_next;	/* pointer to next */
	int		wl_no;		/* number */
	struct	winitm	wl_dat;		/* window data */
};

/*
 * Structure used to hold a linked list of window alter data items.
 */
struct	altlst {
	struct	altlst	*al_next;	/* pointer to next */
	int		al_no;		/* number */
	struct	altitm	al_dat;		/* alter data */
};

/*
 * Structure used to hold a linked list of flags data items.
 */
struct	flaglst {
	struct	flaglst	*fl_next;	/* pointer to next */
	int		fl_no;		/* number */
	struct	flagitm	fl_dat;		/* flags data */
};

/*
 * Structure used to hold a linked list of header data items.
 */
struct	headlst {
	struct	headlst	*hl_next;	/* pointer to next */
	int		hl_no;		/* number */
	struct	headitm	hl_dat;		/* header data */
};

/*
 * Structure used to hold a linked list of icon data items.
 */
struct	iconlst {
	struct	iconlst	*il_next;	/* pointer to next */
	int		il_no;		/* number */
	struct	iconitm	il_dat;		/* icon data */
};

/*
 * Structure used to hold a linked list mouse pointer data items.
 */
struct	pntlst {
	struct	pntlst	*pl_next;	/* pointer to next */
	int		pl_no;		/* number */
	struct	pntitm	pl_dat;		/* pointer data */
};

/*
 * Structure used to hold a linked list of background data items.
 */
struct	bgndlst {
	struct	bgndlst	*bl_next;	/* pointer to next */
	int		bl_no;		/* number */
	struct	bgnditm	bl_dat;		/* background data */
};

/*
 * Structure used to hold a linked list of colour map table data items.
 */
struct	cmaplst {
	struct	cmaplst	*cl_next;	/* pointer to next */
	int		cl_no;		/* number */
	struct	cmapitm	cl_dat;		/* colour map table data */
};

/*
 * Structure used to hold a linked list of font map table data items.
 */
struct	fmaplst {
	struct	fmaplst	*fl_next;	/* pointer to next */
	int		fl_no;		/* number */
	struct	fmapitm	fl_dat;		/* font map table data */
};

/*
 * Structure used to hold a linked list of palette table data items.
 */
struct	pallst {
	struct	pallst	*pl_next;	/* pointer to next */
	int		pl_no;		/* number */
	struct	palitm	pl_dat;		/* palette table data */
};

/*
 * Structure used to hold a linked list of string indices.
 */
struct	strlst {
	struct	strlst	*sl_next;	/* pointer to next */
	int		sl_no;		/* number */
	int		sl_ind;		/* string index */
};

/*
 * Structure used to hold a linked list of directory pathname indices.
 */
struct	dirlst {
	struct	dirlst	*dl_next;	/* pointer to next */
	int		dl_no;		/* number */
	int		dl_ind;		/* index */
};

/*
 * Structure used to hold a linked list of indices to arrays of command
 * argument indices.
 */
struct	cmdlst {
	struct	cmdlst	*cl_next;	/* pointer to next */
	int		cl_no;		/* number */
	int		cl_ind;		/* index */
};

/*
 * Structure used to hold a linked list of indices to arrays of environment
 * indices.
 */
struct	envlst {
	struct	envlst	*el_next;	/* pointer to next */
	int		el_no;		/* number */
	int		el_ind;		/* index */
};

/*
 * Structure used to hold a linked list of menu items.
 */
struct	menulst {
	struct	menulst	*ml_next;	/* pointer to next */
	int		ml_no;		/* number */
	struct	menuitm	ml_dat;		/* menu data */
};

/*
 * Structure used to hold a linked list of choice items.
 */
struct	cholst {
	struct	cholst	*cl_next;	/* pointer to next */
	int		cl_no;		/* number */
	struct	choitm	cl_dat;		/* choice data */
};

/*
 * Structure used to hold a linked list of action indices.
 */
struct	actlst {
	struct	actlst	*al_next;	/* pointer to next */
	int		al_no;		/* number */
	int		al_ind;		/* index */
};

/*
 * Structure used to hold a linked list of terminal items.
 */
struct	termlst {
	struct	termlst	*tl_next;	/* pointer to next */
	int		tl_no;		/* number */
	struct	termitm	tl_dat;		/* terminal data */
};

/*
 * Structure used to hold a linked list of sleep data items.
 */
struct	slplst {
	struct	slplst	*sl_next;	/* pointer to next */
	int		sl_no;		/* number */
	int		sl_time;	/* sleep time */
};

/*
 * Structure used to hold a linked list of filemask data items.
 */
struct	fmsklst {
	struct	fmsklst	*fl_next;	/* pointer to next */
	int		fl_no;		/* number */
	int		fl_mask;	/* file mask */
};

/*
 * Structure used to hold a linked list of ignore data items.
 */
struct	ignlst {
	struct	ignlst	*il_next;	/* pointer to next */
	int		il_no;		/* number */
	struct	signitm	il_dat;		/* ignore data */
};

/*
 * Structure used to hold a linked list of priority data items.
 */
struct	ptylst {
	struct	ptylst	*pl_next;	/* pointer to next */
	int		pl_no;		/* number */
	int		pl_incr;	/* priority increment */
};

/*
 * Structure used to hold a linked list of indices to error action lists.
 */
struct	errlst {
	struct	errlst	*el_next;	/* pointer to next */
	int		el_no;		/* number */
	int		el_ind;		/* index */
};

/*
 * Structure used to hold a linked list of string blocks.
 */
struct	strblk {
	struct	strblk	*sb_next;	/* pointer to next block */
	char		sb_blk[STRBLK];	/* string block */
};

/*
 * Structure used to hold a linked list of string indices blocks.
 */
struct	siblk {
	struct	siblk	*ib_next;	/* pointer to next block */
	int		ib_blk[INDBLK];	/* index block */
};

/*
 * Structure used to hold a linked list of action blocks.
 */
struct	actblk {
	struct	actblk	*ab_next;	/* pointer to next block */
	struct	actlist	ab_blk[ACTBLK];	/* action block */
};

/*
 * Structure used to store which single data items shall be extracted and
 * written to file.
 */
struct	xdata {
	struct	xdata	*x_next;	/* pointer to next */
	char		*x_fname;	/* pointer to file name */
	short		x_no;		/* the label number of the item */
	short		x_type;		/* the type of item */
};

/*
 * Structure used to hold a pointer to the name of an item together with
 * an internal code for the item.
 */
struct	itemlst	{
	char	*il_name;	/* pointer to name of item */
	int	il_code;	/* internal code representing the item */
};

/*
 * Structure used to hold a pointer to the name of a predefined constant
 * together with its value.
 */
struct	pconst {
	char	*pc_name;	/* pointer to the name of the constant */
	long	pc_val;		/* the value of the constant */
};

/*
 * Structure used to hold the description of a label.
 */
struct	labeldt {
	struct	labeldt	*lb_next;	/* pointer to next */
	short		lb_code;	/* label type (WIN_ITM, ALT_ITM, etc.) */
	short		lb_flgs;	/* flags (defined and/or refered) */
	char		*lb_strp;	/* pointer to label name */
};

/*
 * Structure used to hold the name and value of a constant.
 */
struct	constdt {
	struct	constdt	*co_next;	/* pointer to next */
	long		co_val;		/* the value of the constant */
	short		co_flags;	/* flags (C_FREE) */
	char		*co_strp;	/* constant name */
};
