/* structs.h */

/*
 * This file contains structure declarations for the D-WindowC window
 * handler.
 */

/* 1986-02-18, Peter Andersson, Dataindustrier DIAB AB */



/*
 * One byte type definition.
 */
typedef	unsigned char	byte;

/*
 * Structure used to create a window.
 */
struct	windat {
	pix_d	wd_vxorg;	/* x coord. lower left of virtual screen */
	pix_d	wd_vyorg;	/* y coord. lower left of virtual screen */
	pix_d	wd_vxsz;	/* width of virtual screen */
	pix_d	wd_vysz;	/* height of virtual screen */
	pix_d	wd_wxorg;	/* x coord. lower left of window */
	pix_d	wd_wyorg;	/* y coord. lower left of window */
	pix_d	wd_wxsz;	/* width of window */
	pix_d	wd_wysz;	/* height of window */
	col_t	wd_bbcol;	/* border background colour */
	col_t	wd_bfcol;	/* border foreground colour */
	col_t	wd_wbcol;	/* initial window background colour */
	col_t	wd_wfcol;	/* initial window foreground colour */
	col_t	wd_imsk;	/* invert mask */
	short	wd_bord;	/* border type */
	short	wd_symb;	/* initial symbol (font) generator */
	word	wd_box;		/* border boxes */
	word	wd_flags;	/* window flags */
	short	wd_ttyp;	/* terminal type */
	word	wd_tflgs;	/* terminal flags */
	short	wd_clsig;	/* close box signal */
	short	wd_chsig;	/* window change signal */
	short	wd_tsig;	/* move to top level signal */
	short	wd_ntsig;	/* move from top level signal */
};

#ifdef PICTINT

/*
 * Structure used to create a "Picture Window".
 */
struct	pwindat {
	pix_d	pw_vxorg;	/* x coord. lower left of virtual screen */
	pix_d	pw_vyorg;	/* y coord. lower left of virtual screen */
	pix_d	pw_vxsz;	/* width of virtual screen */
	pix_d	pw_vysz;	/* height of virtual screen */
	pix_d	pw_wxorg;	/* x coord. lower left of window */
	pix_d	pw_wyorg;	/* y coord. lower left of window */
	pix_d	pw_wxsz;	/* width of window */
	pix_d	pw_wysz;	/* height of window */
	col_t	pw_bbcol;	/* border background colour */
	col_t	pw_bfcol;	/* border foreground colour */
	col_t	pw_wbcol;	/* initial window background colour */
	col_t	pw_wfcol;	/* initial window foreground colour */
	col_t	pw_imsk;	/* invert mask */
	short	pw_bord;	/* border type */
	short	pw_symb;	/* initial symbol (font) generator */
	word	pw_box;		/* border boxes */
	word	pw_flags;	/* window flags */
	short	pw_clsig;	/* close box signal */
	char	pw_pict[DIRSIZ];/* name of picture file */
	char	pw_pdp[DIRSIZ];	/* name of picture-data-program */
};

#endif PICTINT

/*
 * Structure used when altering a window.
 */
struct	waltdat {
	pix_d	ad_vxorg;	/* x coord. lower left of virtual screen */
	pix_d	ad_vyorg;	/* y coord. lower left of virtual screen */
	pix_d	ad_wxorg;	/* x coord. lower left of window */
	pix_d	ad_wyorg;	/* y coord. lower left of window */
	pix_d	ad_wxsz;	/* width of window */
	pix_d	ad_wysz;	/* height of window */
};

/*
 * Structure used to set up a new icon.
 */
struct	icondat {
	pix_d	id_xorg;	/* x coord. of lower left corner */
	pix_d	id_yorg;	/* y coord. of lower left corner */
	pix_d	id_xsz;		/* width of icon */
	pix_d	id_ysz;		/* height of icon */
	char	id_seq[ISEQLEN];/* icon report sequence */
	col_t	id_imsk;	/* invert mask */
	word	id_flags;	/* icon flags */
	int	id_id;		/* returned icon id. */
};

/*
 * Structure used to get the number of open and created windows (WIOCNT).
 */
struct	opnstat {
	short	o_open;		/* number of open window channels */
	short	o_creat;	/* number of created windows */
};

/*
 * Structure used to change the appearance of the mouse pointer.
 */
struct	mousdat {
	pix_d	md_xsz;		/* the width of the mouse pointer */
	pix_d	md_ysz;		/* the height of the mouse pointer */
	pix_d	md_xpnt;	/* the pointing pixel, x coord. */
	pix_d	md_ypnt;	/* the pointing pixel, y coord. */
	dword	md_bg[32];	/* specifies cleared pixels */
	dword	md_fg[32];	/* specifies set pixels */
	col_t	md_bcol;	/* colour to use when cleared pixel */
	col_t	md_fcol;	/* colour to use when set pixel */
};

/*
 * Structure used to change the background pattern.
 */
struct	bgdata {
	col_t	bg_bcol;	/* background colour */
	col_t	bg_fcol;	/* foreground colour */
	col_t	bg_ccol;	/* colour used when drawing contours */
	word	bg_ptn[16];	/* pattern */
};

/*
 * Structure used to set up a window header.
 */
struct	headata {
	unsigned char	hd_str[HDRSIZE];	/* header string */
	short		hd_sgn;			/* symbol generator number */
	word		hd_flags;		/* flags */
};

/*
 * Structure used when altering the window flags.
 */
struct	flgdata {
	word	fl_flags;	/* new flags */
};

/*
 * Colour map table.
 */
struct	colmap {
	col_t	cm_tbl[CMAPSZ];
};

/*
 * Font map table.
 */
struct	fontmap {
	short	fm_tbl[2*FMAPSZ];
};

/*
 * Structure used to set up a "size hint" for a window.
 */
struct	wszrel {
	pix_d	sz_xsz;		/* "relative" width */
	pix_d	sz_ysz;		/* "relative" height */
};

/*
 * Structure used as header when programming the top row function keys.
 */
struct	wfnkey {
	short	wfn_key;	/* function key number (1 - 20) */
	short	wfn_kstat;	/* status of shift and control keys */
	int	wfn_len;	/* length of string */
};

/*
 * Header for a character font.
 */
struct	chargen {
	short	cg_magic;		/* magic number */
	pix_d	cg_xfbs;		/* width of font box in unit of pixels */
	pix_d	cg_yfbs;		/* height of font box in unit of pixels */
	pix_d	cg_bas;			/* baseline */
	short	cg_min;			/* min defined code */
	short	cg_max;			/* max defined code */
	char	cg_dscr[CGNAMLEN];	/* string describing the font */
};

#ifdef PICTINT

/*
 * Header for graphic symbol generator.
 */
struct	gsymgen {
	short	gs_magic;	/* magic number */
	int	gs_csz;		/* size of coordinate area (in units of pix_d's */
	short	gs_min;		/* code for first graphic symbol */
	short	gs_max;		/* code for last graphic symbol */
};
#endif PICTINT

/*
 * Structure to hold information about waiting requests.
 * Not served requests are held in a linked list (separate lists for read and
 * write requests) by using the handler information in the requests. Only the
 * first member of this structure is used and it points to the next request
 * in the queue.
 */
struct	rqque {
	short	q_next;		/* next request in queue (request #) */
	short	q_last;		/* last request in queue (request #) */
	short	q_cnt;		/* number of waiting requests */
};

/*
 * Structure describing the raw input buffer (used by the tty device driver
 * emulator).
 */
struct	rawinbf {
	short		rc_cc;		/* character count */
	int		rc_cf;		/* index to first character */
	int		rc_cl;		/* index to last character */
	unsigned char	rc_cb[TTYHOG];	/* raw input buffer */
};

/*
 * Structure describing the "processed" input buffer (used by the tty device
 * driver emulator).
 */
struct	nrwinbf {
	short		nc_cc;		/* character count */
	int		nc_cn;		/* index to next character in buffer */
	unsigned char	nc_cb[TTYHOG+2];/* "processed" input buffer */
};

/*
 * This structure contains things used to emulate the tty device driver for
 * each window.
 */
struct	sttyst {
	int		t_delct;	/* # of delimiters in raw input buffer */
	unsigned short	t_iflag;	/* input modes */
	unsigned short	t_oflag;	/* output modes */
	unsigned short	t_cflag;	/* control modes */
	unsigned short	t_lflag;	/* line discipline modes */
	unsigned char	t_ccs[NCC+2];	/* control characters */
	char		t_ispeed;	/* input speed, for V7 compatibility */
	char		t_ospeed;	/* output speed, for V7 compatibility */
	struct	rawinbf	t_inq;		/* raw input buffer */
	struct	nrwinbf	t_outq;		/* "processed" input buffer */
};

/*
 * Structure containing data about the currently used font in a window.
 */
struct	fontst {
	short	f_minc;		/* code for first character in font */
	short	f_maxc;		/* code for last character in font */
	rsize	f_bsiz;		/* size of the font box */
	pix_d	f_base;		/* baseline */
	short	f_font;		/* font (symbol generator) number */
};

/*
 * Structure used when decoding the User Defined Keys device control string
 * for a VG100 window.
 */
struct	vtudkst {
	int		udk_len;	/* current length of key contents */
	short		udk_key;	/* key to redefine */
	short		udk_flg;	/* state flag */
	unsigned char	udk_hex;	/* save of first hex digit in pair */
};

/*
 * Status structure used when we are in coordinate mode.
 */
struct	vtcmst {
	short	vt_type;	/* type of operation */
	short	vt_ptn;		/* pattern number */
	short	vt_col;		/* colour number */
	short	vt_pad;		/* padding */
	point	vt_first;	/* coordinate of first point in polygon */
	point	vt_prev;	/* coordinate of previous point */
	char	vt_hiy;		/* high Y character */
	char	vt_xtra;	/* Extra character */
	char	vt_loy;		/* low Y character */
	char	vt_hix;		/* high X character */
	int	vt_psiz;	/* allocated size of data for filled polygon */
	int	vt_pbeg;	/* index to start of current filled polygon */
	int	vt_pend;	/* index beyond last element of filled polygon */
};

/*
 * Structure containing the status of the VT100 emulator for each window.
 */
struct	vt100st {
	unsigned char	vt_glmin;	/* min code in GL code set */
	unsigned char	vt_glmax;	/* max code in GL code set */
	unsigned char	vt_grmin;	/* min code in GR code set */
	unsigned char	vt_grmax;	/* max code in GR code set */
	point		vt_tcur;	/* text cursor position */
	point		vt_gcur;	/* graphic cursor position */
	point		vt_gorig;	/* graphic origin */
	pix_d		vt_xoffs;	/* empty offset (left side) */
	pix_d		vt_yoffs;	/* empty offset (upper side) */
	pix_d		vt_rcur;	/* text cursor pos. for right side */
	pix_d		vt_bcur;	/* text cursor pos. for bottom side */
	pix_d		vt_urcur;	/* text cur. pos. for upper margin */
	pix_d		vt_brcur;	/* text cur. pos. for bottom margin */
	byte		vt_tstop[TSTOPSZ];	/* tab stop markers */
	pix_d		vt_epara[MAXEPARA];	/* escape seq. parameter buffer */
	int		vt_nepara;	/* number of parameters in buffer */
	short		vt_ifont;	/* initial font */
	col_t		vt_ibcol;	/* initial background colour */
	col_t		vt_ifcol;	/* initial foreground colour */
	col_t		vt_cbcol;	/* character background colour */
	col_t		vt_cfcol;	/* character foreground colour */
	col_t		vt_bbcol;	/* bold character background colour */
	col_t		vt_bfcol;	/* bold character foreground colour */
	short		vt_chopm;	/* chosen graphic operation mode (characters) */
	short		vt_chcolm;	/* chosen colour mode (graphics) */
	struct {			/* used by save cursor */
		point	pc_tcur;	/* text cursor position */
		point	pc_gcur;	/* graphic cursor position */
		point	pc_gorig;	/* graphic origin */
		pix_d	pc_xoffs;	/* empty offset (left side) */
		pix_d	pc_yoffs;	/* empty offset (upper side) */
		pix_d	pc_rcur;	/* text cursor pos. for right side */
		pix_d	pc_bcur;	/* text cursor pos. for bottom side */
		pix_d	pc_urcur;	/* text cur. pos. for upper margin */
		pix_d	pc_brcur;	/* text cur. pos. for bottom margin */
		short	pc_font;	/* font number */
		col_t	pc_bcol;	/* save of window background colour */
		col_t	pc_fcol;	/* save of window foreground colour */
		col_t	pc_cbcol;	/* save of character background colour */
		col_t	pc_cfcol;	/* save of character foreground colour */
		col_t	pc_bbcol;	/* save of bold background colour */
		col_t	pc_bfcol;	/* save of bold foreground colour */
		short	pc_chopm;	/* save of character operation mode */
		short	pc_chcolm;	/* save of graphic colour mode */
		word	pc_tflgs;	/* terminal flags */
	} vt_pshc;
	point		vt_pvp1;	/* first corner of pixel write viewport */
	point		vt_pvp2;	/* second corner of pixel write viewport */
	point		vt_cpv;		/* current pixel write position */
	rsize		vt_pinc;	/* pixel write increments */
	short		vt_mspx;	/* MS byte of pixel write data */
	struct	vtudkst	vt_udk;		/* UDK DCS status */
	struct	vtcmst	vt_cmod;	/* coordinate mode DCS status */
	col_t		vt_curcol;	/* last used colour number */
	int		vt_curpatt;	/* last used pattern */
	int		vt_opm;		/* last used operation mode */
	int		vt_colm;	/* last used colour mode */
	int		vt_ptyp;	/* last used pattern type */
	word		vt_patt[MAXPATT*WD_YPSIZ];
					/* the different patterns */
	short		vt_esc;		/* escape sequence decode state */
	short		vt_dcs;		/* DCS sequence being processed */
	unsigned char	vt_imed;	/* save of intermediate char in ctrl seq */
	word		vt_tflgs;	/* terminal flags */
	word		vt_tfl2;	/* more terminal flags */
	word		vt_flags;	/* status flags */
};

/*
 * Structure containing data for one error in the error queue (Tektronix 4105).
 */
struct	errque {
	char	eq_op[2];	/* opcode */
	int	eq_pno;		/* parameter number */
	int	eq_etyp;	/* error type */
	int	eq_lev;		/* error severity level */
	int	eq_cnt;		/* error count */
};

/*
 * Structure containing Tektronix 4105 status.
 */
struct	tektrnx {
	rsize		tk_vm1sz;	/* size minus 1 of virtual screen */
	point		tk_worg;	/* window origin (logical) */
	rsize		tk_wsiz;	/* size of window (logical) */
	rsize		tk_wm1sz;	/* size of window minus 1 (logical) */
	short		tk_minc;	/* min. character code to display */
	short		tk_maxc;	/* max. character code to display */
	point		tk_cur;		/* current logical position */
	point		tk_pxcur;	/* current position in units of pixels */
	short		tk_tmod;	/* terminal mode */
	struct {
		int	tk_aesc;	/* ANSI escape sequence state */
		int	tk_npar;	/* number of parameters in ANSI sequence */
		int	tk_imed;	/* intermediate character in ANSI sequence */
	} tk_a;
	struct {			/* used to build up the next coordinate */
		char	tk_hiy;		/* High Y character */
		char	tk_xtra;	/* Extra character */
		char	tk_loy;		/* Low Y character */
		char	tk_hix;		/* High X character */
	} tk_wcur;
	rsize		tk_fsz;		/* logical size of the currently used font */
	pix_d		tk_yhome;	/* y coordinate of home cursor position */
	int		tk_mtyp;	/* marker type */
	short		tk_lstyle;	/* line style */
	col_t		tk_wipe;	/* wipe color index */
	col_t		tk_tbind;	/* text background color index */
	col_t		tk_tfind;	/* text foreground color index */
	col_t		tk_dgind;	/* dashed line gaps color index */
	col_t		tk_lind;	/* line index */
	col_t		tk_acmsk;	/* alpha cursor invert mask */
	struct {			/* dialog area indices */
		col_t	tk_cf;		/* character foreground index */
		col_t	tk_cb;		/* character background index */
		col_t	tk_db;		/* dialog background index */
		col_t	tk_cmsk;	/* alpha cursor index */
	} tk_dind;
	int		tk_dacols;	/* number of columns in Dialog Area */
	int		tk_darows;	/* max number of visible rows in Dialog Area */
	int		tk_dblin;	/* dialog buffer size */
	int		tk_dvlin;	/* number of lines visible in dialog area */
	int		tk_d1lin;	/* the first row in Dialog Buffer shown in
					   the Dialog Area (the first row is 0) */
	point		tk_dcur;	/* cursor position in dialog buffer */
	byte		tk_tstop[TEKTSSZ];	/* tab stops (dialog area) */
	char		tk_kxch;	/* key execute character */
	pix_d		tk_gsiz;	/* graphtext size */
	struct {			/* graphtext rotation */
		int	tk_grman;	/* mantissa */
		int	tk_grexp;	/* exponent */
	} tk_grot;
	short		tk_grval;	/* rotation computed from 'tk_grot' */
	short		tk_cpath;	/* character path */
	rsize		tk_grinc;	/* increments for graphic text */
	int		tk_fpn;		/* fill pattern number */
	char		tk_csm;		/* color specifying mode */
	char		tk_com;		/* color overlay mode */
	int		tk_leof;	/* length of EOF string */
	char		tk_eof[10];	/* EOF string */
	int		tk_leol;	/* length of EOL string */
	char		tk_eol[2];	/* EOL string */
	int		tk_lpstr;	/* length of prompt string */
	char		tk_pstr[10];	/* prompt string */
	char		tk_eom[2];	/* end of message string */
	char		tk_bypass;	/* bypass cancel character */
	char		tk_ech[2];	/* save of the characters following ESC */
	int		tk_pbeg;	/* index to point count in current panel boundary */
	int		tk_pend;	/* index beyond last point in panel boundary */
	int		tk_psiz;	/* size of allocated panel points array */
	point		tk_pvp1;	/* lower left corner of pixel viewport */
	point		tk_pvp2;	/* upper right corner of pixel viewport */
	point		tk_cpbp;	/* current pixel beam position */
	short		tk_alum;	/* ALU mode */
	int		tk_bpp;		/* bits per pixel for raster and runlength write */
	short		tk_bpmod;	/* flag indicating which bitplanes are chosen */
	short		tk_gstat;	/* flag telling which graphic operation window is set up for */
	char		tk_gcnsp;	/* GIN cursor normal speed */
	char		tk_gcssp;	/* GIN cursor shifted speed */
	char		tk_stpbits;	/* number of stop bits */
	char		tk_flmod;	/* flagging mode */
	char		tk_parity;	/* parity */
	char		tk_hcif;	/* hardcopy interface */
	int		tk_trdly;	/* transmit delay */
	int		tk_brktim;	/* break time */
	int		tk_trlim;	/* transmit rate limit */
	int		tk_quesz;	/* queue size */
	struct {			/* edit characters */
		char	tk_cdel;	/* character delete */
		char	tk_ldel;	/* line delete */
		char	tk_tlit;	/* take literally */
	} tk_edchr;
	struct {			/* baud rates */
		int	tk_btdr;	/* transmit data rate */
		int	tk_brdr;	/* receive data rate */
	} tk_baud;
	struct {			/* Dialog hardcopy attributes */
		int	tk_dhnop;	/* number of pages */
		char	tk_dhpo;	/* page origin */
		char	tk_dhff;	/* formfeed interpretation */
	} tk_dhca;
	int		tk_mnd;		/* macro nesting depth */
	int		(*tk_parf)();	/* function used to decode parameters */
	int		(*tk_actf)();	/* function to perform action when decoding finished */
	int		tk_pno;		/* parameter number (0 when we have not started yet) */
	int		tk_val[7];	/* used to collect integer parameters */
	point		tk_xyc[3];	/* used to collect X-Y-coordinate parameters */
	int		tk_lcnt;	/* number of received elements in array */
	int		tk_alen[3];	/* length of arrays */
	union {
		pix_d	tk_par[MAXAPLEN];		/* ANSI parameter buffer */
		union {
			char	tk_chr[MAXCALEN];	/* character array buffers */
			int	tk_int[MAXIALEN];	/* integer array buffers */
		} tk_arr[3];
	} tk_p;
	int		tk_etr;		/* error threshold */
	int		tk_ecnt;	/* number of errors in error queue */
	struct	errque	tk_eque[8];	/* error queue */
	unsigned char	tk_grcol[3*GRCOLS];	/* color intensities - graphic area */
	unsigned char	tk_txcol[3*TXTCOLS];	/* color intensities - dialog area */
	unsigned char	tk_gccol[3];		/* GIN cursor color */
	byte		tk_kmac[KMACMAX-KMACMIN+1];
					/* key macro definition flags */
	byte		tk_mmac[3*8];	/* mouse macro definition flags */
	word		tk_uflg;	/* unused flags (they are saved so we
					   can issue a correct Terminal
					   Settings Report */
	word		tk_flgs;	/* terminal emulation flags */
	word		tk_stat;	/* terminal emulation status */
};

/*
 * Structure used to save one character in the Tektronix Dialog Area.
 */
struct	dialgst {
	unsigned char	dg_code;	/* character code */
	unsigned char	dg_attr;	/* attributes */
	col_t		dg_bcol;	/* character background color */
	col_t		dg_fcol;	/* character foreground color */
};

/*
 * Structure containing the status of the ADM-3A terminal emulator.
 */
struct	adm3ast	{
	point		a3_cur;		/* cursor position (in units of pixels) */
	point		a3_mcur;	/* cursor position for the rightmost
					   column and the uppermost row */
	pix_d		a3_lryc;	/* cursor position for the lowermost row */
	unsigned char	a3_minc;	/* min. printable character code */
	unsigned char	a3_maxc;	/* max. printable character code */
	pix_d		a3_ycsav;	/* save of Y character code of Load Cursor sequence */
	short		a3_cpstate;	/* state when decoding Load Cursor sequence */
	word		a3_tsw;		/* settings of terminal switches */
	word		a3_stat;	/* terminal status flags */
};

#ifdef DATACOLOR

/*
 * DC.2
 * Structures used by the datacolor emulator.
 */
struct	control {
	point	dc_cur;		/* cursor position */
	int	dc_gen;		/* current generator */
	col_t	dc_bgcol;	/* background colour */
	col_t	dc_fgcol;	/* forground	     */
	int	dc_dir;		/* direction */
	int	dc_xstp;	/* step size */
	int	dc_ystp;
	int	dc_xscl;	/* scale value */
	int	dc_yscl;
};

struct	char_symbol {
	int	dc_maxcnt;
	int	dc_xstp;
	int	dc_ystp;
	int	dc_sgn;		/* WDI symbol generator N:o */
};

/*
 * Keyboard control.
 */
struct	keyboardcontrol {
	point	dc_pos;		/* keyboard echo position */
	point	dc_savpos;	/* KBD mod. (PAn) */
	int	gen;		/* generator */
	col_t	bcol;		/* keyboard echo colors */
	col_t	fcol;
	byte	kbdbuf[43];	/* keyboard temp buffer */
	byte	bufsz;		/* sizeof echobuffer */
	byte	nrbyte;		/* # of byte's in kbdbuf */
	byte	xscl;		/* keyboard echo scale */
	byte	yscl;
};

#define	D_HEADLEN	21
/*
 * Structure containing the status of the datacolor emulator.
 */
struct	dc2st {
	struct	control		Dsp;		/* current display data */
	struct	char_symbol	Genr[20];	/* generator definitions */
	struct	keyboardcontrol	Kbc;
	int			flag;		/* flag register */
	int			sgn;		/* Current WDI font in use */
	short			mag_x;		/* Magnification values */
	short			mag_y;
	col_t			curcol;		/* Cursor lock colour */
	short			curstp;		/* Haircross cursor step */
	short			dc_adj;		/* Char pos adjust value */
	byte			docopy;		/* Do copy key code */
	short			prnprt;		/* Hrd Cpy device # */
	byte			Term;		/* keyboard terminate mode */
	col_t			kbdcol;		/* keyboard echo colour */
	short			nrdos;		/* # char's in MR_DOS mem */
	long			size;		/* size of MR_DOS mem */
	short			nrpush;		/* push - pop counter */
	byte			HrdCp[D_HEADLEN];
};
#endif DATACOLOR

/*
 * Status structure for a terminal window.
 */
struct	wtermin {
	int		t_wn;		/* correspoinding WDI window number */
	int		t_lu;		/* logical unit number for window */
	rsize		t_virt;		/* size of virtual screen */
	col_t		t_bcol;		/* background colour in window */
	col_t		t_fcol;		/* foreground colour in window */
	short		t_pgid;		/* negative process group id */
	rsize		t_cpsz;		/* size of window to window text copy buffer */
	point		t_cpcur;	/* current position in copy buffer */
	char		t_kbcmd;	/* keyboard command byte */
	word		t_stat;		/* status flags */
	struct {
		short	s_clsig;	/* signal to send on close */
		short	s_chsig;	/* signal to send when window change */
		short	s_tsig;		/* signal to send when move to top */
		short	s_ntsig;	/* signal to send when move from top */
		short	s_kysig;	/* signal to send when something to read from kbd */
	} t_sigs;
	struct	fontst	t_font;		/* data about the current font */
	short		t_ttyp;		/* terminal type */
	word		t_tflgs;	/* terminal flags */
	struct	temuf	t_emuf;		/* terminal emulator functions */
	union {
		struct	vt100st	t_vt;	/* VT100 emulator status */
		struct	tektrnx	t_tk;	/* Tektronix 4105 emulator status */
		struct	adm3ast	t_a3;	/* Lear Siegler ADM-3A emulator status */
#ifdef DATACOLOR
		struct	dc2st	t_dc;	/* DataColor terminal emulator */
#endif DATACOLOR
	} t_t;
	struct	rqque	t_nsrrq;	/* read request queue */
	struct	rqque	t_nswrq;	/* write request queue */
	struct	sttyst	t_ttyd;		/* tty emulation structure */
};

#ifdef PICTINT

/*
 * Structure containing the number of graphic primitives for one window.
 */
struct	primcnt {
	int	pc_dot;		/* number of dot primitives */
	int	pc_paint;	/* number of paint primitives */
	int	pc_str;		/* number of string primitives */
	int	pc_line;	/* number of line primitives */
	int	pc_box;		/* number of box primitives */
	int	pc_fbox;	/* number of fillbox primitives */
	int	pc_ellip;	/* number of ellipse primitives */
};

/*
 * Status structure for a "Picture Window".
 */
struct	wpictur {
	int		p_wn;		/* corresponding window number */
	rsize		p_virt;		/* size of virtual screen */
	col_t		p_bcol;		/* background colour in the window */
	col_t		p_fcol;		/* foreground colour in the window */
	short		p_pgid;		/* negative process group id */
	short		p_clsig;	/* signal to send on close */
	int		p_svsz;		/* size of each string entry */
	int		p_idyn;		/* index to dynamic part of picture */
	int		p_ipi;		/* index to start of picture info table */
	int		p_ic;		/* index to start of constants table */
	int		p_istr;		/* index to start of string table */
	int		p_isarg;	/* index to string values buffer */
	int		p_iloc;		/* index to local variables area */
	int		p_ias;		/* index to start of arithmetic stack */
	int		p_ils;		/* index to start of logical stack */
	int		p_irp;		/* index to root picture info structure */
	int		p_dynprt;	/* last used dynamic part flag */
	struct	primcnt	p_stat;		/* number of primitives in static part */
	struct	primcnt	p_dyn1;		/* number of primitives in dynamic part 1 */
	struct	primcnt	p_dyn2;		/* number of primitives in dynamic part 2 */
	struct	rqque	p_nsrrq;	/* to keep track of read request queue */
	struct	rawinbf	p_inq;		/* buffer to hold characters to read */
};

/*
 * Structure used to hold data about one Picture Data Program.
 */
struct	pdpstat {
	int	ps_shmid;	/* shared memory identifier */
	time_t	ps_mtime;	/* last modified time for Picture Data Program */
	ino_t	ps_ino;		/* inode number for Picture Data Program */
	short	ps_pid;		/* process id of the Picture Data Program */
	short	ps_args;	/* number of "root" picture arguments */
};
#endif PICTINT

/*
 * Structure used to save header data for one character font.
 */
struct	ichrgen {
	int		ic_cgn;		/* WDI symbol number */
	int		ic_fno;		/* font number (0 - FMAXNO) */
	struct	chargen	ic_head;	/* header (read from file) */
	char		ic_use[MAXWINS];/* flags saying which windows have used the font */
};

#ifdef PICTINT

/*
 * Structure used to save header data for one graphic symbol font.
 */
struct	isymgen {
	int		is_sgn;		/* WDI symbol number */
	int		is_fno;		/* font number (0 - GFMAXNO) */
	struct	gsymgen	is_head;	/* header (read from file) */
	char		is_use[MAXWINS];/* flags saying which windows have used the font */
};
#endif PICTINT

/*
 * Structure used to hold data for each colour to flash in one window.
 */
struct	flshinfo {
	unsigned long	fi_time[2];	/* times */
	unsigned char	fi_red[2];	/* red intensity */
	unsigned char	fi_grn[2];	/* green intensity */
	unsigned char	fi_blu[2];	/* blue intensity */
	col_t		fi_col;		/* colour index */
};

/*
 * Structure used to hold data concerning the nationality of the keyboard.
 */
struct	kbdata {
	short		kt_nat;		/* nationality code */
	unsigned char	kt_minlk;	/* min code affected by lock key */
	unsigned char	kt_maxlk;	/* max code affected by lock key */
};

/*
 * Structure to hold the mouse position or the amount the mouse has moved
 * since it was last updated.
 */
struct	mouspnt {
	volatile int	mp_x;		/* x coordinate */
	volatile int	mp_y;		/* y coordinate */
};

/*
 * Structure used to keep track of the status of the mouse (what the WDI says).
 */
struct	moustat {
	word	ms_but;		/* button status */
};

/*
 * Structure used to hold data for the screen dim feature.
 */
struct	dimscr {
	int	dcs_time;	/* dim time */
	int	dcs_cnt;	/* when this counter reaches 0 it is time to dim */
	int	dcs_dim;	/* YES if the screen is dimmed */
	int	dcs_wn;		/* WDI window number (or MAXWINS) for window determining palette setting */
	int	dcs_shft;	/* amount to shift the values of the palette table */
};

/*
 * Union used for different purposes.
 */
union	wrkarea {
	char		 wa_wrbuf[WRBUFSZ];	/* to handle write requests */
	struct	 termio	 wa_tmio;		/* vIII tty parameters */
	struct	 sgttyb	 wa_par;		/* v7 tty parameters */
	struct	 tchars	 wa_tchr;		/* v7 special characters */
	int		 wa_int;			/* an integer */
	struct	 opnstat wa_wcnt;		/* used to serve WIOCNT */
	struct	 bgdata	 wa_bg;			/* used to serve WIOCHBG */
	struct {				/* used to serve WINMPNT */
		struct	mousdat	wa_md1;
		mouse		wa_md2;
	} wa_md;
	struct {				/* window data */
		struct	windat	wa_win1;
		window		wa_win2;
	} wa_win;
	struct {				/* used to serve WINALTER */
		struct	waltdat	wa_alt1;
		window		wa_alt2;
	} wa_alt;
	struct	 headata wa_hdr;		/* used to serve WIOHEAD */
	struct {				/* used to serve WIOICON */
		struct	icondat	wa_ic1;
		icon		wa_ic2;
	} wa_ic;
	struct	 flgdata wa_flg;		/* used to serve WIOFLGS */
	struct	 colmap	 wa_cmap;		/* used to serve WIOCMAP */
	struct	 fontmap wa_fmap;		/* used to serve WIOFMAP */
	unsigned char	 wa_palt[3*256];	/* used to serve WIOWPAL */
	struct	 wszrel	 wa_szrel;		/* used to serve WIOSZREL */
#ifdef PICTINT
	unsigned char	 wa_rdbuf[TTYHOG];	/* used to serve read requests to "Picture Windows" */
	struct {				/* used to create "Picture Windows" */
		struct	pwindat	wa_pw1;
		window		wa_pw2;
	} wa_pw;
#endif PICTINT
};
