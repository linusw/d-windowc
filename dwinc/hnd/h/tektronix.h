/* tektronix.h */

/*
 * This file contains constants used by the Tektronix 4105 emulation.
 */

/* 1986-06-03, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Different terminal modes.
 */
#define		TKM_TEK		0	/* TEK mode */
#define		TKM_ANSI	1	/* ANSI mode */
#define		TKM_EDIT	2	/* EDIT mode */
#define		TKM_VT52	3	/* VT52 mode */

/*
 * Various constants.
 */
#define		TWOBITS		0x03	/* to mask out two bits */
#define		FOURBITS	0x0f	/* to mask out four bits */
#define		FIVEBITS	0x1f	/* to mask out five bits */
#define		SIXBITS		0x3f	/* to mask out six bits */
#define		LOCBITS		(FIVEBITS << 2)
#define		HICBITS		(FIVEBITS << 7)
#define		XTRABITS	TWOBITS

/*
 * Various constants used when sending some particular reports.
 */
#define		TEK_AMEM	16947		/* available memory */
#define		TEK_LCB		16947		/* largest contiguous block */
#define		TEK_MOD		4105		/* model number */
#define		TEK_VER		0		/* version number */

/*
 * The code used to indicate that no character has been written in this
 * position in the dialog area.
 */
#define		DL_BG		0

/*
 * Attributes for the characters in the dialog area.
 */
#define		DL_USCORE	(1 << 0)	/* this character shall be underscored */

/*
 * The maximum allowed macro nesting depth. The 4105 guarantees a maximum
 * depth of 5.
 */
#define		MAXNDPTH	10

/*
 * The array used to save the panel boundary points is incremented by this
 * amount each time the array overflows.
 */
#define		PANELBLK	256

/*
 * Mask used to extract the Graphic Area bit planes.
 */
#define		GAMASK		0x0f

/*
 * Mask used to extract the Dialog Area bitplanes.
 */
#define		DAMASK		0xf0

/*
 * Flags saying if a particular key has a macro defined for it.
 */
#define		KM_MACRO	(1 << 0)	/* volatile macro */
#define		KM_NMACRO	(1 << 1)	/* non-volatile macro */

/*
 * Constants used to keep track of the graphic state of a window in order to
 * minimize overhead.
 */
#define		TG_BPALL	0	/* all bitplanes chosen */
#define		TG_BPGA		1	/* the graphic area bitplanes chosen */
#define		TG_BPDA		2	/* the Dialog Area bitplanes chosen */

#define		TG_LINE		0	/* window set up for line drawing */
#define		TG_MARK		1	/* window set up for marker drawing */
#define		TG_NOTSU	2	/* window not set up for any of the above */

/*
 * Macro used to construct the x coordinate given the High X, the Low X, and
 * the Extra characters.
 */
#define	TEKXCRD(hix, lox, xtra)	((((hix) & FIVEBITS) << 7) | (((lox) & FIVEBITS) << 2) | \
				((xtra) & TWOBITS))

/*
 * Macro used to construct the y coordinate given the High Y, the Low Y, and
 * the Extra characters.
 */
#define	TEKYCRD(hiy, loy, xtra)	((((hiy) & FIVEBITS) << 7) | (((loy) & FIVEBITS) << 2) | \
				(((xtra) & (TWOBITS << 2)) >> 2))

/*
 * Macro used to convert a Dialog Area color index to an appropriate value to
 * use by the WDI.
 */
#define	DIALGC(col)	(((col) + 1) << 4)

/*
 * This macro returns a true value if the hardware can support the Dialog
 * Area.
 */
#define	CKDIALG()	(G_cf.cf_colrs == 256)

/*
 * Control codes.
 */
#define		CC_NUL		'\0'
#define		CC_EOT		'\4'
#define		CC_ENQ		'\5'
#define		CC_BEL		'\7'
#define		CC_BS		'\10'
#define		CC_HT		'\11'
#define		CC_LF		'\12'
#define		CC_VT		'\13'
#define		CC_FF		'\14'
#define		CC_CR		'\15'
#define		CC_SO		'\16'
#define		CC_SI		'\17'
#define		CC_DL		'\20'
#define		CC_D1		'\21'		/* XON */
#define		CC_D3		'\23'		/* XOFF */
#define		CC_ETB		'\27'
#define		CC_CAN		'\30'
#define		CC_SUB		'\32'
#define		CC_ESC		'\33'
#define		CC_FS		'\34'
#define		CC_GS		'\35'
#define		CC_RS		'\36'
#define		CC_US		'\37'
#define		CC_RUB		'\177'

/*
 * Characters ending ANSI control sequences.
 */
#define		ICH		'@'
#define		CUU		'A'
#define		CUD		'B'
#define		CUF		'C'
#define		CUB		'D'
#define		CUP		'H'
#define		CHT		'I'
#define		ED		'J'
#define		EL		'K'
#define		IL		'L'
#define		DL		'M'
#define		DCH		'P'
#define		SU		'S'
#define		SD		'T'
#define		ECH		'X'
#define		CBT		'Z'
#define		DA		'c'
#define		HVP		'f'
#define		TBC		'g'
#define		SM		'h'
#define		RM		'l'
#define		SGR		'm'
#define		DSR		'n'
#define		TEKSTBM		'r'

#define		SL		'@'
#define		SR		'A'

/*
 * Characters ending 2-character ANSI escape sequences.
 */
#define		TEKSC		'7'
#define		TEKRC		'8'
#define		TEKKPAM		'='
#define		TEKKPNM		'>'
#define		NEL		'E'
#define		IND		'D'
#define		RI		'M'
#define		HTS		'H'
#define		TEKID		'Z'
#define		DMI		'`'
#define		EMI		'b'
#define		RIS		'c'

/*
 * Flags used to keep track of the state of the emulator.
 */
#define		TS_CRNXT	(1 << 0)	/* add a CR character */
#define		TS_LFNXT	(1 << 1)	/* add an LF character */
#define		TS_ESCM		(1 << 2)	/* escape mode */
#define		TS_GINM		(1 << 3)	/* 4010 GIN mode */
#define		TS_VECTM	(1 << 4)	/* vector mode */
#define		TS_MARKM	(1 << 5)	/* marker mode */
#define		TS_BYPM		(1 << 6)	/* bypass mode */
#define		TS_LOYR		(1 << 7)	/* low Y coordinate received */
#define		TS_HIXR		(1 << 8)	/* high X coordinate received */
#define		TS_LSKIP	(1 << 9)	/* skip drawing next line */
#define		TS_2ESCM	(1 << 10)	/* ESC seq. starting with ESC and 2 letters */
#define		TS_ELIN		(1 << 11)	/* beyond end of line flag */
#define		TS_KYEXE	(1 << 12)	/* expand macro locally */
#define		TS_PANEL	(1 << 13)	/* a panel is being defined */
#define		TS_PBDSP	(1 << 14)	/* display lines when defining panel */
#define		TS_LOCAL	(1 << 15)	/* characters are displayed locally in the terminal */

/*
 * Flags indicating the status of flags setable through escape sequences.
 */
#define		TK_CRLF		(1 << 0)	/* CR implies CRLF */
#define		TK_LFCR		(1 << 1)	/* LF implies LFCR */
#define		TK_DELIGN	(1 << 2)	/* ignore DELetes */
#define		TK_KYEXP	(1 << 3)	/* key expansion */
#define		TK_KYLOCK	(1 << 4)	/* keyboard lock */
#define		TK_PRMPT	(1 << 5)	/* prompt mode */
#define		TK_ECHO		(1 << 6)	/* echo mode */
#define		TK_OSTRIK	(1 << 7)	/* overstrike mode */
#define		TK_LOSTRK	(1 << 8)	/* line overstrike mode */
#define		TK_DIALG	(1 << 9)	/* dialog area enabled flag */
#define		TK_DVIS		(1 << 10)	/* dialog area visible flag */
#define		TK_DAWM		(1 << 11)	/* dialog area overstrike mode */
#define		TK_KAPPL	(1 << 12)	/* keypad application mode */

/*
 * The following flags are not used. They are however saved so we can issue a
 * correct Terminal Settings Report.
 * The flags are held in the 'tk_uflg' member of the tektrnx structure.
 */
#define		TU_DIM		(1 << 0)	/* automatic dim feature enabled */
#define		TU_SNOOP	(1 << 1)	/* snoopy mode */
#define		TU_SCPSZ	(1 << 2)	/* small copy size */

/*
 * Limiting character codes when deciding which part of a coordinate that have
 * been received in GRAPH mode.
 */
#define		LOWYLIM		'`'
#define		LOWXLIM		'@'
#define		GSLIM		' '

/*
 * The terminal status byte.
 */
#define		TR_TSTAT	0x31		/* always set bits */
#define		TR_MARK		0x00		/* marker mode */
#define		TR_ALPHA	0x02		/* alpha mode */
#define		TR_VECT		0x04		/* vector mode */

/*
 * States when decoding ANSI escape sequences.
 */
#define		TKE_NO		0	/* not decoding escape sequence */
#define		TKE_ESC		1	/* ESC received */
#define		TKE_CSI		2	/* ESC [ received */
#define		TKE_0SCS	3	/* ESC ( received */
#define		TKE_1SCS	4	/* ESC ) received */
#define		TKE_NUM		5	/* ESC # received */
#define		TKE_PROC	6	/* ESC % received */
#define		TKE_SESC	7	/* escape sequence without parameters */
#define		TKE_CTL		8	/* control sequence */
#define		TKE_QCTL	9	/* control sequence with '?' modifier */
#define		TKE_LCTL	10	/* control sequence with '<' modifier */
#define		TKE_ECTL	11	/* control sequence with '=' modifier */
#define		TKE_GCTL	12	/* control sequence with '>' modifier */
#define		TKE_ICTL	13	/* control sequence with intermediate character */
#define		TKE_SCOD	14	/* select code escape sequence */
#define		TKE_REP		15	/* report syntax mode escape sequence */
