/* types.h */

/*
 * This file contains type declarations used internally by the WDI.
 */

/* 1985-08-29, Peter Andersson, Dataindustrier DIAB AB */


/*
 * A rectangle described by its lower left and upper right corners.
 */
typedef	struct {
	point	r_o;	/* origin (lower left corner) */
	point	r_c;	/* corner (upper right corner */
} rect;

/*
 * A part of a window.
 */
typedef	struct {
	rect	wp_b;		/* the part including the border */
	rect	wp_nb;		/* the part not including the border */
	word	wp_flg;		/* border included flags */
	short	wp_pad;		/* alignment fix */
} winpart;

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
 * Internal window status.
 */
typedef	struct {
	int	iw_wn;		/* window number */
	srect	iw_vir;		/* the virtual screen (excluding borders) */
	srect	iw_win;		/* the window (excluding borders) */
	rsize	iw_bwsiz;	/* size of the window (including borders) */
	rect	iw_ab;		/* absolute position of window including border */
	rect	iw_anb;		/* absolute position of window excluding border */
	rsize	iw_hint;	/* this contains the desired relation-ship
				   between window width and height when the
				   size of the window is changed using the
				   mouse */
	rect	iw_hcr;		/* replace mouse pointer to haircross if we point into this area */
	rect	iw_mod;		/* if the BMNUPD flag in 'iw_stat' is set
				   this contains the relative coordinates for
				   the area of the saved bitmap of the virtual
				   screen which has not been updated
				   to update the bitmap save area we have to
				   read directly from the window on the screen */
	short	iw_wordw;	/* width of virtual screen in units of words */
	rsize	iw_tsiz;	/* size of virtual screen in units of symbol
				   boxes for a window with the W_STEXT flag set */
	point	iw_scur;	/* lower left side of symbol cursor position */
	rsize	iw_scsiz;	/* size minus one of symbol cursor */
	rsize	iw_fincr;	/* x and y symbol increments */
	col_t	iw_bcol;	/* background colour */
	col_t	iw_fcol;	/* foreground colour */
	col_t	iw_cbcol;	/* current background colour inside window */
	col_t	iw_cfcol;	/* current foreground colour inside window */
	col_t	iw_sbcol;	/* symbol background colour */
	col_t	iw_sfcol;	/* symbol foreground colour */
	col_t	iw_mcbcol;	/* masked current background colour */
	col_t	iw_mcfcol;	/* masked current foreground colour */
	col_t	iw_msbcol;	/* masked symbol background colour */
	col_t	iw_msfcol;	/* masked symbol foreground colour */
	col_t	iw_invmsk;	/* mask used when inverting */
	col_t	iw_bmask;	/* bitplane drawing mask */
	col_t	iw_ibmask;	/* inverted 'iw_bmask' */
	col_t	iw_ccmp;	/* colour comparison register */
	rect	iw_clar;	/* clipping area */
	short	iw_opm;		/* operation mode for the window (replace mode
				   may sometimes be changed to OR mode in
				   'iw_opclr' */
	short	iw_opclr;	/* operation and colour mode (ACRTC) */
	short	iw_andclr;	/* AND operation mode and current colour mode */
	point	iw_psp;		/* pattern starting point */
	point	iw_pep;		/* pattern ending point */
	point	iw_cpp;		/* current pattern pointer */
	word	iw_prc0;	/* pattern RAM control register 0 */
	word	iw_prc1;	/* pattern RAM control register 1 */
	word	iw_prc2;	/* pattern RAM control register 2 */
	word	iw_sdptn;	/* scan direction for PTN command when writing symbols */
	int	iw_uxinc;	/* what to add to CP (x) when going upwards in a symbol */
	int	iw_uyinc;	/* what to add to CP (y) when going upwards in a symbol */
	int	iw_lxinc;	/* what to add to CP (x) when going left in a symbol */
	int	iw_lyinc;	/* what to add to CP (y) when going left in a symbol */
	int	iw_lsso;	/* left side symbol offset when computing area occupied by symbol */
	int	iw_rsso;	/* right side symbol offset */
	int	iw_dsso;	/* lower side symbol offset */
	int	iw_usso;	/* upper side symbol offset */
	rsize	iw_ulin;	/* pos. relative symbol origin when underlining symbol */
	word	iw_pattrn[16];	/* pattern */
	short	iw_border;	/* border type */
	word	iw_brdflg;	/* border boxes flags */
	word	iw_boxes;	/* desired boxes in the border */
	word	iw_bpres;	/* boxes currently present in the border */
	short	iw_symb;	/* current symbol set */
	int	iw_icid;	/* next icon id. */
	word	iw_flags;	/* flags (external) */
	word	iw_stat;	/* status flags (internal) */
	short	iw_hdsg;	/* symbol generator for window header */
	short	iw_hdrlen;	/* length of window header */
	unsigned char	iw_head[HDRSIZE];	/* window header */
	int	(*iw_closact)();/* function to call when close box is used */
	int	(*iw_chngact)();/* function to call when window change */
	int	(*iw_topact)();	/* function to call when move to the top */
	int	(*iw_ntopact)();/* function to call when leaving the top */
	imouse	iw_mpd;		/* mouse pointer data */
} iwindow;

/*
 * Internal icon data structure.
 */
typedef	struct {
	char	ii_wn;			/* window number */
	char	ii_len;			/* length of report sequence */
	col_t	ii_invmsk;		/* mask used when inverting */
	srect	ii_area;		/* area occupied by the icon */
	int	ii_id;			/* icon identification */
	word	ii_flags;		/* flags */
	char	ii_seq[ISEQLEN];	/* report sequence */
} iicon;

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
 * Structure used to hold data for one symbol in a window where the text
 * contents is saved.
 */
struct	txtsav {
	unsigned char	ts_code;	/* code of the symbol */
	unsigned char	ts_attr;	/* attributes */
	col_t		ts_bcol;	/* background colour of the symbol */
	col_t		ts_fcol;	/* foreground colour of the symbol */
	short		ts_pad;		/* alignment fix */
};

/*
 * Structure to hold data for the background.
 */
struct	bgdstruc {
	col_t	bd_bcol;	/* cleared bits colour */
	col_t	bd_fcol;	/* set bits colour */
	col_t	bd_ccol;	/* colour to use when drawing contours */
	word	bd_ptn[16];	/* bit pattern */
};

/*
 * Structure containing data describing the current location, etc. of the
 * mouse pointer.
 */
struct	pntstruc {
	int	pd_cnt;		/* counter to count number of off */
	point	pd_mpos;	/* position of the mouse pointer */
	srect	pd_area;	/* area occupied by the pointer */
	point	pd_offs;	/* offset if not the whole one displayed */
	int	pd_wn;		/* which windows mouse pointer */
	col_t	pd_msk;		/* mask used to invert in case of haircross */
	word	pd_flags;	/* different flags */
	int	pd_icnt;	/* the number of icons which shall be inverted
				   when the mouse pointer points to them */
	int	pd_acnt;	/* the number of icons with the I_ENTER
				   and/or the I_LEAVE flags set */
};

/*
 * Flags and data for an inverted icon.
 */
struct	invstruc {
	short	inv_flg;	/* icon inverted flag */
	col_t	inv_msk;	/* mask used when inverting */
	int	inv_wn;		/* window where inverted */
	rect	inv_area;	/* inverted area */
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
	rect	cs_clip;	/* clipping area to use */
	rect	cs_carea;	/* area occupied by the cursor */
	col_t	cs_msk;		/* mask used when inverting */
};

/*
 * Structure containing data of one border type.
 */
struct	borddst {
	char	bd_left;	/* width of left border */
	char	bd_right;	/* width of right border */
	char	bd_up;		/* width of upper border */
	char	bd_down;	/* width of lower border */
	word	bd_flags;	/* flags indicating which sides or corners
				   of the border can hold boxes */
	short	bd_pad;		/* alignment fix */
};

/*
 * Structure containg data for one box in the border.
 */
struct	boxactd {
	word	ba_flags;	/* flag to be set if the box is present */
	short	ba_act;		/* action code */
	word	*ba_srcp;	/* pointer to bitmap of box */
	rsize	ba_size;	/* size of box */
	point	ba_offs;	/* offset from outer side of border */
};

/*
 * Structure containing the status when writing to a window and the bitmap
 * save area.
 */
struct	bmustat {
	rect	bm_oarea;	/* the original given area */
	rect	bm_absarea;	/* as above but absolute coordinates */
	rect	bm_cliparea;	/* the clipping area set up */
	pix_d	bm_lalign;	/* relative left side of area, word aligned */
	pix_d	bm_ralign;	/* relative right side of area, word aligned */
	pix_d	bm_alalign;	/* 'bm_lalign' plus virtual screen origin */
	pix_d	bm_aralign;	/* 'bm_ralign' plus virtual screen origin */
	point	bm_offs;	/* offset to add to graphic cursor position */
	short	bm_rows;	/* number of rows area divided into */
	short	bm_cols;	/* number of columns area divided into */
	short	bm_crow;	/* current row */
	short	bm_ccol;	/* current column */
	rect	bm_vsarea;	/* virtual screen part currently in work area */
	int	bm_wn;		/* window number of work area */
	winpart *bm_wrp;	/* pointer to window parts for window */
	int	bm_npart;	/* number of window parts */
	word	bm_flags;	/* flags */
};

/*
 * Structure used when drawing.
 */
struct	drawstat {
	iwindow	*ds_wsp;	/* pointer to status for window to draw in */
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
	pix_d	fg_2dlbw;	/* two times the width of double lines border */
	pix_d	fg_dinbln;	/* distance from outer side of border to inner border line */
	pix_d	fg_bxoffs;	/* distance from outer side of border to box */
};

#ifdef PARTMPMAX
/*
 * Work area.
 */
typedef	union {
	winpart	wa_wpt[PARTMPMAX];	/* used to divide windows into rectangles */
	window	wa_win;			/* used when manipulating windows with the mouse */
	word	wa_paint[3*PAINTBSZ];	/* paint FIFO buffer */
} wrkarea;
#endif PARTMPMAX

#ifdef __STDC__

/*
 * Function prototypes for WDI internal functions.
 */
void	v_afrct(register int, register int, int, int, word, col_t);
int	v_balloc(register iwindow *);
int	v_bmfirst(register iwindow *, register int, register int, int, int);
int	v_bmnext(register iwindow *);
void	v_bmuscr(register iwindow *);
void	v_bmupd1(register iwindow *);
void	v_bmuwa(/* void */);
void	v_chinfo(register char *);
void	v_chkmpon(/* void */);
void	v_ckptn(register iwindow *);
int	v_cksize(register srect *, register srect *, struct borddst *);
void	v_clrbgr(register winpart *);
void	v_clrwin(register iwindow *, register pix_d, register pix_d, pix_d, pix_d, col_t);
void	v_cpst(register iwindow *, srect *, register srect *, struct borddst *);
void	v_cputoframe(register iwindow *, int, int, int, int, int, int);
#ifdef BLINK
void	v_cblink(/* void */);
#endif /* BLINK */
void	v_curon(/* void */);
void	v_curoff(/* void */);
#ifdef BLINK
void	v_onblnk(/* void */);
void	v_offblnk(/* void */);
#endif /* BLINK */
void	v_drwbord(register iwindow *, int, int, int, int);
void	v_drwfix(/* void */);
void	v_fixcp(/* void */);
void	v_dsphdr(register iwindow *, register int);
void	v_dspind(register iwindow *, int, int, int, int);
void	v_dsphind(register iwindow *, int, int, int, int, int, int);
void	v_dspvind(register iwindow *, int, int, int, int, int, int);
void	v_fixcols(register int);
void	v_frametocpu(register iwindow *, int, int, int, int, int, int);
void	v_ftocalgn(iwindow *, int, register int, register int, int, int, int);
void	v_iconchk(/* void */);
int	v_hviloc(register iwindow *, int *);
int	v_vviloc(register iwindow *, int *);
int	v_isqrt(register int);
void	v_invicon(/* void */);
void	v_invoff(/* void */);
void	v_invon(register iwindow *);
void	v_ldsphdr(register iwindow *, int, int, int, int, int);
void	v_mpon(/* void */);
void	v_mpoff(/* void */);
void	v_mpover(/* void */);
iwindow	*v_pwinno(/* void */);
void	v_rewrit(register iwindow *, register winpart *);
void	v_sndicon(register iicon *);
int	v_talloc(register iwindow *);
col_t	v_trc1(col_t);
col_t	v_trc2(col_t);
col_t	v_trc4(col_t);
col_t	v_trc8(col_t);
col_t	v_trc16(col_t);
void	v_trewrit(register iwindow *, register winpart *);
int	v_updrect(register int, register winpart *);
int	v_updwin(register int, register int);
void	v_wsplit(register int);
int	v_rmcon(register winpart *, register int);
int	v_rsplit(register iwindow *, winpart *, register winpart *, winpart *);
void	v_visible(int, register winpart *, int);
int	v_ovrlp(register rect *, register rect *);
void	v_cpyrect(register int);
void	v_rplrect(register int, register int);
void	v_wptnram(int, register int, register word *);

#else  /* NOT __STDC__ */

/*
 * Function declarations for WDI internal functions.
 */
void	v_afrct();
int	v_balloc();
int	v_bmfirst();
int	v_bmnext();
void	v_bmuscr();
void	v_bmupd1();
void	v_bmuwa();
void	v_chinfo();
void	v_chkmpon();
void	v_ckptn();
int	v_cksize();
void	v_clrbgr();
void	v_clrwin();
void	v_cpst();
void	v_cputoframe();
#ifdef BLINK
void	v_cblink();
#endif /* BLINK */
void	v_curon();
void	v_curoff();
#ifdef BLINK
void	v_onblnk();
void	v_offblnk();
#endif /* BLINK */
void	v_drwbord();
void	v_drwfix();
void	v_fixcp();
void	v_dsphdr();
void	v_dspind();
void	v_dsphind();
void	v_dspvind();
void	v_fixcols();
void	v_frametocpu();
void	v_ftocalgn();
void	v_iconchk();
int	v_hviloc();
int	v_vviloc();
int	v_isqrt();
void	v_invicon();
void	v_invoff();
void	v_invon();
void	v_ldsphdr();
void	v_mpon();
void	v_mpoff();
void	v_mpover();
iwindow	*v_pwinno();
void	v_rewrit();
void	v_sndicon();
int	v_talloc();
col_t	v_trc1();
col_t	v_trc2();
col_t	v_trc4();
col_t	v_trc8();
col_t	v_trc16();
void	v_trewrit();
int	v_updrect();
int	v_updwin();
void	v_wsplit();
int	v_rmcon();
int	v_rsplit();
void	v_visible();
int	v_ovrlp();
void	v_cpyrect();
void	v_rplrect();
void	v_wptnram();

#endif /* __STDC__ */
