/* globals.h */

/*
 * This file contains global variables for the Interactive Picture Building
 * program.
 */

/* 1986-04-17, Peter Andersson, Dataindustrier DIAB AB */


#ifdef MAIN
#define COMMON /* */
#else  NOT MAIN
#define COMMON extern
#endif MAIN


/*
 * The name of this program.
 */
COMMON	char	*Progname;

/*
 * Flag used to check if floating point errors or time-out when interpreting
 * the Picture Object Code.
 */
COMMON	int	Intperr;

/*
 * Sizes of the different parts of the object code.
 */
COMMON	int	Pcodsz;		/* size of pseudo code */
COMMON	int	Stblsz;		/* size of symbol table */
COMMON	int	Constsz;	/* size of constant table */
COMMON	int	Strsz;		/* size of string table */

/*
 * Sizes of different work areas needed when interpreting the code.
 */
COMMON	int	Lvarsz;		/* size of local variables area */
COMMON	int	Astksz;		/* size of arithmetic stack */
COMMON	int	Lstksz;		/* size of logical stack */
COMMON	int	Svalsz;		/* size of string values temporary buffer */

/*
 * Size of each block allocated for a string primitive.
 */
COMMON	int	Spblksz;

/*
 * The number of sub-pictures (i.e. the number of non-local pictures or
 * primitives).
 */
COMMON	int	Pictcnt;

/*
 * Variables needed by the user supplied functions when the Picture Object
 * Code is interpreted.
 */
COMMON	struct	primcnt	*Prcntp;	/* graphic primitive counts */
COMMON	int		Pictno;		/* sub-picture number */

/*
 * The initial foreground and background colour in the window.
 */
COMMON	col_t	Bcol;		/* background colour */
COMMON	col_t	Fcol;		/* foreground colour */

/*
 * The current background colour of the drawing area.
 */
COMMON	col_t	Drwbcol;

/*
 * A text output buffer.
 */
COMMON	char	Cbuf[CBUFSZ];

/*
 * The currently chosen Picture or Primitive icon. If none is chosen this
 * variable is zero.
 */
COMMON	int	Pictprim;

/*
 * The number of the subpicture displayed to the left in the Picture Menu.
 */
COMMON	int	Pictpos;

/*
 * When a subpicture is chosen this variable contains the number of the chosen
 * subpicture.
 */
COMMON	int	Pictcho;

/*
 * The current Primitive Colour.
 */
COMMON	int	Primcol;

/*
 * Data about the current Primitive Font.
 */
COMMON	struct	fontdt	Primfont;

/*
 * Variables used to keep track of all the objects in the drawing area.
 */
COMMON	int		Objcnt;		/* number of objects */
COMMON	struct	object	*Objp;		/* pointer to next free object */
COMMON	int		Pictobjid;	/* id. of next picture in the drawing area */
COMMON	int		Strindex;	/* index for the next string to be entered */
