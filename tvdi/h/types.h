/* types.h */

/*
 * This file contains type declarations used internally by the TVDI.
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */


/*
 * A rectangle described by its lower left and upper right corners.
 */
typedef	struct {
	point	r_o;	/* origin (lower left corner) */
	point	r_c;	/* corner (upper right corner */
} rect;

/*
 * Internal mouse pointer data structure.
 */
typedef	struct {
	rsize	im_size;	/* the size of the mouse pointer */
	point	im_point;	/* the pointing pixel */
	word	im_bg[64];	/* specifies cleared pixels */
	word	im_fg[64];	/* specifies set pixels */
	col_t	im_bcol;	/* colour to use when cleared pixel */
	col_t	im_fcol;	/* colour to use when set pixel */
} imouse;

/*
 * Internal "terminal" status.
 */
typedef	struct {
	rect	t_hcr;		/* replace mouse pointer to haircross if we point into this area */
	point	t_scur;		/* lower left side of symbol cursor position */
	rsize	t_scsiz;	/* size minus one of symbol cursor */
	rsize	t_fincr;	/* x and y symbol increments */
	col_t	t_tbcol;	/* terminal background colour */
	col_t	t_tfcol;	/* terminal foreground colour */
	col_t	t_sbcol;	/* symbol background colour */
	col_t	t_sfcol;	/* symbol foreground colour */
	col_t	t_mtbcol;	/* masked terminal background colour */
	col_t	t_mtfcol;	/* masked terminal foreground colour */
	col_t	t_msbcol;	/* masked symbol background colour */
	col_t	t_msfcol;	/* masked symbol foreground colour */
	col_t	t_invmsk;	/* mask used when inverting */
	col_t	t_bmask;	/* bitplane drawing mask */
	col_t	t_ibmask;	/* inverted 'iw_bmask' */
	col_t	t_ccmp;		/* colour comparison register */
	rect	t_clar;		/* clipping area */
	short	t_opm;		/* operation mode for the terminal (replace
				   mode may sometimes be changed to OR mode in
				   'iw_opclr' */
	short	t_opclr;	/* operation and colour mode (ACRTC) */
	short	t_andclr;	/* AND operation mode and current colour mode */
	point	t_psp;		/* pattern starting point */
	point	t_pep;		/* pattern ending point */
	point	t_cpp;		/* current pattern pointer */
	word	t_prc0;		/* pattern RAM control register 0 */
	word	t_prc1;		/* pattern RAM control register 1 */
	word	t_prc2;		/* pattern RAM control register 2 */
	word	t_sdptn;	/* scan direction for PTN command when writing symbols */
	int	t_uxinc;	/* what to add to CP (x) when going upwards in a symbol */
	int	t_uyinc;	/* what to add to CP (y) when going upwards in a symbol */
	int	t_lxinc;	/* what to add to CP (x) when going left in a symbol */
	int	t_lyinc;	/* what to add to CP (y) when going left in a symbol */
	int	t_lsso;		/* left side symbol offset when computing area occupied by symbol */
	int	t_rsso;		/* right side symbol offset */
	int	t_dsso;		/* lower side symbol offset */
	int	t_usso;		/* upper side symbol offset */
	word	t_pattrn[16];	/* pattern */
	short	t_symb;		/* current symbol set */
	word	t_stat;		/* status flags */
} trmstat;

/*
 * Symbol generator header.
 */
typedef	struct {
	rsize	sg_fbs;		/* size of font box in pixels */
	short	sg_mincode;	/* code for first symbol in generator */
	short	sg_maxcode;	/* code for last symbol in generator */
	short	sg_fbwidth;	/* width of font box in units of words */
	short	sg_boxsize;	/* number of words occupied per font box */
} symbgen;

/*
 * Structure containing data describing the current location, etc. of the
 * mouse pointer.
 */
struct	pntstruc {
	short		pd_cnt;		/* counter to count number of off */
	point		pd_mpos;	/* position of the mouse pointer */
	srect		pd_area;	/* area occupied by the pointer */
	point		pd_offs;	/* offset if not the whole one displayed */
	word		pd_flags;	/* different flags */
};

/*
 * Structure containing the status for the symbol cursor.
 */
struct	curstat {
	word	cs_flags;	/* flags */
	short	cs_ccnt;	/* calls to v_curoff() counter */
#ifdef BLINK
	short	cs_bcnt;	/* calls to v_offblnk() counter */
#endif BLINK
	rect	cs_carea;	/* area occupied by the cursor */
};

/*
 * Structure used when drawing.
 */
struct	drawstat {
	symbgen	*ds_sgp;	/* pointer to symbol generator header */
	word	ds_flags;	/* flags */
};

/*
 * Internal structure used to hold hardware-dependent things.
 */
struct	iconfig {
	config	fg_usr;		/* data received on init */
	int	fg_wwmsk;	/* "whole word" mask */
	int	fg_ppw;		/* pixels per word */
	col_t	fg_orm;		/* OR mask when converting colours to internal format */
	rsize	fg_scm1;	/* screen size minus one */
	rsize	fg_wrkm1;	/* size of work area minus one */
};
