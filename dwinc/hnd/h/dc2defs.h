/*
** DC.2
*/

#define TRUE		1
#define FALSE		0

#define YES		1
#define NO		0

#define ETX		3	/* End of TeXt */
#define	ESC		27	/* Escape char */

#define	DC_WRKSZ	100	/* Initial work buffer size */

#define	DC_MAGN		(1 <<0)	/* Magnification flag */
#define	DC_SFNLD	(1 <<1)	/* Scaled fonts loaded */
#define	DC_DEFKEY	(1 <<2)	/* DoCopy key defined flag */
#define DC_MSPEC	(1 <<3)	/* Special Mode */
#define	DC_MCR		(1 <<4)	/* CR Mode */
#define DC_MY256	(1 <<5) /* Y-Resolution 256 */
#define DC_CURON	(1 <<6)	/* Cursor on/off flag */
#define	DC_CURLOCK	(1 <<7)	/* Cursor color lock */
#define	DC_HAIRCROSS	(1 <<8)	/* Change the mouse to a haircross */
#define	DC_SCALE	(1 <<9)	/* Scale flag */
#define	DC_KBREADY	(1 <<10) /* Keyboard ready for buffered input */
#define	DC_SCON		(1 <<11) /* Text cursor on/off */
#define DC_FONT0	(1 <<12) /* Font 0 currently in use */
#define DC_SYMBGEN	(1 <<13) /* Symbol gen instead of char gen */
#ifdef SCA
#define DC_PROTFX	(1 <<14) /* Executing protected field */
#define DC_TRANSP	(1 <<15) /* Transparent text mode */
#endif

#define	MAX_POLYP	20	/* Size of polyline buf, (Max scale of fat lines */
/*
**	Hardcopy filter
*/
#define	D_PPATH		"/usr/lib/DWindowC/bin/b3150"
#define	D_PEXEC		"b3150"


/*
**  COMMAND TYPES
*/
#define ZERO_BYTE	0		/* zero parameters		*/
#define ONE_BYTE	1		/* one				*/
#define TWO_BYTE	2		/* two				*/
#define FOUR_BYTE	3		/* four				*/
#define SIX_BYTE	4		/* six				*/
#define VAR_BYTE	5		/* variable N:o parameters	*/
/*
** ZERO BYTE COMMANDS
*/
#define INIT		1
#define CLEAR		2
#define PUSH		3
#define POP		4
#define	PAINT		5
/*
** ONE BYTE COMMANDS
*/
#define FGCOL		1
#define BGCOL		2
#define DIR		3
#define IOPAGE		4
#define VIDEOPAGE	5
#define FGPAGE		6
#define BGPAGE		7
#define GEN		8
#define MODE		9
/*
** TWO BYTE COMMANDS
*/
#define SCALE		1
#define STEP		2
#define FLASH		3
#define POSABS_4	4
#define LINEABS_4	5
#define RECTABS_4	6
#define	FRAMEABS_4	7
/*
** FOUR BYTE COMMANDS
*/
#define MIX		1
#define POSREL		2
#define LINEREL		3
#define RECTREL		4
#define	FRAMEREL	5
#define POSABS		6
#define LINEABS		7
#define RECTABS		8
#define	FRAMEABS	9
#define	MAGN		10
/*
** SIX BYTE COMMANDS
*/
#define GENNEW		1
#define CIRCLE		2
#define DASHLINE	3
/*
** VAR BYTE COMMANDS
*/
#define	ARC		1
#define GENDEF		2
#define EXEC		3
#define CURS		4
#define KEYB		5
/*
** USER DEF PROG
*/
#ifdef SCA
#define PROTF		6
#else
#define SPEC0		6
#endif
#define SPEC1		7
#define SPEC2		8
#define SPEC3		9
#define SPEC4		10
#define SPEC5		11
#define SPEC6		12
#define SPEC7		13

/*
**  mode codes
*/
#define X640		0
#define X320		1
#define Y512		2
#define Y256		3
#define INTERLACE	4
#define NO_INTERLACE	5
#define DOTTING		6
#define NO_DOTTING	7
#define AUTONEWL	16
#define NO_AUTONEWL	17
#define TRANSP		18
#define NO_TRANSP	19
#define CR		20
#define NOCR		21
#define SPEC		22
#define NOSPEC		23

/*
**  cursor commands
*/
#define CUROFF		0
#define CURON		1
#define CURTRACK	2
#define CURLINE		3
#define CURHCROS	4		/* Haircross ON */
#define	CURNOHC		5		/* Haircross OFF */
#define CURHYST		8
#define CURLOCK		9
#define CURREAD		16
#define CURPOSIT	17
#define CURCOPY		18
#define CURSET		19
#define CURSCALE	20
#define	CURSTEP		32

/*
** keyboard commands
*/
#define	KBMODE		0
#define	KBECHO		1
#define	KBRECT		2

/*
**  define commands used by symbol string
*/
#define	FCOL		0300
#define	BCOL		0301
#define	PCOL		0302
#define	DIRBIAS0	0304
#define	DIRBIAS1	0305
#define	DIRBIAS2	0306
#define	DIRBIAS3	0307
#define	MOVE_UP		0310
#define	MOVE_RIGHT	0311
#define	MOVE_DOWN	0312
#define	MOVE_LEFT	0313
#define	DOT_UP		0314
#define	DOT_RIGHT	0315
#define	DOT_DOWN	0316
#define	DOT_LEFT	0317
#define	COLOR0		0320
#define	COLOR1		0321
#define	COLOR2		0322
#define	COLOR3		0323
#define	COLOR4		0324
#define	COLOR5		0325
#define	COLOR6		0326
#define	COLOR7		0327
#define	COLOR8		0330
#define	COLOR9		0331
#define	COLOR10		0332
#define	COLOR11		0333
#define	COLOR12		0334
#define	COLOR13		0335
#define	COLOR14		0336
#define	COLOR15		0337
#define	SYMSCALE	0340
#define	SYMPAINT	0350
#define	SYMCIRCLE	0351
#define SYMARC		0352
#define	MOVE		0360
#define	SYMLINE		0361
#define	SYMRECT		0362
#define	SYMFRAME	0363
#define	CALL		0370
#define	XCALL		0371
#define	SYMPOS		0376
#define	EOS		0377

/*
**	Defines HardCopy commands
*/
#define	DOCOPY		040
#define	DEFMIX		060
#define	MARGIN		062
#define	DEFRIBB		063
#define	DEFKEY		070
#define	TXTETX		0100
#define	TXT60s		101
#define	TXTTIM		102

/*
**  DEFINES THE TRANSLATE TABLE
**  table index: 8 bit host computer command code subtracted with 0240,
**  first position: command type
**  second position: new comand code
*/
#ifdef SCA
#define	TRANSLATE_TABLE {\
	{ZERO_BYTE, INIT},		/*	0  INIT		*/\
	{ZERO_BYTE, CLEAR},		/*	1  CLEAR	*/\
	{ONE_BYTE, FGCOL},		/*	2  FGCOL	*/\
	{ONE_BYTE, BGCOL},		/*	3  BGCOL	*/\
	{ONE_BYTE, DIR},		/*	4  DIR		*/\
	{TWO_BYTE, SCALE},		/*	5  SCALE	*/\
	{TWO_BYTE, STEP},		/*	6  STEP		*/\
	{FOUR_BYTE, MAGN},		/*	7  MAGN		*/\
	{9, 0}, 			/*	8  NOT USED	*/\
	{9, 0}, 			/*	9  NOT USED	*/\
	{9, 0}, 			/*	10 NOT USED	*/\
	{9, 0}, 			/*	11 NOT USED	*/\
	{9, 0}, 			/*	12 NOT USED	*/\
	{9, 0}, 			/*	13 NOT USED	*/\
	{9, 0}, 			/*	14 NOT USED	*/\
	{9, 0}, 			/*	15 NOT USED	*/\
	{ONE_BYTE, IOPAGE},		/*	16 IOPAGE	*/\
	{ONE_BYTE, VIDEOPAGE},		/*	17 VIDEOPAGE	*/\
	{ONE_BYTE, FGPAGE}, 		/*	18 FGPAGE	*/\
	{ONE_BYTE, BGPAGE},		/*	19 BGPAGE	*/\
	{9, 0}, 			/*	20 NOT USED	*/\
	{9, 0}, 			/*	21 NOT USED	*/\
	{9, 0}, 			/*	22 NOT USED	*/\
	{9, 0}, 			/*	23 NOT USED	*/\
	{FOUR_BYTE, MIX},		/*	24 MIX		*/\
	{TWO_BYTE, FLASH},		/*	25 FLASH	*/\
	{9, 0}, 			/*	26 NOT USED	*/\
	{9, 0}, 			/*	27 NOT USED	*/\
	{ZERO_BYTE, PUSH},		/*	28 PUSH		*/\
	{ZERO_BYTE, POP}, 		/*	29 POP		*/\
	{9, 0}, 			/*	30 NOT USED	*/\
	{9, 0}, 			/*	31 NOT USED	*/\
	{ONE_BYTE, GEN},		/*	32 GEN		*/\
	{SIX_BYTE, GENNEW},		/*	33 GENNEW	*/\
	{VAR_BYTE, GENDEF},		/*	34 GENDEF	*/\
	{VAR_BYTE, EXEC},		/*	35 EXEC		*/\
	{9, 0}, 			/*	36 NOT USED	*/\
	{9, 0}, 			/*	37 NOT USED	*/\
	{9, 0}, 			/*	38 NOT USED	*/\
	{9, 0}, 			/*	39 NOT USED	*/\
	{FOUR_BYTE, POSABS},		/*	40 POSABS	*/\
	{TWO_BYTE, POSABS_4},		/*	41 POSABS_4	*/\
	{FOUR_BYTE, POSREL},		/*	42 POSREL	*/\
	{9, 0}, 			/*	43 NOT USED	*/\
	{FOUR_BYTE, LINEABS},		/*	44 LINEABS	*/\
	{TWO_BYTE, LINEABS_4},		/*	45 LINEABS_4	*/\
	{FOUR_BYTE, LINEREL},		/*	46 LINEREL	*/\
	{9, 0}, 			/*	47 NOT USED	*/\
	{FOUR_BYTE, RECTABS},		/*	48 RECTABS	*/\
	{TWO_BYTE, RECTABS_4},		/*	49 RECTABS_4	*/\
	{FOUR_BYTE, RECTREL},		/*	50 RECTREL	*/\
	{9, 0}, 			/*	51 NOT USED	*/\
	{FOUR_BYTE, FRAMEABS},		/*	52 FRAMEABS	*/\
	{TWO_BYTE, FRAMEABS_4},		/*	53 FRAMEABS_4	*/\
	{FOUR_BYTE, FRAMEREL},		/*	54 FRAMEREL	*/\
	{9, 0}, 			/*	55 NOT USED	*/\
	{9, 0}, 			/*	56 NOT USED	*/\
	{9, 0}, 			/*	57 NOT USED	*/\
	{9, 0}, 			/*	58 NOT USED	*/\
	{9, 0}, 			/*	59 NOT USED	*/\
	{9, 0}, 			/*	60 NOT USED	*/\
	{9, 0}, 			/*	61 NOT USED	*/\
	{9, 0}, 			/*	62 NOT USED	*/\
	{9, 0}, 			/*	63 NOT USED	*/\
	{ZERO_BYTE, PAINT},		/*	64 PAINT	*/\
	{SIX_BYTE, CIRCLE},		/*	65 CIRCLE	*/\
	{VAR_BYTE, ARC}, 		/*	66 ARC		*/\
	{SIX_BYTE, DASHLINE},		/*	67 DASHLINE	*/\
	{9, 0}, 			/*	68 NOT USED	*/\
	{9, 0}, 			/*	69 NOT USED	*/\
	{9, 0}, 			/*	70 NOT USED	*/\
	{9, 0}, 			/*	71 NOT USED	*/\
	{9, 0}, 			/*	72 NOT USED	*/\
	{9, 0}, 			/*	73 NOT USED	*/\
	{9, 0}, 			/*	74 NOT USED	*/\
	{9, 0}, 			/*	75 NOT USED	*/\
	{9, 0}, 			/*	76 NOT USED	*/\
	{9, 0}, 			/*	77 NOT USED	*/\
	{9, 0}, 			/*	78 NOT USED	*/\
	{9, 0}, 			/*	79 NOT USED	*/\
	{ONE_BYTE, MODE},		/*	80 MODE		*/\
	{VAR_BYTE, CURS},		/*	81 CURS		*/\
	{VAR_BYTE, KEYB},		/*	82 KEYB		*/\
	{9, 0}, 			/*	83 NOT USED	*/\
	{9, 0}, 			/*	84 NOT USED	*/\
	{9, 0}, 			/*	85 NOT USED	*/\
	{9, 0}, 			/*	86 NOT USED	*/\
	{9, 0}, 			/*	87 NOT USED	*/\
	{VAR_BYTE, SPEC1},		/*	88 SPEC0	*/\
	{VAR_BYTE, PROTF},		/*	89 SPEC1	*/\
	{VAR_BYTE, SPEC2},		/*	90 SPEC2	*/\
	{VAR_BYTE, SPEC3},		/*	91 SPEC3	*/\
	{VAR_BYTE, SPEC4},		/*	92 SPEC4	*/\
	{VAR_BYTE, SPEC5},		/*	93 SPEC5	*/\
	{VAR_BYTE, SPEC6},		/*	94 SPEC6	*/\
	{VAR_BYTE, SPEC7}		/*	95 SPEC7	*/\
}
#else
#define	TRANSLATE_TABLE {\
	{ZERO_BYTE, INIT},		/*	0  INIT		*/\
	{ZERO_BYTE, CLEAR},		/*	1  CLEAR	*/\
	{ONE_BYTE, FGCOL},		/*	2  FGCOL	*/\
	{ONE_BYTE, BGCOL},		/*	3  BGCOL	*/\
	{ONE_BYTE, DIR},		/*	4  DIR		*/\
	{TWO_BYTE, SCALE},		/*	5  SCALE	*/\
	{TWO_BYTE, STEP},		/*	6  STEP		*/\
	{FOUR_BYTE, MAGN},		/*	7  MAGN		*/\
	{9, 0}, 			/*	8  NOT USED	*/\
	{9, 0}, 			/*	9  NOT USED	*/\
	{9, 0}, 			/*	10 NOT USED	*/\
	{9, 0}, 			/*	11 NOT USED	*/\
	{9, 0}, 			/*	12 NOT USED	*/\
	{9, 0}, 			/*	13 NOT USED	*/\
	{9, 0}, 			/*	14 NOT USED	*/\
	{9, 0}, 			/*	15 NOT USED	*/\
	{ONE_BYTE, IOPAGE},		/*	16 IOPAGE	*/\
	{ONE_BYTE, VIDEOPAGE},		/*	17 VIDEOPAGE	*/\
	{ONE_BYTE, FGPAGE}, 		/*	18 FGPAGE	*/\
	{ONE_BYTE, BGPAGE},		/*	19 BGPAGE	*/\
	{9, 0}, 			/*	20 NOT USED	*/\
	{9, 0}, 			/*	21 NOT USED	*/\
	{9, 0}, 			/*	22 NOT USED	*/\
	{9, 0}, 			/*	23 NOT USED	*/\
	{FOUR_BYTE, MIX},		/*	24 MIX		*/\
	{TWO_BYTE, FLASH},		/*	25 FLASH	*/\
	{9, 0}, 			/*	26 NOT USED	*/\
	{9, 0}, 			/*	27 NOT USED	*/\
	{ZERO_BYTE, PUSH},		/*	28 PUSH		*/\
	{ZERO_BYTE, POP}, 		/*	29 POP		*/\
	{9, 0}, 			/*	30 NOT USED	*/\
	{9, 0}, 			/*	31 NOT USED	*/\
	{ONE_BYTE, GEN},		/*	32 GEN		*/\
	{SIX_BYTE, GENNEW},		/*	33 GENNEW	*/\
	{VAR_BYTE, GENDEF},		/*	34 GENDEF	*/\
	{VAR_BYTE, EXEC},		/*	35 EXEC		*/\
	{9, 0}, 			/*	36 NOT USED	*/\
	{9, 0}, 			/*	37 NOT USED	*/\
	{9, 0}, 			/*	38 NOT USED	*/\
	{9, 0}, 			/*	39 NOT USED	*/\
	{FOUR_BYTE, POSABS},		/*	40 POSABS	*/\
	{TWO_BYTE, POSABS_4},		/*	41 POSABS_4	*/\
	{FOUR_BYTE, POSREL},		/*	42 POSREL	*/\
	{9, 0}, 			/*	43 NOT USED	*/\
	{FOUR_BYTE, LINEABS},		/*	44 LINEABS	*/\
	{TWO_BYTE, LINEABS_4},		/*	45 LINEABS_4	*/\
	{FOUR_BYTE, LINEREL},		/*	46 LINEREL	*/\
	{9, 0}, 			/*	47 NOT USED	*/\
	{FOUR_BYTE, RECTABS},		/*	48 RECTABS	*/\
	{TWO_BYTE, RECTABS_4},		/*	49 RECTABS_4	*/\
	{FOUR_BYTE, RECTREL},		/*	50 RECTREL	*/\
	{9, 0}, 			/*	51 NOT USED	*/\
	{FOUR_BYTE, FRAMEABS},		/*	52 FRAMEABS	*/\
	{TWO_BYTE, FRAMEABS_4},		/*	53 FRAMEABS_4	*/\
	{FOUR_BYTE, FRAMEREL},		/*	54 FRAMEREL	*/\
	{9, 0}, 			/*	55 NOT USED	*/\
	{9, 0}, 			/*	56 NOT USED	*/\
	{9, 0}, 			/*	57 NOT USED	*/\
	{9, 0}, 			/*	58 NOT USED	*/\
	{9, 0}, 			/*	59 NOT USED	*/\
	{9, 0}, 			/*	60 NOT USED	*/\
	{9, 0}, 			/*	61 NOT USED	*/\
	{9, 0}, 			/*	62 NOT USED	*/\
	{9, 0}, 			/*	63 NOT USED	*/\
	{ZERO_BYTE, PAINT},		/*	64 PAINT	*/\
	{SIX_BYTE, CIRCLE},		/*	65 CIRCLE	*/\
	{VAR_BYTE, ARC}, 		/*	66 ARC		*/\
	{SIX_BYTE, DASHLINE},		/*	67 DASHLINE	*/\
	{9, 0}, 			/*	68 NOT USED	*/\
	{9, 0}, 			/*	69 NOT USED	*/\
	{9, 0}, 			/*	70 NOT USED	*/\
	{9, 0}, 			/*	71 NOT USED	*/\
	{9, 0}, 			/*	72 NOT USED	*/\
	{9, 0}, 			/*	73 NOT USED	*/\
	{9, 0}, 			/*	74 NOT USED	*/\
	{9, 0}, 			/*	75 NOT USED	*/\
	{9, 0}, 			/*	76 NOT USED	*/\
	{9, 0}, 			/*	77 NOT USED	*/\
	{9, 0}, 			/*	78 NOT USED	*/\
	{9, 0}, 			/*	79 NOT USED	*/\
	{ONE_BYTE, MODE},		/*	80 MODE		*/\
	{VAR_BYTE, CURS},		/*	81 CURS		*/\
	{VAR_BYTE, KEYB},		/*	82 KEYB		*/\
	{9, 0}, 			/*	83 NOT USED	*/\
	{9, 0}, 			/*	84 NOT USED	*/\
	{9, 0}, 			/*	85 NOT USED	*/\
	{9, 0}, 			/*	86 NOT USED	*/\
	{9, 0}, 			/*	87 NOT USED	*/\
	{VAR_BYTE, SPEC0},		/*	88 SPEC0	*/\
	{VAR_BYTE, SPEC1},		/*	89 SPEC1	*/\
	{VAR_BYTE, SPEC2},		/*	90 SPEC2	*/\
	{VAR_BYTE, SPEC3},		/*	91 SPEC3	*/\
	{VAR_BYTE, SPEC4},		/*	92 SPEC4	*/\
	{VAR_BYTE, SPEC5},		/*	93 SPEC5	*/\
	{VAR_BYTE, SPEC6},		/*	94 SPEC6	*/\
	{VAR_BYTE, SPEC7}		/*	95 SPEC7	*/\
}
#endif
/*
**  Trend Curve defs
*/
#define		CURVDEF		'\040'
#define		CURVDAT		'\041'
#define		DRWCURV		'\042'
#define		UPDATE		'\043'
#define		RMCURV		'\044'
#define		SHIFT		'\045'
#define		LINDEF		'\046'
#define		LIN		'\047'
#define		REPORT		'\050'
#define		UNLIN		'\051'
#define		CURVDAT2	'\052'
#define		LIN2		'\053'

#define		TR_RULEDEF	(1 << 0)	/* Ruler defined flag */
#define		TR_TIMESTR	(1 << 1)	/* Time string is defined */
#define		TR_RULEON	(1 << 2)	/* Ruler on flag */	
#define		TR_RULEDAT	(1 << 3)	/* Valid curve data */	
#define		TR_RULEMASK	(TR_RULEDEF | TR_RULEDAT | TR_RULEON) /* mask for valid ruler */

struct curve {
	byte	nr;		/* curve # */
	short	datapoints;	/* # datapoints in curve */
	short	maxheight;	/* curve maximal height */
	pix_d	xorigo;		/* origo coordinates of curve */
	pix_d	yorigo;
	col_t	bcol;
/* curve colours bit 15-14 in data selects color, colors MUST come in this order */
	col_t	col4;		/* bit 15-14 = 00 */
	col_t	col3;		/*             01 */
	col_t	col1;		/*             10 */
	col_t	col2;		/*             11 */
	byte	pixels;		/* # pixels in one point */
	byte	shift;		/* # shifts when output */
	byte	dir;		/* direction of curve */
	int	flag;		/* Flag register */
	struct {		/* data def */
		word	updatepos;	/* Current update position */
		word	nrdisp;		/* # data in dispstr */
	} data;
	struct {		/* linjal def */
		col_t	lbgcol;		/* line background colour */
		col_t	lfgcol;		/*      forground         */
		byte	mpx;		/* ASCII code for pos move */
		byte	mnx;		/* 		  neg      */
		pix_d	xd;		/* digital x position */
		pix_d	yd;		/*         y          */
		pix_d	linpos;		/* current lin pos */
		col_t	dbgcol;		/* digital colour */
		col_t	dfgcol;
		byte	nrdec;		/* # decimals */
		byte	fw;		/* field width */
		byte	xscl;		/* x scale value */
		byte	yscl;
		byte	stp;		/* step between digits */
		byte	gen;		/* generator used */
		short	slope;
		short	intcpt;		/* intercept */
		pix_d	xt;		/* time string position */
		pix_d	yt;
		pix_d	lt;		/* time string lenght */
	} lin;
};
