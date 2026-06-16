/* dwinc.h */

/*
 * This file contains defines and declarations for programs to access the
 * D-WindowC window handler.
 */

/* 1985-02-17, Diab Data AB */

#ifdef PICTINT
#ifndef DIRSIZ
#include	<sys/types.h>
#include	<sys/dir.h>
#endif  DIRSIZ
#endif PICTINT



/*
 * New data types.
 */
typedef		 short	pix_d;		/* distance in units of pixels */
typedef	unsigned short	col_t;		/* type used to hold a colour number */
typedef	unsigned short	word;		/* a word (2 bytes) */
typedef	unsigned long	dword;		/* a double (long) word (4 bytes) */

/*
 * This macro returns a value with the specified bit set.
 */
#define		BITPOS(x)	(1 << (x))

/*
 * Maximal number of windows.
 */
#define		MAXWINS		16

/*
 * The width and height of the screen.
 */
#define		WSCREEN		1024
#define		HSCREEN		768

/*
 * Different terminal types.
 */
#define		T_VG100		0	/* VG100 (ANSI/VT100) */
#define		T_VG200		1	/* VG200 (ANSI/VT200) */
#define		T_T4105		2	/* Tektronix 4105 */
#define		T_T4010		3	/* Tektronix 4010 */
#define		T_ADM3A		4	/* Lear Siegler ADM-3A */
#define		T_DC2		5	/* DataColor 2 */
#define		T_MAXTRM	5	/* code for last terminal */

/*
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
 * The width of single line and double lines borders.
 */
#define		SLBWIDTH	3
#define		DLBWIDTH	21

/*
 * Border boxes flags.
 */
#define		BX_HSCR		BITPOS(0)	/* horizontal scroll boxes present */
#define		BX_VSCR		BITPOS(1)	/* vertical scroll boxes present */
#define		BX_CLOS		BITPOS(2)	/* close box present */
#define		BX_SIZE		BITPOS(3)	/* size box present */
#define		BX_MOVE		BITPOS(4)	/* move box present */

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
 * Flags used when setting up an icon.
 */
#define		I_BEGIN		BITPOS(0)	/* send when left button depressed */
#define		I_END		BITPOS(1)	/* send when left button released */
#define		I_IEXBF		BITPOS(2)	/* invert by exchanging for- and background */
#define		I_ENTER		BITPOS(3)	/* send when enter area */
#define		I_LEAVE		BITPOS(4)	/* send when leave area */
#define		I_RQST		BITPOS(5)	/* only send if pending read request */
#define		I_SETCK		BITPOS(6)	/* check if fulfilled on set up */
#define		I_LZERO		BITPOS(7)	/* send only if level zero */
#define		I_TXTSZ		BITPOS(8)	/* size in units of symbol boxes */

/*
 * Structure used to set up a new icon.
 */
#define		ISEQLEN		16	/* max. length of icon report sequence */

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
#define		HDRSIZE		48		/* maximal length of window header */
#define		H_INVHD		BITPOS(0)	/* invert header */
#define		H_INVTOP	BITPOS(1)	/* invert top header */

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
#define		CMAPSZ		256	/* size of colour map table */

struct	colmap {
	col_t	cm_tbl[CMAPSZ];
};

/*
 * Font map table.
 */
#define		FMAPSZ		256	/* size of font map table */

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
 * Different values of 'wfn_kstat'.
 */
#define		WFN_N		0	/* not shift, not control */
#define		WFN_S		1	/* shift, not control */
#define		WFN_C		2	/* not shift, control */
#define		WFN_SC		3	/* shift, control */

/*
 * Highest allowed font number (the lowest is 0).
 */
#define		FMAXNO		9999

/*
 * Header for a character font.
 */
#define		CGNAMLEN	32

struct	chargen {
	short	cg_magic;		/* magic number */
	pix_d	cg_xfbs;		/* width of font box in unit of pixels */
	pix_d	cg_yfbs;		/* height of font box in unit of pixels */
	pix_d	cg_bas;			/* baseline */
	short	cg_min;			/* min defined code */
	short	cg_max;			/* max defined code */
	char	cg_dscr[CGNAMLEN];	/* string describing the font */
};

/*
 * Magic number for character generator.
 */
#define		CG_MAGIC	((short)0xffdd)

#ifdef PICTINT

/*
 * The highest allowed graphic font number (the lowest is 0).
 */
#define		GFMAXNO		9999

/*
 * Header for graphic symbol generator.
 */
struct	gsymgen {
	short	gs_magic;	/* magic number */
	int	gs_csz;		/* size of coordinate area (in units of pix_d's */
	short	gs_min;		/* code for first graphic symbol */
	short	gs_max;		/* code for last graphic symbol */
};

/*
 * Magic number for graphic symbol generator.
 */
#define		GS_MAGIC	((short)0xffdc)
#endif PICTINT

/*
 * Error codes.
 */
#define		V_NOENT		(-1)	/* no more entry left */
#define		V_ILPARA	(-2)	/* illegal parameter */
#define		V_SMALL		(-3)	/* virtual screen is too small */
#define		V_LORO		(-4)	/* failed because of locked or non-overlapable window */
#define		V_ALLSCR	(-5)	/* whole virtual screen must be visible */
#define		V_NOMEM		(-6)	/* out of memory */
#define		V_NOSYMB	(-7)	/* symbol (font) generator is not defined */
#define		V_NOTOPN	(-8)	/* window is not open */
#define		V_SPEC		(-9)	/* special window */
#define		V_NOMOVE	(-10)	/* window must not move or change size */
#define		V_ONICON	(-11)	/* icon is put on another icon */
#define		V_USED		(-12)	/* still used */
#define		V_NOTDEF	(-13)	/* not defined */
#define		V_FIT		(-14)	/* does not fit */
#define		V_ALRCR		(-15)	/* window already created */
#define		V_NOTCR		(-16)	/* window not created yet */
#ifdef PICTINT
#define		V_NOPICT	(-17)	/* no such picture file */
#define		V_ILPICT	(-18)	/* illegal format of picture file */
#define		V_NOPDP		(-19)	/* no Picture Data Program */
#define		V_ILOWN		(-20)	/* illegal owner of P.D.P. */
#define		V_SHM		(-21)	/* shared memory failure */
#define		V_FORK		(-22)	/* failed to fork */
#endif PICTINT
