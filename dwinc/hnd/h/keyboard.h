/* keyboard.h */

/*
 * This file contains definitions for the NOKIA VT220 compatible keyboard.
 */

/* 1986-11-19, Peter Andersson, Dataindustrier DIAB AB */

/*
 * The following is a list of codes sent from the keyboard:
 *
 *	MAIN KEYBOARD
 *
 *	The positions of the keys are given. The key at the upper left corner
 *	is key 1/1 (row/column) and the space bar is key 5/2. The CR key
 *	belongs to row 2.
 *
 *	Key Position		Depress Code		Release Code
 *
 *	1/1			42			-
 *	1/2			33			-
 *	1/3			34			-
 *	1/4			35			-
 *	1/5			36			-
 *	1/6			37			-
 *	1/7			38			-
 *	1/8			39			-
 *	1/9			40			-
 *	1/10			41			-
 *	1/11			32			-
 *	1/12			43			-
 *	1/13			30			-
 *	1/14			49			-
 *	2/1			50			-
 *	2/2			16			-
 *	2/3			22			-
 *	2/4			4			-
 *	2/5			17			-
 *	2/6			19			-
 *	2/7			24			-
 *	2/8			20			-
 *	2/9			8			-
 *	2/10			14			-
 *	2/11			15			-
 *	2/12			28			-
 *	2/13			29			-
 *	2/14			51			-
 *	3/1			52			53
 *	3/2			59			-
 *	3/3			0			-
 *	3/4			18			-
 *	3/5			3			-
 *	3/6			5			-
 *	3/7			6			-
 *	3/8			7			-
 *	3/9			9			-
 *	3/10			10			-
 *	3/11			11			-
 *	3/12			26			-
 *	3/13			27			-
 *	3/14			31			-
 *	4/1			56			57
 *	4/2			44			-
 *	4/3			25			-
 *	4/4			23			-
 *	4/5			2			-
 *	4/6			21			-
 *	4/7			1			-
 *	4/8			13			-
 *	4/9			12			-
 *	4/10			45			-
 *	4/11			46			-
 *	4/12			47			-
 *	4/13			56			57
 *	5/1			58			-
 *	5/2			48			-
 *
 *	NUMERIC KEYPAD
 *
 *	Key			Depress Code		Release Code
 *
 *	PF1			60			-
 *	PF2			61			-
 *	PF3			62			-
 *	PF4			63			-
 *	0			64			-
 *	1			65			-
 *	2			66			-
 *	3			67			-
 *	4			68			-
 *	5			69			-
 *	6			70			-
 *	7			71			-
 *	8			72			-
 *	9			73			-
 *	-			74			-
 *	,			75			-
 *	.			76			-
 *	Enter			77			-
 *
 *	EDITING KEYS
 *
 *	Key			Depress Code		Release Code
 *
 *	Cursor Up		100			-
 *	Cursor Down		101			-
 *	Cursor Left		102			-
 *	Cursor Right		103			-
 *	Find			105			-
 *	Insert Here		106			-
 *	Remove			107			-
 *	Select			108			-
 *	Prev Scrn		109			-
 *	Next Scrn		110			-
 *
 *	FUNTION KEYS
 *
 *	Key			Depress Code		Release Code
 *
 *	Hold Screen		80			-
 *	Print Screen		81			-
 *	Set-Up			82			-
 *	Data/Talk		83			-
 *	Break			84			-
 *	F6			85			-
 *	F7			86			-
 *	F8			87			-
 *	F9			88			-
 *	F10			89			-
 *	F11			90			-
 *	F12			91			-
 *	F13			92			-
 *	F14			93			-
 *	Help			94			-
 *	Do			95			-
 *	F17			96			-
 *	F18			97			-
 *	F19			98			-
 *	F20			99			-
 */



/*
 * Different keyboard types (nationalities).
 */
#define		KT_US		0	/* US ASCII */
#define		KT_SWE		1	/* Swedish ASCII */

/*
 * Special codes received from the keyboard.
 */
#define		KB_CTLP		52	/* control key pressed */
#define		KB_CTLR		53	/* control key released */
#define		KB_SHFTP	56	/* shift key pressed */
#define		KB_SHFTR	57	/* shift key released */

/*
 * Min and max codes in the different key groups.
 */
#define		KB_MINSTD	0x00	/* min standard key */
#define		KB_MAXSTD	0x7f	/* max standard key */
#define		KB_MINPAD	0x80	/* min keypad key */
#define		KB_MAXPAD	0x91	/* max keypad key */
#define		KB_MINPF	0x8e	/* min PF1 - PF4 key */
#define		KB_MAXPF	0x91	/* max PF1 - PF4 key */
#define		KB_MINCUR	0x92	/* min cursor control key */
#define		KB_MAXCUR	0x95	/* max cursor control key */
#define		KB_MINED	0x96	/* min edit key */
#define		KB_MAXED	0x9b	/* max edit key */
#define		KB_MINFN	0xa0	/* min function key */
#define		KB_MAXFN	0xef	/* max function key */
#define		KB_CAPLK	0xf0	/* CAPs lock key */

/*
 * The codes generated for the keypad keys. SHIFT and CTRL are of no
 * significance.
 */
#define		KB_PAD0		0x80
#define		KB_PAD1		0x81
#define		KB_PAD2		0x82
#define		KB_PAD3		0x83
#define		KB_PAD4		0x84
#define		KB_PAD5		0x85
#define		KB_PAD6		0x86
#define		KB_PAD7		0x87
#define		KB_PAD8		0x88
#define		KB_PAD9		0x89
#define		KB_PADDOT	0x8a		/* '.' key */
#define		KB_PADCMA	0x8b		/* ',' key */
#define		KB_PADMNS	0x8c		/* '-' key */
#define		KB_PADENT	0x8d		/* ENTER key */
#define		KB_PF1		0x8e
#define		KB_PF2		0x8f
#define		KB_PF3		0x90
#define		KB_PF4		0x91

/*
 * The codes generated for the cursor control keys. SHIFT and CTRL are of no
 * significance.
 */
#define		KB_CURU		0x92		/* cursor up */
#define		KB_CURD		0x93		/* cursor down */
#define		KB_CURR		0x94		/* cursor right */
#define		KB_CURL		0x95		/* cursor left */

/*
 * The codes generated for the edit keys. SHIFT and CTRL are of no
 * significance.
 */
#define		KB_EDFND	0x96		/* Find key */
#define		KB_EDINS	0x97		/* Insert Here key */
#define		KB_EDRM		0x98		/* Remove key */
#define		KB_EDSEL	0x99		/* Select key */
#define		KB_EDPRV	0x9a		/* Prev Scrn key */
#define		KB_EDNXT	0x9b		/* Next Scrn key */


/*
 * The codes generated for the function keys. SHIFT and CTRL is indicated by
 * the two least significant bits.
 */
#define		KB_F1		0xa0
#define		KB_F2		0xa4
#define		KB_F3		0xa8
#define		KB_F4		0xac
#define		KB_F5		0xb0
#define		KB_F6		0xb4
#define		KB_F7		0xb8
#define		KB_F8		0xbc
#define		KB_F9		0xc0
#define		KB_F10		0xc4
#define		KB_F11		0xc8
#define		KB_F12		0xcc
#define		KB_F13		0xd0
#define		KB_F14		0xd4
#define		KB_F15		0xd8
#define		KB_F16		0xdc
#define		KB_F17		0xe0
#define		KB_F18		0xe4
#define		KB_F19		0xe8
#define		KB_F20		0xec

#define		KB_FSHFT	(1 << 0)	/* SHIFT key pressed */
#define		KB_FCTRL	(1 << 1)	/* CTRL key pressed */

/*
 * Bits in the 8-bits command sent to the keyboard.
 */
#define		KC_HOLD		(1 << 0)	/* Hold Screen LED (1 = on) */
#define		KC_CAPLK	(1 << 1)	/* Lock LED (1 = on) */
#define		KC_COMP		(1 << 2)	/* Compose LED (1 = on) */
#define		KC_AUTO		(1 << 3)	/* auto-repeat (1 = on) */
#define		KC_WAIT		(1 << 4)	/* Wait LED (1 = on) */
#define		KC_REMOT	(1 << 5)	/* remote keyclick */
#define		KC_CLICK	(1 << 6)	/* local keyclick (1 = on) */
#define		KC_BELL		(1 << 7)	/* bell */
