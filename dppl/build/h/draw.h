/* draw.h */

/*
 * This file contains constants used when drawing.
 */

/* 1986-04-22, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Character constants.
 */
#define		ESC		'\033'
#define		DEL		127

/*
 * Characters ending ANSI escape sequences.
 */
#define		EA_SETMOD	'h'
#define		EA_RESMOD	'l'

/*
 * Characters ending private escape sequences.
 */
#define		EP_CLRALL	'J'
#define		EP_MOVE		'm'
#define		EP_FILL		'f'
#define		EP_LINE		'd'
#define		EP_ILINE	'i'
#define		EP_DOT		'p'
#define		EP_ELLIP	'e'
#define		EP_PAINT	'F'
#define		EP_CLIP		'L'
#define		EP_MVCUR	'H'
#define		EP_CHRCOL	'b'
#define		EP_SETMOD	'h'
#define		EP_GOPMOD	'o'
#define		EP_MREP		'P'
#define		EP_MSTAT	'M'
#define		EP_WDAT		'W'

/*
 * Escape sequences.
 */
#define		AMPOSSTR	"\033:2n"
#define		AMPOSLEN	4
#define		WMPOSSTR	"\033:7M"
#define		WMPOSLEN	4
#define		WMBUTSTR	"\033:8M"
#define		WMBUTLEN	4
#define		WDATSTR		"\033:3n"
#define		WDATLEN		4
#define		OFFCURSTR	"\033[?35h"
#define		OFFCURLEN	6

/*
 * The status of the mouse button.
 */
#define		PRESSED		1	/* mouse button is depressed */

/*
 * Function used by the following macros to convert an integer to ASCII.
 */
#define	EITOA(val,bp)	eitoa((val), (bp))

/*
 * Macro to construct an escape sequence which initializes the screen.
 */
#define	SCRINIT(bp)	{ *bp = ESC; \
			  *(bp + 1) = ':'; \
			  *(bp + 2) = EP_CLRALL; \
			  *(bp + 3) = ESC; \
			  *(bp + 4) = '['; \
			  *(bp + 5) = '?'; \
			  *(bp + 6) = '3'; \
			  *(bp + 7) = '5'; \
			  *(bp + 8) = EA_SETMOD; \
			  *(bp + 9) = ESC; \
			  *(bp + 10) = ':'; \
			  *(bp + 11) = '2'; \
			  *(bp + 13) = EP_SETMOD; \
			  bp += 14; }

/*
 * Macro used to construct an escape sequence which set the clipping area.
 */
#define	LIMIT(x,y,xs,ys,bp)	{ char *eitoa(); \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y), bp + 1); \
				  *bp = ';'; \
				  bp = EITOA((xs), bp + 1); \
				  *bp = ';'; \
				  bp = EITOA((ys), bp + 1); \
				  *bp++ = EP_CLIP; }

/*
 * Macro used to construct an escape sequence which requests the mouse position
 * to be reported as soon as a change occurs.
 */
#define	WMPOS(bp)	{ *bp = ESC; \
			  *(bp + 1) = ':'; \
			  *(bp + 2) = '7'; \
			  *(bp + 3) = EP_MSTAT; \
			  bp += 4; }

/*
 * Macro used to construct an escape sequence which moves the graphic cursor.
 */
#define	MOVE(x,y,bp)	{ char	*eitoa(); \
			  *bp = ESC; \
			  *(bp + 1) = ':'; \
			  bp = EITOA((x), bp + 2); \
			  *bp = ';'; \
			  bp = EITOA((y), bp + 1); \
			  *bp++ = EP_MOVE; }

/*
 * Macro used to construct an escape sequence which changes to the specified
 * character font.
 */
#define	SELFONT(fn,bp)	{ *bp = ESC; \
			  *(bp + 1) = '('; \
			  *(bp + 2) = fn + 'A'; \
			  bp += 3; }

/*
 * Macro used to construct an escape sequence which moves the lower left corner
 * of the symbol cursor to the specifed graphic coordinate.
 */
#define	MVCUR(x,y,bp)	{ MOVE(x, y, bp); \
			  *bp = ESC; \
			  *(bp + 1) = ':'; \
			  *(bp + 2) = '1'; \
			  *(bp + 3) = EP_MVCUR; \
			  bp += 4; }

/*
 * Macro used to construct an escape sequence which sets the character back-
 * ground and foreground colours as desired.
 */
#define	FONTCOL(bcol,fcol,bp)	{ char *eitoa(); \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((bcol), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((fcol), bp + 1); \
				  *bp++ = EP_CHRCOL; }

/*
 * Macro used to construct an escape sequence which enables the character
 * cursor.
 */
#define	ONCUR(bp)	{ *bp = ESC; \
			  *(bp + 1) = '['; \
			  *(bp + 2) = '?'; \
			  *(bp + 3) = '3'; \
			  *(bp + 4) = '5'; \
			  *(bp + 5) = EA_RESMOD; \
			  bp += 6; }

/*
 * Macro used to construct an escape sequence which draws a dot with the
 * specified colour.
 */
#define	DOT(x,y,col,bp)	{ char *eitoa(); \
			  *bp = ESC; \
			  *(bp + 1) = ':'; \
			  bp = EITOA((x), bp + 2); \
			  *bp = ';'; \
			  bp = EITOA((y), bp + 1); \
			  *bp = ';'; \
			  *(bp + 1) = ';'; \
			  bp = EITOA((col), bp + 2); \
			  *bp++ = EP_DOT; }

/*
 * Macro used to construct an escape sequence which draws a line with the
 * specified colour.
 */
#define	LINE(x1,y1,x2,y2,col,bp)	{ char *eitoa(); \
					  MOVE((x1), (y1), bp); \
					  *bp = ESC; \
					  *(bp + 1) = ':'; \
					  bp = EITOA((x2), bp + 2); \
					  *bp = ';'; \
					  bp = EITOA((y2), bp + 1); \
					  *bp = ';'; \
					  *(bp + 1) = ';'; \
					  bp = EITOA((col), bp + 2); \
					  *bp++ = EP_LINE; }

/*
 * Macro used to construct an escape sequence which draws an inverted line.
 */
#define	INVLINE(x1,y1,x2,y2,bp)	{ char *eitoa(); \
				  MOVE((x1), (y1), bp); \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x2), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y2), bp + 1); \
				  *bp++ = EP_ILINE; }

/*
 * Macro used to construct an escape sequence which draws a box consisting
 * of four lines.
 */
#define	BOX(x1,y1,x2,y2,col,bp)	{ char *eitoa(); \
				  MOVE((x1), (y1), bp); \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x2), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y1), bp + 1); \
				  *bp = ';'; \
				  *(bp + 1) = ';'; \
				  bp = EITOA((col), bp + 2); \
				  *bp++ = EP_LINE; \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x2), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y2), bp + 1); \
				  *bp = ';'; \
				  *(bp + 1) = ';'; \
				  bp = EITOA((col), bp + 2); \
				  *bp++ = EP_LINE; \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x1), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y2), bp + 1); \
				  *bp = ';'; \
				  *(bp + 1) = ';'; \
				  bp = EITOA((col), bp + 2); \
				  *bp++ = EP_LINE; \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x1), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y1), bp + 1); \
				  *bp = ';'; \
				  *(bp + 1) = ';'; \
				  bp = EITOA((col), bp + 2); \
				  *bp++ = EP_LINE; }

/*
 * Macro to construct an escape sequence which draws a filled rectangle with
 * the specified colour.
 */
#define	FRECT(x1,y1,x2,y2,col,bp)	{ char	*eitoa(); \
					  MOVE((x1), (y1), bp); \
					  *bp = ESC; \
					  *(bp + 1) = ':'; \
					  bp = EITOA((x2), bp + 2); \
					  *bp = ';'; \
					  bp = EITOA((y2), bp + 1); \
					  *bp = ';'; \
					  *(bp + 1) = ';'; \
					  bp = EITOA((col), bp + 2); \
					  *bp++ = EP_FILL; }

/*
 * Macro to construct an escape sequence which draws a rastered filled
 * rectangle with the specified colour.
 */
#define	RASTRECT(x1,y1,x2,y2,col,bp)	{ char	*eitoa(); \
					  MOVE((x1), (y1), bp); \
					  *bp = ESC; \
					  *(bp + 1) = ':'; \
					  bp = EITOA((x2), bp + 2); \
					  *bp = ';'; \
					  bp = EITOA((y2), bp + 1); \
					  *bp = ';'; \
					  *(bp + 1) = '1'; \
					  *(bp + 2) = ';'; \
					  bp = EITOA((col), bp + 3); \
					  *bp++ = EP_FILL; }

/*
 * Macro used to construct an escape sequence which draws an ellipse with the
 * specified colour.
 */
#define	ELLIPS(xc,yc,xr,yr,col,bp)	{ char *eitoa(); \
					  MOVE((xc), (yc), bp); \
					  *bp = ESC; \
					  *(bp + 1) = ':'; \
					  bp = EITOA((xr), bp + 2); \
					  *bp = ';'; \
					  bp = EITOA((yr), bp + 1); \
					  *bp = ';'; \
					  *(bp + 1) = ';'; \
					  bp = EITOA((col), bp + 2); \
					  *bp++ = EP_ELLIP; }

/*
 * Macro used to construct an escape sequence which draws an ellipse by
 * inverting the corresponding pixels.
 */
#define	INVELLIP(xc,yc,xr,yr,bp)	{ char *eitoa(); \
					  MOVE((xc), (yc), bp); \
					  *bp = ESC; \
					  *(bp + 1) = ':'; \
					  *(bp + 2) = '3'; \
					  *(bp + 3) = EP_GOPMOD; \
					  *(bp + 4) = ESC; \
					  *(bp + 5) = ':'; \
					  bp = EITOA((xr), bp + 6); \
					  *bp = ';'; \
					  bp = EITOA((yr), bp + 1); \
					  *bp = ';'; \
					  *(bp + 1) = ';'; \
					  *(bp + 2) = '2'; \
					  *(bp + 3) = '5'; \
					  *(bp + 4) = '5'; \
					  *(bp + 5) = EP_ELLIP; \
					  *(bp + 6) = ESC; \
					  *(bp + 7) = ':'; \
					  *(bp + 8) = EP_GOPMOD; \
					  bp += 9; }

/*
 * Macro used to construct an escape sequence which paints an area starting
 * at the specified position.
 */
#define	PAINT(x,y,col,bp)	{ char *eitoa(); \
				  *bp = ESC; \
				  *(bp + 1) = ':'; \
				  bp = EITOA((x), bp + 2); \
				  *bp = ';'; \
				  bp = EITOA((y), bp + 1); \
				  *bp = ';'; \
				  *(bp + 1) = ';'; \
				  bp = EITOA((col), bp + 2); \
				  *bp++ = EP_PAINT; }
