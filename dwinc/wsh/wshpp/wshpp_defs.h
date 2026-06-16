/* wshpp_defs.h */

/*
 * This file contains constant definitions for the window shell
 * preprocessor - wshpp.
 */

/* 1986-08-20, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Various constants.
 */
#define		DFLTFILE	".windowmenu"	/* default name of data file */
#define		PERMISSION	0644		/* protection for data file */
#define		CMASK		127		/* to mask out seven bit character */
#define		LNGCNT		2		/* number of different languages */

/*
 * Size constants.
 */
#define		STRBLK		1024		/* size of one string block */
#define		INDBLK		256		/* size of one string indices block */
#define		ACTBLK		128		/* size of one action block */
#define		MAXITEMLEN	16		/* max length of an item name */
#define		LBLBLOCK	32		/* label allocation block size */
#define		CONBLOCK	32		/* constant allocation block size */
#define		KW_LEN		4		/* length of a keyword */

/*
 * Some mnemonic constants.
 */
#ifndef NULL
#define		NULL		0		/* null pointer */
#endif  NULL
#define		STDIN		0		/* standard input */
#define		STDOUT		1		/* standard output */
#define		STDERR		2		/* standard error output */
#define		NO		0
#define		YES		1
#define		ILLEGAL		2
#define		HIT		0
#define		NOTHIT		1
#define		ENGLISH		0
#define		SWEDISH		1
#define		OK		0
#define		EOFILE		(-1)
#define		ERROR		(-2)
#define		EOLN		(-3)
#define		SIGNED		0		/* signed expression */
#define		UNSIGNED	1		/* unsigned expression */

/*
 * Flags used to keep track of if a label has been defined, refered, or
 * both.
 */
#define		L_DEFINE	(1 << 0)	/* label is defined */
#define		L_REFER		(1 << 1)	/* label is refered */

/*
 * Flags used to keep track of the status of a constant.
 */
#define		C_FREE		(1 << 0)	/* the constant has been undefined */

/*
 * Codes for different items.
 */
#define		WIN_ITM		0		/* window data */
#define		ALT_ITM		1		/* window alter data */
#define		FLG_ITM		2		/* flags data */
#define		HEAD_ITM	3		/* window header data */
#define		ICON_ITM	4		/* icon data */
#define		PNT_ITM		5		/* mouse pointer data */
#define		BG_ITM		6		/* background data */
#define		CMAP_ITM	7		/* colour map table data */
#define		FMAP_ITM	8		/* font map table data */
#define		PAL_ITM		9		/* palette table data */
#define		STR_ITM		10		/* a string */
#define		DIR_ITM		11		/* a pathname */
#define		CMD_ITM		12		/* a command */
#define		INIT_ITM	13		/* initialization data */
#define		MENU_ITM	14		/* menu data */
#define		CHO_ITM		15		/* a choice description */
#define		ACT_ITM		16		/* an action description */
#define		TERM_ITM	17		/* terminal data */
#define		ENV_ITM		18		/* environment variables */
#define		SLP_ITM		19		/* sleep action */
#define		FMSK_ITM	20		/* file mask */
#define		IGN_ITM		21		/* signal ignore data */
#define		PTY_ITM		22		/* priority increment */
#define		ERR_ITM		23		/* error action */
#define		CLOS_ITM	24		/* close window */
#define		REST_ITM	25		/* restore screen */
#define		LOUT_ITM	26		/* log out */
#define		SUP_ITM		27		/* super channel */
#define		TOP_ITM		28		/* move to top level */
#define		WAIT_ITM	29		/* wait for cmd to finish */
#define		LOG_ITM		30		/* enable window as log window */
#define		CNST_ITM	31		/* constant definition */

#define		MIN_DITM	WIN_ITM		/* min code for data item */
#define		MAX_DITM	ERR_ITM		/* max code for data item */

/*
 * Codes (i.e. indices) for the different messages.
 */
#define		M_DTM		0
#define		M_FNM		1
#define		M_IDT		2
#define		M_FOIF		3
#define		M_SAVFIL	4
#define		M_FTCF		5
#define		M_FTWF		6
#define		M_LINE		7
#define		M_FAM		8
#define		M_UEOF		9
#define		M_ILLSX		10
#define		M_IMWN		11
#define		M_IMIN		12
#define		M_IMHN		13
#define		M_IMFN		14
#define		M_IMWAL		15
#define		M_IMPALL	16
#define		M_IMSN		17
#define		M_IMDN		18
#define		M_IMCN		19
#define		M_IMPN		20
#define		M_IMBGN		21
#define		M_MBP		22
#define		M_IMCHN		23
#define		M_MULIC		24
#define		M_IMAN		25
#define		M_MULAC		26
#define		M_INNA		27
#define		M_MID		28
#define		M_MPNT		29
#define		M_IMMN		30
#define		M_MULMU		31
#define		M_IMACTN	32
#define		M_CNNA		33
#define		M_RNNA		34
#define		M_IMCML		35
#define		M_IMFML		36
#define		M_LOUTNA	37
#define		M_IMTERM	38
#define		M_MULWIN	39
#define		M_MULHD		40
#define		M_MULDIR	41
#define		M_MULCMD	42
#define		M_ILLOPT	43
#define		M_NSUPNO	44
#define		M_IMERRL	45
#define		M_MCMT		46
#define		M_MULDEF	47
#define		M_TOPNA		48
#define		M_IMSLPL	49
#define		M_MINIT		50
#define		M_UNDEF		51
#define		M_WARN		52
#define		M_NSPEC		53
#define		M_ACT1		54
#define		M_ACT2		55
#define		M_ACT3		56
#define		M_MFMT		57
#define		M_MPAL		58
#define		M_REDEF		59
#define		M_BACMU		60
#define		M_IMENVN	61
#define		M_EXPERR	62
#define		M_UNCON		63
#define		M_ZDIV		64
#define		M_NWTNO		65
#define		M_IMFLML	66
#define		M_IMIGNL	67
#define		M_IMPTYL	68
#define		M_MFMSK		69
#define		M_MSIGN		70
#define		M_MULPTY	71
#define		M_NLOGNO	72
