/* vg100defs.h */

/*
 * This file contains defines for the VG100 terminal emulator.
 */

/* 1986-02-17, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Character mask for VT100 and VT200 compatibility mode.
 */
#define		VT100MASK	0x7f
#define		VT200MASK	0xff

/*
 * Min and max character codes for the GL and GR sets of codes.
 */
#define		GLMIN		' '
#define		GLMAX		'~'
#define		GRMIN		0xa1
#define		GRMAX		0xfe

/*
 * Different control character codes.
 */
#define		C_NUL		'\0'		/* null */
#define		C_BELL		'\07'		/* bell */
#define		C_BS		'\10'		/* backspace */
#define		C_HT		'\11'		/* horizontal tab */
#define		C_LF		'\12'		/* linefeed */
#define		C_VT		'\13'		/* vertical tab ASCII code */
#define		C_FF		'\14'		/* form feed ASCII code */
#define		C_CR		'\15'		/* carriage return */
#define		C_DC1		'\21'		/* XON */
#define		C_DC3		'\23'		/* XOFF */
#define		C_CAN		'\30'
#define		C_SUB		'\32'
#define		C_ESC		'\33'		/* escape */
#define		C_DEL		'\177'		/* delete character */

#define		C_IND		0x84
#define		C_NEL		0x85
#define		C_HTS		0x88
#define		C_RI		0x8d
#define		C_SS3		0x8f
#define		C_DCS		0x90
#define		C_CSI		0x9b
#define		C_ST		0x9c

/*
 * Characters ending escape sequences starting with CSI 'ESC ['.
 */
#define		CUU	'A'		/* cursor up */
#define		CUD	'B'		/* cursor down */
#define		CUF	'C'		/* cursor forward */
#define		CUB	'D'		/* cursor backward */
#define		CNL	'E'		/* cursor next line */
#define		CPL	'F'		/* cursor preceding line */
#define		CHA	'G'		/* cursor horizontal absolute */
#define		CUP	'H'		/* cursor position */
#define		CHT	'I'		/* cursor horizontal tabulation */
#define		ED	'J'		/* erase in display */
#define		EL	'K'		/* erase in line */
#define		IL	'L'		/* insert line */
#define		DL	'M'		/* delete line */
#define		CPR	'R'		/* cursor position report */
#define		CTC	'W'		/* cursor tabulation control */
#define		ECH	'X'		/* erase character */
#define		CBT	'Z'		/* cursor backward tabulation */
#define		HPA	'`'		/* horizontal position absolute */
#define		HPR	'a'		/* horizontal position relative */
#define		DA	'c'		/* device attributes */
#define		VPA	'd'		/* vertical position absolute */
#define		VPR	'e'		/* vertical position relative */
#define		HVP	'f'		/* horizontal and vertical position */
#define		TBC	'g'		/* tabulation clear */
#define		SM	'h'		/* set mode */
#define		RM	'l'		/* reset mode */
#define		SGR	'm'		/* select graphic rendition */
#define		DSR	'n'		/* device status report */
#define		DECSCL	'p'		/* set compatibility mode */
#define		STBM	'r'		/* set top and bottom margin */
#define		DECUDK	'|'		/* user defined keys DCS */

/*
 * Characters ending private escape sequences (CSI 'ESC :' or 'ESC P :').
 */
#define		CIRCARC		'A'	/* draw circle or arc */
#define		WINCOL		'B'	/* set window colours */
#define		PAINTAREA	'F'	/* paint area */
#define		CHFGEN		'G'	/* change font generator */
#define		PTG		'H'	/* put text cursor at graphic cursor */
#define		INVARC		'I'	/* draw inverse arc */
#define		CLRALL		'J'	/* clear everything, home all cursors */
#define		SETCLIPP	'L'	/* set clipping area */
#define		MCNTRL		'M'	/* mouse control */
#define		GRORG		'O'	/* set graphic origin */
#define		MPR		'P'	/* mouse position report */
#define		DEFPATT		'R'	/* define pattern */
#define		CPR_PRIV	'R'	/* graphic cursor position report */
#define		PALETTE		'T'	/* modify palette */
#define		REPSFS		'W'	/* virtual screen size and current font report */
#define		HAIRCROSS	'X'	/* enable or disable haircross */
#define		REPHCROSS	'X'	/* report hair cross area */
#define		SETPAR		'Z'	/* set various parameters */
#define		DRAWARC		'a'	/* draw arc */
#define		CHRCOL		'b'	/* set character colours */
#define		FILLCIRC	'c'	/* fill circle */
#define		DRAWLINE	'd'	/* draw line */
#define		DRAWELLIP	'e'	/* draw ellipse */
#define		FILLAREA	'f'	/* fill area */
#define		SM_PRIV		'h'	/* private set mode */
#define		INVLINE		'i'	/* invert line */
#define		RM_PRIV		'l'	/* private reset mode */
#define		MOVGRPHCUR	'm'	/* move graphic cursor */
#define		DSR_PRIV	'n'	/* device status report */
#define		GOPMODE		'o'	/* graphic operation mode */
#define		DRAWPOINT	'p'	/* draw point */
#define		MOVAREA		'r'	/* move area */
#define		WPXD		'w'	/* write pixel data (DCS) */
#define		CRDMOD		'c'	/* coordinate mode (DCS) */

/*
 * Characters ending escape sequences with CSI 'ESC'.
 */
#define		SC	'7'	/* save cursor */
#define		RC	'8'	/* restore cursor */
#define		DECKPAM	'='	/* set keypad application mode */
#define		DECKPNM	'>'	/* set keypad numeric mode */
#define		IND	'D'	/* index */
#define		NEL	'E'	/* next line */
#define		HTS	'H'	/* horizontal tabulation set */
#define		RI	'M'	/* reverse index */
#define		ST	'\\'	/* string terminator */
#define		RIS	'c'	/* reset to initial state */

/*
 * Different modes.
 */
#define		KAM		2	/* keyboard action mode */
#define		SRM		12	/* send/receive mode */
#define		LNM		20	/* line feed newline mode */

#define		DECCKM		1	/* cursor key mode */
#define		DECOM		6	/* origin mode */
#define		DECAWM		7	/* auto wrap mode */
#define		DECARM		8	/* auto repeat mode */
#define		DECTCEM		25	/* visible/not visible cursor (VT220) */
#define		TWCTYP		33	/* cursor type (Twist) */
#define		TWCBLNK		34	/* blink/non-blink cursor (Twist) */
#define		TWCVIS		35	/* visible/not visible cursor (Twist) */

#define		PHASEMOD	2	/* phased pattern mode (private) */
#define		OSTRIKE		3	/* character overstrike mode (private) */
#define		GRCOLMOD	4	/* graphic overstrike mode (private) */
#define		PAINTMOD	5	/* paint mode (private) */
#define		EDGEMOD		6	/* paint edge colour mode (private) */
#define		ARCDIR		7	/* arc drawing direction (private) */
#define		MPVIS		8	/* mouse pointer visibility (private) */

/*
 * Different report requests.
 */
#define		R_RTS		5	/* request for terminal status */
#define		R_RCP		6	/* request for cursor position */

#define		R_RPS		15	/* request for printer status */
#define		R_RUS		25	/* request for UDK status */

/*
 * Constants indicating the state when decoding VG100 escape sequences.
 */
#define		VTE_NO		0	/* not an escape sequence */
#define		VTE_ESC		1	/* ESC received */
#define		VTE_CSI		2	/* CSI or ESC [ received */
#define		VTE_EP		3	/* DCS or ESC P received */
#define		VTE_CTL		4	/* control sequence (ESC [) */
#define		VTE_QCTL	5	/* control seq. with '?' modifier */
#define		VTE_PCTL	6	/* private control sequence (ESC :) */
#define		VTE_ICTL	7	/* control sequence with intermediate character */
#define		VTE_DCS		8	/* device control string (ESC P) */
#define		VTE_PDCS	9	/* private device control string (ESC P :) */
#define		VTE_SESC	10	/* escape sequence */
#define		VTE_SCS		11	/* select character set, ESC ( or ESC ) */

/*
 * Different device control strings.
 */
#define		DCS_NO		0		/* no device control string being processed */
#define		DCS_UDK		1		/* user defined keys */
#define		DCS_WPXD	2		/* write pixel data */
#define		DCS_CMOD	3		/* coordinate mode */

/*
 * Status flags in the VG100 status structure.
 */
#define		VT_ENDLIN	(1 << 0)	/* at end of line flag */
#define		VT_CURSAV	(1 << 1)	/* cursor saved */
#define		VT_MCHNG	(1 << 2)	/* mouse change has occured */
#define		VT_MBCHNG	(1 << 3)	/* mouse button change has occured */
#define		VT_MREP		(1 << 4)	/* report mouse change */
#define		VT_MBREP	(1 << 5)	/* report mouse button change */
#define		VT_KYBRD	(1 << 6)	/* keyboard echo (local echo) */
#define		VT_KYLOCK	(1 << 7)	/* user defined keys locked flag */
#define		VT_LOYR		(1 << 8)	/* low Y byte received (coordinate mode) */
#define		VT_HIXR		(1 << 9)	/* high X byte received (coordinate mode) */

/*
 * Terminal flags in the VT100 status structure (the first word).
 */
#define		TD_NL		(1 << 0)	/* linefeed newline mode */
#define		TD_WRAP		(1 << 1)	/* auto wrap mode */
#define		TD_ORIGIN	(1 << 2)	/* origin mode */
#define		TD_USCORE	(1 << 3)	/* underscore character attribute */
#define		TD_REVERSE	(1 << 4)	/* reverse character attribute */
#define		TD_BOLD		(1 << 5)	/* bold character attribute */
#define		TD_BLINK	(1 << 6)	/* blinking character attribute */
#define		TD_CUNDER	(1 << 7)	/* underline cursor */
#define		TD_PHASE	(1 << 8)	/* phased pattern mode */
#define		TD_OSTRIK	(1 << 9)	/* character overstrike mode */
#define		TD_EPAINT	(1 << 10)	/* extended paint mode */
#define		TD_EDGE		(1 << 11)	/* paint edge colour mode */
#define		TD_ADIR		(1 << 12)	/* arc (and circle) draw direction */

/*
 * Terminal flags in the VT100 status structure (the second word).
 */
#define		TD2_VT200	(1 << 0)	/* VT200 compatibility mode */
#define		TD2_8BIT	(1 << 1)	/* 8 bit controls */
#define		TD2_LOCK	(1 << 2)	/* keyboard locked */
#define		TD2_ECHO	(1 << 3)	/* local echo */
#define		TD2_CAPPL	(1 << 4)	/* cursor key application mode */
#define		TD2_KAPPL	(1 << 5)	/* keypad application mode */

/*
 * Different ways the pattern RAM can be set up.
 */
#define		PT_WHOLE	0	/* the whole pattern RAM */
#define		PT_FIRST	1	/* just the first word of pattern RAM */
#define		PT_SET		2	/* all bits set in pattern RAM */
#define		PT_NOT		3	/* not set up yet */

/*
 * Structure used to hold one of the default (initial) patterns for VG100
 * windows.
 */
struct	pattern {
	word	p_hmsk;		/* horizontal mask */
	word	p_vmsk;		/* vertical mask */
	char	p_shft;		/* shift */
	char	p_op;		/* operation */
};

/*
 * The following things are used when decoding the User Defined Keys device
 * control string.
 *
 * Constants indicating the state.
 */
#define		UDK_KEY		0	/* decoding key code */
#define		UDK_0HEX	1	/* the next char is the 1st hex digit in a pair */
#define		UDK_1HEX	2	/* the next char is the 2nd hex digit in a pair */

/*
 * Size constants.
 */
#define		UDKCNT		15	/* # of definable keys */
#define		MAXUDKLEN	256	/* max length of one key string */
#define		UDKBLK		256	/* key strings area allocation unit */

/*
 * Header structure used to keep track of what the programmable keys have been
 * defined as (MR_UDK). If no keys have been defined, no MR_UDK structure has
 * been allocated for the window.
 */
struct	ilpair {
	short	ilp_ind;	/* index to key string */
	short	ilp_len;	/* length of key string */
};

struct	udkhead {
	struct	ilpair	uh_pos[UDKCNT];	/* indices to and length's of strings */
	int		uh_use;		/* number of used chars to store the strings */
	int		uh_siz;		/* total allocated string area */
};

/*
 * The following things are used in coordinate mode (DCS).
 *
 * The different types of graphic operation when in coordinate mode.
 */
#define		CM_ILGL		(-1)		/* illegal, used when out of memory for polygon fill */
#define		CM_MIN		0		/* min valid value */
#define		CM_DOT		0		/* dot */
#define		CM_LINE		1		/* line */
#define		CM_PLIN		2		/* polyline */
#define		CM_PGON		3		/* polygon */
#define		CM_FILL		4		/* filled rectangles */
#define		CM_FPOL		5		/* filled polygon */
#define		CM_NFPOL	6		/* filled polygon excluding border */
#define		CM_MAX		6		/* max valid value */

/*
 * Character masks.
 */
#define		M2BITS		0x03		/* masks out 2 bits */
#define		M5BITS		0x1f		/* masks out 5 bits */

/*
 * Space for filled polygon data is allocated in blocks of this value.
 */
#define		FPOLYBLK	256
