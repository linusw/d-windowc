/* adm3adefs.h */

/*
 * This file contains constants used by the Lear Siegler ADM-3A emulation.
 */

/* 1986-07-20, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Flags used to keep track of the status of the emulator.
 */
#define		AS_CURP		(1 << 0)	/* Load Cursor sequence is being decoded */
#define		AS_ADV		(1 << 1)	/* space advance state */
#define		AS_KYBRD	(1 << 2)	/* keyboard echoed characters */
#define		AS_KYLOCK	(1 << 3)	/* keyboard locked */

/*
 * Different states when decoding Load Cursor sequence.
 */
#define		ASCP_1		0	/* just ESCape received */
#define		ASCP_2		1	/* ESC and '=' received */
#define		ASCP_3		2	/* the y coordinate received */

/*
 * Special character codes.
 */
#define		AC_NUL		0
#define		AC_BEL		7
#define		AC_BS		8
#define		AC_LF		10
#define		AC_VT		11
#define		AC_FF		12
#define		AC_CR		13
#define		AC_SO		14
#define		AC_SI		15
#define		AC_DC1		17		/* XON */
#define		AC_DC3		19		/* XOFF */
#define		AC_SUB		26
#define		AC_ESC		27
#define		AC_RS		30
