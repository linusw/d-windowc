/* config.h */

/*
 * This file contains hardware dependent things and constants to configurate
 * the D-WindowC window handler.
 */

/* 1985-02-18, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Macro to write one word to a physical (or logical) address.
 */
#define		Outw(x, p)	(*((word *)(p)) = (word)(x))

/*
 * The size of the visible part of the screen.
 */
#ifdef SCA
# define	SCXSIZE		640
# define	SCYSIZE		256
#else
# define	SCXSIZE		1024
# define	SCYSIZE		768
#endif /* SCA */

/*
 * The initial mouse pointer position.
 */
#define		IMPOSX		(SCXSIZE / 2)
#define		IMPOSY		(SCYSIZE / 2)

/*
 * The pixel row for the origin (counted from the upper side of the frame
 * buffer).
 */
#ifdef SCA
# define	ROW_ORG		255
#else
# define	ROW_ORG		767
#endif /* SCA */

/*
 * The word # for the origin counted from the left side of the frame buffer.
 */
#define		COL_ORG		0

/*
 * The width of the frame buffer in units of words.
 */
#define		MEM_WIDTH	512

/*
 * Number of bits per pixel.
 */
#define		BITPPIX		8

/*
 * The coordinate of the mouse save area.
 */
#define		MOUSXCOORD	0
#define		MOUSYCOORD	(-32)

/*
 * The coordinate and size of the work area.
 */
#define		WRKXCOORD	32
#define		WRKYCOORD	(-256)
#define		WRKXSIZE	(1024 - 32)
#define		WRKYSIZE	256

/*
 * The distance between the lines in a double lines border.
 */
#define		DLWIDTH		16

/*
 * The width of the short and long box sides.
 */
#define		SBOXSIZE	14
#define		LBOXSIZE	21

/*
 * Some different colours.
 */
#define		C_BLACK		0
#define		C_WHITE		1
#define		C_INV		255	/* colour used when inverting by XOR */

#ifdef MAIN
/*
 * Bit maps for the border boxes.
 * The bitmaps are stored as words (2 bytes) with the first word representing
 * the lower left corner of the box. The words are stored columnwise, so if the
 * width of the box is greater than 16 pixels the next column is found starting
 * at H, the third at 2*H, etc. (H is the height of the box).
 */
static	word	bx_bclos[] = {		/* the close box */
	0x3fff,
	0x2001,
	0x2001,
	0x27f9,

	0x2409,
	0x2529,
	0x24c9,
	0x24c9,

	0x2529,
	0x2409,
	0x27f9,
	0x2001,

	0x2001,
	0x3fff
};

static	word	bx_bmove[] = {		/* the move box */
	0x3fff,
	0x2001,
	0x21fd,
	0x2105,

	0x2105,
	0x2fe5,
	0x2825,
	0x2825,

	0x283d,
	0x2821,
	0x2821,
	0x2fe1,

	0x2001,
	0x3fff
};

static	word	bx_bsize[] = {		/* the size box */
	0x3fff,
	0x3001,
	0x2801,
	0x2401,

	0x2201,
	0x2101,
	0x20ff,
	0x2081,

	0x2081,
	0x2081,
	0x2081,
	0x2081,

	0x2081,
	0x3fff
};

static	word	bx_buscr[] = {		/* the scroll up box */
	0x3fff,
	0x2001,
	0x21e1,
	0x2121,

	0x2121,
	0x2121,
	0x2121,
	0x2121,

	0x2121,
	0x2121,
	0x2121,
	0x2121,

	0x2121,
	0x2f3d,
	0x2805,
	0x2409,

	0x2211,
	0x2121,
	0x20c1,
	0x2001,

	0x3fff
};

static	word	bx_bdscr[] = {		/* the scroll down box */
	0x3fff,
	0x2001,
	0x20c1,
	0x2121,

	0x2211,
	0x2409,
	0x2805,
	0x2f3d,

	0x2121,
	0x2121,
	0x2121,
	0x2121,

	0x2121,
	0x2121,
	0x2121,
	0x2121,

	0x2121,
	0x2121,
	0x21e1,
	0x2001,

	0x3fff
};

static	word	bx_blscr[] = {		/* the scroll left box */
	0xffff,		/* start of the 16 leftmost pixels */
	0x0001,
	0x00c1,
	0x00a1,

	0x0091,
	0xff89,
	0x0005,
	0x0005,

	0xff89,
	0x0091,
	0x00a1,
	0x00c1,

	0x0001,
	0xffff,

	0x001f,		/* start of the 16 rightmost pixels */
	0x0010,
	0x0010,
	0x0010,

	0x0010,
	0x0017,
	0x0014,
	0x0014,

	0x0017,
	0x0010,
	0x0010,
	0x0010,

	0x0010,
	0x001f
};

static	word	bx_brscr[] = {		/* the scroll right box */
	0xffff,		/* start of the 16 leftmost pixels */
	0x0001,
	0x6001,
	0xa001,

	0x2001,
	0x3ffd,
	0x0005,
	0x0005,

	0x3ffd,
	0x2001,
	0xa001,
	0x6001,

	0x0001,
	0xffff,

	0x001f,		/* start of the 16 rightmost pixels */
	0x0010,
	0x0010,
	0x0010,

	0x0011,
	0x0012,
	0x0014,
	0x0014,

	0x0012,
	0x0011,
	0x0010,
	0x0010,

	0x0010,
	0x001f
};
#endif MAIN
