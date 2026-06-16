/* winstream.h */

/*
 * This file contains common definitions and macros for the window stream
 * library routines.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Character constants.
 */
#define		ESC		'\033'

/*
 * Characters ending VG100 escape sequences.
 */
#define		MOVE		'm'
#define		POINT		'p'
#define		LINE		'd'
#define		FILL		'f'
#define		CIRCARC		'A'
#define		ELLIPSE		'e'
#define		FCIRCLE		'c'
#define		PAINT		'F'
#define		CLIP		'L'
#define		HCROSS		'X'
#define		DEFPTN		'R'
#define		PALETTE		'T'
#define		SCBGFG		'b'
#define		SSBGFG		'B'
#define		STCUR		'H'
#define		GORG		'O'
#define		CLRALL		'J'
#define		GOPM		'o'
#define		PSM		'h'
#define		PRM		'l'
#define		FONTGEN		'G'
#define		MOUSREP		'P'
#define		WINREP		'W'
#define		HCROSSREP	'X'
#define		PDSR		'n'
#define		MVACUR		'H'
#define		MREP		'M'
#define		SETMOD		'Z'
#define		CRDMOD		'c'

/*
 * Macros to force the compiler to use the short multiply and divide
 * instructions of the M68010 processor. For the DIVIDE() and REMAINDER()
 * macros, neither of the arguments should be constants.
 * For other processors these macros should be redefined.
 */
#define	MULTIPLY(a,b)	(((short)(a)) * ((short)(b)))
#define	DIVIDE(a,b)	(((short)(a)) / ((short)(b)))
#define	REMAINDER(a,b)	(((short)(a)) % ((short)(b)))
#define	UDIVIDE(a,b)	(((unsigned short)(a)) / ((unsigned short)(b)))
#define	UREMAINDER(a,b)	(((unsigned short)(a)) % ((unsigned short)(b)))
