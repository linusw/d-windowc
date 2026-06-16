/* wsh_defs.h */

/*
 * This file contains constant definitions for the window shell - wsh.
 */

/* 1986-08-24, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Mnemonic constants.
 */
#define		NO		0
#define		YES		1
#define		ENGLISH		0
#define		SWEDISH		1
#ifndef NULL
#define		NULL		0
#endif  NULL
#define		STDIN		0	/* standard input */
#define		STDERR		2	/* standard error output */
#define		SUPERCH		3	/* window "super" channel */
#define		MENU		0
#define		TERMINAL	1

/*
 * Other constants.
 */
#define		LNGCNT		2		/* number of different languages */
#define		REDRAWSIG	SIGINT		/* signal used for redrawing */

/*
 * The default data input files.
 */
#define		DFLTFILE	".windowmenu"
#define		GLBLFILE	"/etc/windowmenu"

/*
 * Codes (i.e. indices) of the different messages.
 */
#define		M_FOIF		0
#define		M_NOMEM		1
#define		M_ILLFORM	2
#define		M_CANTINIT	3
#define		M_UNREC		4
#define		M_SYNTAX	5
