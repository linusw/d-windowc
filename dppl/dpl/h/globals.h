/* globals.h */

/*
 * This file contains global variables for the DPPL linker.
 */

/* 1985-12-12, Peter Andersson, Dataindustrier DIAB AB */


#ifdef MAIN
#define COMMON /* */
#else  NOT MAIN
#define COMMON extern
#endif MAIN


/*
 * Option flags.
 */
COMMON	short	Nopt;		/* 'n' option flag */
COMMON	short	Oopt;		/* 'o' option flag */

/*
 * The names of the linker and the output file.
 */
COMMON	char	*Progname;
COMMON	char	*Outfile;

/*
 * Flags set by a signal routine if a floating point error occurs.
 */
COMMON	short	Fperrflag;

/*
 * Pointers to the start of the different parts.
 */
COMMON	ipc		*Prgmp;		/* start of pseudo code */
COMMON	struct	symbst	*Symbp;		/* start of symbol table */
COMMON	double		*Constp;	/* start of constant table */
COMMON	char		*Strp;		/* start of strings */

/*
 * Sizes of the different parts.
 */
COMMON	int	Prgmcnt;	/* pseudo code */
COMMON	int	Symbcnt;	/* symbol table */
COMMON	int	Constcnt;	/* constant table */
COMMON	int	Strcnt;		/* strings */

/*
 * The new size of the symbol table.
 */
COMMON	int	Nsymbcnt;

/*
 * Variables to keep track of the new constant table.
 */
COMMON	double	*Nconstp;	/* pointer to table */
COMMON	int	Nconstcnt;	/* size of new constant table */

/*
 * Sizes of stacks.
 */
COMMON	int	Astksz;		/* arithmetic stack */
COMMON	int	Lstksz;		/* logical stack */

/*
 * Pointers to stacks.
 */
COMMON	struct	varst	*Astkp;		/* arithmetic stack */
COMMON	char		*Lstkp;		/* logical stack */

/*
 * Pointer to the area holding picture arguments and local variables when
 * extracting the static and dynamic parts of the picture.
 */
COMMON	struct	varst	*Argareap;

/*
 * Variables to keep track of the data for the static part of the picture.
 */
COMMON	struct	statblk	*Sblkp;		/* pointer to first block */
COMMON	struct	statblk	*Sblastp;	/* pointer to last block */
COMMON	char		*Statbp;	/* pointer to where to put the next data */
COMMON	int		Sbleft;		/* size left in last block */
COMMON	int		Statbsize;	/* total size of static part */

/*
 * Variables to keep track of the data for the dynamic part of the picture.
 */
COMMON	struct	dynblk	*Dblkp;		/* pointer to first block */
COMMON	struct	dynblk	*Dblastp;	/* pointer to last block */
COMMON	pseudoc		*Dynbp;		/* pointer to where to put the next data */
COMMON	int		Dbleft;		/* size left in last block */
COMMON	int		Dynbsize;	/* total size of static part */

/*
 * Pointer to the start of the list holding jump destination addresses (used
 * when generating the dynamic part of the picture).
 */
COMMON	struct	jmpdata	*Jlbegp;

/*
 * Variables to keep track of the string values temporary buffer.
 */
COMMON	struct	varst	*Svalp;		/* pointer to buffer */
COMMON	int		Svalargs;	/* size of buffer */

/*
 * This variable indicates which pass we are in (FNDDYN or STATGEN).
 */
COMMON	int	Pass;

/*
 * Symbol table entry for the picture "root".
 */
#ifdef MAIN
struct	symbst	Rootpict = {
	"root",
	0,
	0,
	0,
	1,
	F_PICTURE,
	-1,
	0,
	NULL
};
#else  NOT MAIN
extern	struct	symbst	Rootpict;
#endif MAIN
