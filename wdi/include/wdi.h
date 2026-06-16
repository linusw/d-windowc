/* wdi.h */

/*
 * This file contains different constants and declarations used to
 * communicate with the WDI.
 */

/* 1985-09-03, Peter Andersson, Dataindustrier DIAB AB */

#ifndef __STDC__
#ifndef volatile
#define volatile /* as empty */
#endif
#endif



/*
 * This macro returns a value with the specified bit set.
 */
#define		BITPOS(x)	(1 << (x))

/*
 * Maximal number of windows.
 */
#define		MAXWINS		16

/*
 * Number of linked lists in MMR used by the WDI.
 */
#define		MR_LISTS	8

/*
 * Distance in pixel units.
 */
typedef	short	pix_d;

/*
 * Type used to hold a colour number.
 */
typedef	unsigned short	col_t;

/*
 * A word (two bytes).
 */
typedef	unsigned short	word;

/*
 * A double word (four bytes).
 */
typedef	unsigned long	dword;

/*
 * A point.
 */
typedef	struct {
	pix_d	p_x;	/* x coordinate of point */
	pix_d	p_y;	/* y coordinate of point */
} point;

/*
 * Size of a rectangle.
 */
typedef	struct {
	pix_d	s_x;	/* x size */
	pix_d	s_y;	/* y size */
} rsize;

/*
 * A rectangle described by its lower left corner and its size.
 */
typedef	struct {
	point	r_o;	/* origin (lower left corner) */
	rsize	r_s;	/* size of rectangle */
} srect;

/*
 * Structure used when opening a new window.
 */
typedef	struct {
	srect	w_virt;		/* size and location of the virtual screen */
	srect	w_wind;		/* size and location of the window */
	col_t	w_bcolr;	/* initial background colour */
	col_t	w_fcolr;	/* initial foreground colour */
	col_t	w_cbcolr;	/* background colour inside window */
	col_t	w_cfcolr;	/* foreground colour inside window */
	col_t	w_invmsk;	/* mask used when inverting */
	short	w_border;	/* border type */
	short	w_symbl;	/* initial symbol set */
	word	w_boxes;	/* user boxes in the border */
	word	w_flags;	/* flags */
} window;

/*
 * Constants and flags used when opening a new window.
 *
 * Different border types. The constants which looks like XXXXBORD where X
 * is either S or D stands for a combination of Single and Double lines
 * borders. The first letter is the left side, the second the right side, the
 * third the upper side, and the fourth the lower side.
 */
#define		NOBORDER	0		/* no border */
#define		SLBORDER	1		/* single line border */
#define		DLBORDER	2		/* double lines border */
#define		DSSSBORD	3
#define		SDSSBORD	4
#define		SSDSBORD	5
#define		SSSDBORD	6
#define		DDSSBORD	7
#define		DSDSBORD	8
#define		DSSDBORD	9
#define		SDDSBORD	10
#define		SDSDBORD	11
#define		SSDDBORD	12
#define		DDDSBORD	13
#define		DDSDBORD	14
#define		DSDDBORD	15
#define		SDDDBORD	16

/*
 * Border boxes flags.
 */
#define		BX_HSCR		BITPOS(0)	/* horizontal scroll boxes present */
#define		BX_VSCR		BITPOS(1)	/* vertical scroll boxes present */
#define		BX_CLOS		BITPOS(2)	/* close box present */
#define		BX_SIZE		BITPOS(3)	/* size box present */
#define		BX_MOVE		BITPOS(4)	/* move box present */
#define		BX_LAST		4

/*
 * Window flags.
 */
#define		W_OVRLP		BITPOS(0)	/* window overlapped flag */
#define		W_SBMAP		BITPOS(1)	/* save bitmap of window */
#define		W_STEXT		BITPOS(2)	/* save text contents of window */
#define		W_TXTSZ		BITPOS(3)	/* size in units of symbol boxes */
#define		W_LOCK		BITPOS(4)	/* window locked on level 0 */
#define		W_NOVER		BITPOS(5)	/* window must not be overlapped */
#define		W_NOMOVE	BITPOS(6)	/* window must not move or change size */
#define		W_ALLSCR	BITPOS(7)	/* whole virtual screen must be visible */
#define		W_SPEC		BITPOS(8)	/* special window */
#define		W_IKYBRD	BITPOS(9)	/* ignore keyboard input */
#define		W_IEXBF		BITPOS(10)	/* invert by exchange fore- and background */
#define		W_CURON		BITPOS(11)	/* symbol cursor on flag */
#define		W_BLNKON	BITPOS(12)	/* symbol cursor blink on flag */

/*
 * Structure used when setting up an icon.
 */
#define		ISEQLEN		16	/* max. length of icon report sequence */

typedef	struct {
	srect	i_area;		/* the icon area */
	char	i_seq[ISEQLEN];	/* sequence to be put in keyboard buffer */
	col_t	i_invmsk;	/* mask used when inverting */
	word	i_flags;	/* flags */
} icon;

/*
 * Flags used when setting up an icon.
 */
#define		I_BEGIN		BITPOS(0)	/* send when "begin command" */
#define		I_END		BITPOS(1)	/* send when "end command" */
#define		I_IEXBF		BITPOS(2)	/* invert by exchanging for- and background */
#define		I_ENTER		BITPOS(3)	/* send when enter area */
#define		I_LEAVE		BITPOS(4)	/* send when leave area */
#define		I_RQST		BITPOS(5)	/* request user supplied
						   function to determine if
						   sequence shall be sent */
#define		I_SETCK		BITPOS(6)	/* check if fulfilled on set up */
#define		I_LZERO		BITPOS(7)	/* send only if level zero */
#define		I_TXTSZ		BITPOS(8)	/* size in units of symbol boxes */
#define		I_LAST		8

/*
 * Structure used to change the layout of the mouse pointer.
 */
typedef	struct {
	rsize	m_size;		/* the size of the mouse pointer */
	point	m_point;	/* the pointing pixel */
	dword	m_bg[32];	/* specifies cleared pixels */
	dword	m_fg[32];	/* specifies set pixels */
	col_t	m_bcolr;	/* colour to use when cleared pixel */
	col_t	m_fcolr;	/* colour to use when set pixel */
} mouse;

/*
 * The maximal length of a window header and flags to be used when setting
 * up a window header.
 */
#define		HDRSIZE		48
#define		H_INVHD		BITPOS(0)	/* invert header */
#define		H_INVTOP	BITPOS(1)	/* invert top header */

/*
 * Header structure used when defining a new symbol generator.
 */
typedef	struct {
	rsize	sh_fbs;		/* size of font box */
	short	sh_min;		/* code for first symbol */
	short	sh_max;		/* code for last symbol */
} symbghd;

/*
 * Header structure used when defining a new graphic symbol generator.
 */
typedef	struct {
	int	gsg_csz;	/* size of coordinate area (in units of pix_d's */
	short	gsg_min;	/* code for first graphic symbol */
	short	gsg_max;	/* code for last graphic symbol */
} gsymghd;

/*
 * Nominal size of a graphic symbol.
 */
#define		GSYMBNSZ	10000

/*
 * Structure containing configuration data used when initializing the WDI.
 */
typedef	struct {
	rsize	cf_scsz;	/* screen size */
	int	cf_rorg;	/* pixel row for origin */
	int	cf_corg;	/* # of words from left side of frame buffer for origin */
	int	cf_mwidth;	/* width of one pixel row in the frame buffer */
	int	cf_bppix;	/* number of bits per pixel */
	long	cf_colrs;	/* number of colours */
	point	cf_msav;	/* coordinate of mouse pointer save area */
	srect	cf_wrk;		/* coordinate and size of work area */
	pix_d	cf_brdw;	/* distance between the lines in a double lines border */
	pix_d	cf_sbsz;	/* width of short side of border box */
	pix_d	cf_lbsz;	/* width of long side of border box */
	point	cf_mpos;	/* initial mouse position */
	struct {		/* pointer to border box bitmaps */
		word	*cf_clos;	/* close box bitmap */
		word	*cf_move;	/* move box bitmap */
		word	*cf_size;	/* size box bitmap */
		word	*cf_uscr;	/* scroll up box bitmap */
		word	*cf_dscr;	/* scroll down box bitmap */
		word	*cf_lscr;	/* scroll left box bitmap */
		word	*cf_rscr;	/* scroll right box bitmap */
	} cf_bxs;
	struct {		/* hardware addresses */
		volatile word	*cf_areg;	/* address register */
		volatile word	*cf_sreg;	/* status register */
		volatile word	*cf_creg;	/* command register (write) */
		volatile word	*cf_crreg;	/* command register (read) */
		volatile word	*cf_drd;	/* "DMA read" port */
		volatile word	*cf_dstat;	/* DMA status flag */
	} cf_regs;
} config;

/*
 * Different types of mouse changes.
 */
#define		M_MOVE		0	/* mouse has moved */
#define		M_CMDBEG	1	/* "command begin" given */
#define		M_CMDEND	2	/* "command end" given */
#define		M_CMDLEV	3	/* "level command" given */
#define		M_CPBEG		4	/* "copy begin" given */
#define		M_CPEND		5	/* "copy end" given */

/*
 * Error codes returned by the WDI functions.
 */
#define		V_NOENT		(-1)	/* no more entry left */
#define		V_ILPARA	(-2)	/* illegal parameter */
#define		V_SMALL		(-3)	/* virtual screen is too small */
#define		V_LORO		(-4)	/* failed because of locked or non-overlapable window */
#define		V_ALLSCR	(-5)	/* whole virtual screen must be visible */
#define		V_NOMEM		(-6)	/* out of memory */
#define		V_NOSYMB	(-7)	/* symbol generator is not defined */
#define		V_NOTOPN	(-8)	/* window is not open */
#define		V_SPEC		(-9)	/* special window */
#define		V_NOMOVE	(-10)	/* window must not move or change size */
#define		V_ONICON	(-11)	/* icon is put on another icon */
#define		V_USED		(-12)	/* still used */
#define		V_NOTDEF	(-13)	/* not defined */
#define		V_FIT		(-14)	/* does not fit */
#define		V_LAST		(-14)	/* last error code */

/*
 * Codes returned from the routines to write and draw in windows.
 */
#define		DRW_OK		0	/* OK */
#define		DRW_ERR		1	/* error */

#ifdef __STDC__

/*
 * Function prototypes.
 */
void		v_bground(register word *, register col_t, register col_t, col_t);
int		v_bmdump(int, int, int, int, int, register unsigned char *);
int		v_bmstat(int, int *, int *, int *);
int		v_chact(register int, register int (*)());
int		v_clact(register int, register int (*)());
void		v_dcptxt(register int);
int		v_defsgen(register symbghd *);
int		v_defsymb(int, register int, register int, register word *);
void		v_drawbg(/* void */);
int		v_pdraw(register int);
void		v_edraw(/* void */);
int		v_freesgen(register int);
unsigned char	*v_gcptxt(register int);
int		v_gdefsg(register gsymghd *);
int		v_defgsym(int, register int *, register pix_d *);
int		v_getgsg(register int, gsymghd *, register int *, register pix_d *);
int		v_gfresg(register int);
void		v_init(config *);
void		v_kbputs(register char *, register int);
int		v_levact(register int, register int (*)(), register int (*)());
void		v_mousch(int, int, int);
void		v_mpdisble(/* void */);
void		v_mpenble(/* void */);
int		v_mpglbl(register int);
int		v_mpnt(register int, register mouse *);
int		v_mvmous(int, int *, int *);
int		v_nxtwn(/* void */);
int		v_opncnt(/* void */);
void		v_restor(/* void */);
int		v_rm1icon(register int, register int);
int		v_rmicon(register int);
int		v_szhint(int, register int, register int);
void		v_wclose(register int);
int		v_wflags(register int, register word);
int		v_whead(register int, unsigned char *, int, word);
int		v_wicon(register int, register icon *);
int		v_walter(register int, register window *);
int		v_wlevel(register int);
int		v_wopen(register window *);
int		v_wstat(register int, register window *);
int		v_wtol(register int);

void		v_cpmem(register char *, register char *, register int);

#else  /* NOT __STDC__ */

/*
 * Function declarations.
 */
void		v_bground();
int		v_bmdump();
int		v_bmstat();
int		v_chact();
int		v_clact();
void		v_dcptxt();
int		v_defsgen();
int		v_defsymb();
void		v_drawbg();
int		v_pdraw();
void		v_edraw();
int		v_freesgen();
unsigned char	*v_gcptxt();
int		v_gdefsg();
int		v_defgsym();
int		v_getgsg();
int		v_gfresg();
void		v_init();
void		v_kbputs();
int		v_levact();
void		v_mousch();
void		v_mpdisble();
void		v_mpenble();
int		v_mpglbl();
int		v_mpnt();
int		v_mvmous();
int		v_nxtwn();
int		v_opncnt();
void		v_restor();
int		v_rm1icon();
int		v_rmicon();
int		v_szhint();
void		v_wclose();
int		v_wflags();
int		v_whead();
int		v_wicon();
int		v_walter();
int		v_wlevel();
int		v_wopen();
int		v_wstat();
int		v_wtol();

void		v_cpmem();

#endif /* __STDC__ */
