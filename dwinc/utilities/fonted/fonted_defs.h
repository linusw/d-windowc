/* fonted_defs.h */

/*
 * This file contains constant definitions for the "fonted" font editor.
 */

/* 1986-10-28, Peter Andersson, Dataindustrier DIAB AB */



/*
 * The default name of the font editor.
 */
#define		FEDNAME		"fonted"

/*
 * The work area is dumped to this file if a hangup signal is received or we
 * fail to read the standard input.
 */
#define		HUPFILE		"fonted.hup"

/*
 * Mnemonic constants.
 */
#define		NO		0
#define		YES		1
#define		CLEAR		0
#define		SET		1
#define		STDIN		0	/* standard input */
#define		STDOUT		1	/* standard output */
#define		STDERR		2	/* standard error output */
#define		BYTEBITS	8	/* number of bits per byte */
#define		WORDBITS	(BYTEBITS * sizeof(word))

/*
 * Character constants.
 */
#define		ESC		'\033'
#define		DEL		'\177'
#define		MOUSREP		'P'		/* mouse report */

/*
 * Function error codes.
 */
#define		OK		0	/* Ok */
#define		NOSYMB		1	/* no such symbol */
#define		NOMEM		2	/* no memory left */

/*
 * Special symbol codes.
 */
#define		MINCODE		0		/* min allowed symbol code */
#define		MAXCODE		255		/* max allowed symbol code */
#define		NOTSYM		(MINCODE - 1)	/* not a symbol code */
#define		EDITSYM		(MAXCODE + 1)	/* code of symbol being edited */
#define		SAVESYM		(MAXCODE + 2)	/* used to save edit area */

/*
 * Codes received from the different icons.
 */
#define		MINICCOD	0x80	/* min icon code */
#define		LOADREF		0x80	/* load file to reference area */
#define		SAVFONT		0x81	/* save font to file */
#define		REFTOWRK	0x82	/* copy reference area to work area */
#define		RCTOWRK		0x83	/* copy 1 char from ref. area to work */
#define		EDTOWRK		0x84	/* edit area to work area */
#define		WRKTOED		0x85	/* work area to edit area */
#define		MVLEFT		0x86	/* move symbol to the left */
#define		MVRIGHT		0x87	/* move symbol to the right */
#define		MVDOWN		0x88	/* move symbol down */
#define		MVUP		0x89	/* move symbol up */
#define		MVLD		0x8a	/* move symbol left/down */
#define		MVLU		0x8b	/* move symbol left/up */
#define		MVRD		0x8c	/* move symbol right/down */
#define		MVRU		0x8d	/* move symbol right/up */
#define		CCWROT		0x8e	/* rotate counter-clockwise */
#define		CWROT		0x8f	/* rotate clockwise */
#define		ZOOM		0x90	/* zoom symbol */
#define		SETZOOM		0x91	/* set zoom factors */
#define		CRANGE		0x92	/* set code range */
#define		BASELINE	0x93	/* set baseline */
#define		MATRIXSZ	0x94	/* set matrix size */
#define		ETOWCOD		0x95	/* set edit-to-work area code */
#define		WTOECOD		0x96	/* set work-to-edit area code */
#define		RTOWCOD		0x97	/* set reference-to-work area code */
#define		DISPLAY		0x98	/* display symbols in work area */
#define		REPEAT		0x99	/* repeat next command for the whole range */
#define		QUIT		0x9a	/* quit */
#define		MAXICCOD	0x9a	/* max icon code */
#define		NOTCMD		(MAXICCOD + 1)	/* not a command */

/*
 * This macro is used to check if it is a valid command.
 */
#define	VALIDCMD(c)	((c) >= MINICCOD && (c) <= MAXICCOD)

/*
 * Different MMR lists.
 */
#define		MR_SYMB		0	/* symbol bitmaps */
#define		MR_REF		1	/* reference area */
#define		MR_TEMP		2	/* temporary area */
#define		MR_COUNT	3	/* number of MMR lists */

/*
 * Size constants.
 */
#define		OUTBSZ		(16 * 1024)	/* size of output buffer */
#define		FNBUFSZ		128		/* file name input buffer size */

/*
 * The protection modes of the created font files.
 */
#define		PROTMOD		0644

/*
 * The maximal number of display processes that can be running concurrently.
 */
#define		MAXPIDS		MAXWINS

/*
 * The nice() value used when lowering the priority for the font display
 * processes.
 */
#define		NICEVAL		4

/*
 * Maximal allowed zoom factor.
 */
#define		MAXZOOM		25

/*
 * Bits indicating that a mouse button is pressed.
 */
#define		MB_LEFT		BITPOS(0)	/* left mouse button */
#define		MB_MID		BITPOS(1)	/* middle mouse button */

/*
 * These constants defines how icon positions and sizes shall be interpreted.
 */
#define		PLDMENU		0	/* pixels relative lower left corner of menu area */
#define		TRUPARA		1	/* text boxes relative upper left of parameter area */
#define		PLDPICT		2	/* pixels relative lower left of "picture menu" */
#define		DSPPOS		3	/* use display icon position and size */
#define		REPPOS		4	/* use repeat icon position and size */

/*
 * Pixel size constants.
 */
#define		MARG		2	/* margin width */
#define		RASTWIDTH	9	/* distance between lines in font edit raster */
#define		MENUWIDTH	256	/* width of menu area */
#define		MENUHEIGHT	256	/* min. height of menu area */

/*
 * The character row number relative the upper side of the menu area (i.e.
 * below the input and message area) for the display of the current value of
 * the parameters. The first row is number 1.
 */
#define		YPARAM		2

/*
 * The length of the strings in the parameter display area (excluding the
 * parameters.
 */
#define		PARTXTLEN	16

/*
 * The length of the longest string in the parameter display area (including
 * the parameters).
 */
#define		MAXPARLEN	(PARTXTLEN + 7)

/*
 * The lower left corner relative the lower left corner of the menu area for
 * the rotate and zoom icons.
 */
#define		XRZICON		20
#define		YRZICON		4

/*
 * The size of one of the rotate and zoom icons (not including the surrounding
 * lines.
 */
#define		XRZICSZ		15
#define		YRZICSZ		15

/*
 * The number of pixels from the move icon surrounding lines to the picture in
 * the icon.
 */
#define		RZMARG		4

/*
 * The lower left corner relative the lower left corner of the menu area for
 * the symbol move icons.
 */
#define		XMVICON		XRZICON
#define		YMVICON		(YRZICON + (YRZICSZ + 2) + 4)

/*
 * The size of one symbol move icon (not including the surrounding lines).
 */
#define		XMVICSZ		XRZICSZ
#define		YMVICSZ		YRZICSZ

/*
 * The number of pixels from the move icon surrounding lines to the picture in
 * the icon.
 */
#define		MVMARG		RZMARG

/*
 * The upper left corner relative the upper left corner of the part of the
 * menu area which is below the input and message area for the area used to
 * display the symbol currently being edited in its real size.
 */
#define		XDSPSYM		MARG
#define		YDSPSYM		MARG

/*
 * Constants regarding the "Picture menu".
 */
#define		XPICTSZ		220	/* width of the "picture menu" */
#define		YPICT		80	/* the y origin of the "picture menu" */

/*
 * Distance from a box to an arrow.
 */
#define		ARRWMARG	2

/*
 * Half the width of the thin and thick arrows in the "picture menu".
 */
#define		THINARRW	5
#define		THICKARRW	7

/*
 * The width and height of the arrow part of the thick arrow.
 */
#define		BARRW		12

/*
 * The width and height of the arrow part of the thin arrow.
 */
#define		SARRW		8

/*
 * The center of the edit-to-work area code display.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XETOWCOD	27
#define		YETOWCOD	85

/*
 * The center of the work-to-edit area code display.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XWTOECOD	87
#define		YWTOECOD	15

/*
 * The center of the reference-to-work area code display.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XRTOWCOD	147
#define		YRTOWCOD	15

/*
 * Position and size of the edit-to-work area code icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XETOWPOS	11
#define		YETOWPOS	76
#define		XETOWSZ		34
#define		YETOWSZ		19

/*
 * Position and size of the work-to-edit area code icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XWTOEPOS	71
#define		YWTOEPOS	6
#define		XWTOESZ		34
#define		YWTOESZ		19

/*
 * Position and size of the reference-to-work area code icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XRTOWPOS	131
#define		YRTOWPOS	6
#define		XRTOWSZ		34
#define		YRTOWSZ		19

/*
 * Position and size of the edit-to-work area arrow icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XAETOWPOS	45
#define		YAETOWPOS	(85 - THINARRW + 1)
#define		XAETOWSZ	(70 - ARRWMARG - SARRW - XAETOWPOS + 1)
#define		YAETOWSZ	(2 * THINARRW - 1)

/*
 * Position and size of the work-to-edit area arrow icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XAWTOEPOS	(45 + ARRWMARG + SARRW)
#define		YAWTOEPOS	(15 - THINARRW + 1)
#define		XAWTOESZ	(70 - XAWTOEPOS + 1)
#define		YAWTOESZ	(2 * THINARRW - 1)

/*
 * Position and size of the reference-to-work area arrow icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XARTOWPOS	(105 + ARRWMARG + SARRW)
#define		YARTOWPOS	(15 - THINARRW + 1)
#define		XARTOWSZ	(130 - XARTOWPOS + 1)
#define		YARTOWSZ	(2 * THINARRW - 1)

/*
 * Position and size of the all-reference-to-work area arrow icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XAATOWPOS	(105 + ARRWMARG + BARRW)
#define		YAATOWPOS	(52 - THICKARRW + 1)
#define		XAATOWSZ	(130 - XAATOWPOS + 1)
#define		YAATOWSZ	(2 * THICKARRW - 1)

/*
 * Position and size of the disk-to-reference area arrow icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XADTORPOS	(165 + ARRWMARG + BARRW)
#define		YADTORPOS	(52 - THICKARRW + 1)
#define		XADTORSZ	(190 - XADTORPOS + 1)
#define		YADTORSZ	(2 * THICKARRW - 1)

/*
 * Position and size of the work-to-disk area arrow icon.
 * The position is relative the lower left corner of the "picture menu".
 */
#define		XAWTODPOS	105
#define		YAWTODPOS	(86 - THICKARRW + 1)
#define		XAWTODSZ	(190 - ARRWMARG - BARRW - XAWTODPOS + 1)
#define		YAWTODSZ	(2 * THICKARRW - 1)

/*
 * The number of character rows at the top of the window belonging to the
 * menu area.
 */
#define		FREEROWS	4

/*
 * The row number for the input line. The first row is 1.
 */
#define		YINPUT		1

/*
 * The row number for the message line. The first row is 1.
 */
#define		YMSG		3
