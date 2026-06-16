/* tvdi.h */

/*
 * This file contains different constants and declarations used to
 * communicate with the TVDI.
 */

/* 1986-10-07, Diab Data AB */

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
 * Number of linked lists in MMR used by the TVDI.
 */
#define		MR_LISTS	3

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
	point	cf_mpos;	/* initial mouse position */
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
#define		V_NOMEM		(-3)	/* out of memory */
#define		V_NOSYMB	(-4)	/* symbol generator is not defined */
#define		V_USED		(-5)	/* still used */
#define		V_NOTDEF	(-6)	/* not defined */
#define		V_FIT		(-7)	/* does not fit */
#define		V_LAST		(-8)	/* last error code */

/*
 * Codes returned from the routines to write and draw in windows.
 */
#define		DRW_OK		0	/* OK */
#define		DRW_ERR		1	/* error */
