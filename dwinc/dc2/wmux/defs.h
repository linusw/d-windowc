
typedef		unsigned char	byte;

#define		T_DCII		5	/* must be same as in DWindowC */

#define		INBFSZ		256	/* Sizeof tty input buffer */
#define		REQSZ		35	/* Sizeof NOWAIT request buffer */
#define		TERM_BFSZ	256	/* General terminal read buffer size */
#define		NRCMDS		20	/* # commands in "Command" */

#define		ERROR		(-1)	/* General Error code */
#define		TRUE		1
#define		FALSE		0
#define		YES		1
#define		NO		0
#define		ESC		033	/* Escape char */

#define		WT_VT100	0	/* WMUX Emulator types */
#define		WT_TEK4105	1
#define		WT_DCI		2
#define		WT_DCII		3

#define		WX_RET		6	/* Return icon id string */
#define		WX_RETSZ	5	/* Max lenght of icon id strind */
#define		WX_EOT		32	/* End Of Text mark in cmd-strings */

#define		WINDAT		23	/* # elements in windat structure */
#define		WALTDAT		6	/* # elements in waltdat structure */
#define		COLMAP		255	/* # elements in colmap structure */

#ifndef FIORDCHK
#define		FIORDCHK	(('f' << 8) | 3)
#endif  FIORDCHK
#define		SIGTTY		SIGUSR1

/*
**	Command translations
*/
#define		WNWRIT		0
#define		WNOPEN		1
#define		WNCLOS		2
#define		WNIOCT		3
#define		WNHEAD		4
#define		WNALTR		5
#define		WNLEVZ		6
#define		WNRMWN		7
#define		WNSTAT		8
#define		WNFLAG		9
#define		WNICON		10
#define		WNRMIC		11
#define		WNRMOI		12
#define		WNMPNT		13
#define		WNCHBG		14
#define		WNNCNT		15
#define		WNRSTR		16
#define		WNCCMT		17
#define		WNTEST		18
#define		WNWPAL		19
/*
** mode's in fix_cmd()
*/
#define		READ_CMD	0
#define		READ_WND	1
#define		READ_LEN	2
#define		INTP_CMD	3

/*
**  Setup function definitions
*/
#define W_VTIME		1		/* Input buffer Timeout in tenths of  a second */
#define	W_VMIN		100		/* Min number bytes in read request */
#define NVRAM		"/dev/nvram"
#define	SETUP_SEQ	"\033s"		/* Character sequence received for setup */
#define	ALARM_SEQ	"\033!"		/* Alarm string header */
#ifdef SCA
# define WND_SETUP	{ 30, 30, 36, 17, 0, 0, 36, 17, 2, 0, 3, 0, 0, 2, 0, 0, 120, 0, 0, 0, 0, 0, 0 }
#else
# define WND_SETUP	{ 200, 200, 36, 17, 0, 0, 36, 17, 2, 0, 3, 0, 0, 2, 0, 0, 120, 0, 0, 0, 0, 0, 0 }
#endif /* SCA */
#define HDT_DATA	{ "SET_UP WINDOW", 0, 1 }
#define SETUP_YORG	'4'
#define	MASK_EMUL	0x03
#define	MASK_BAUD	0x0c
#define	MASK_PARITY	0x30
#define	MASK_NBITS	0x40
#define	MASK_XOFF	0x80
#define	P_EMUL		0
#define	P_BAUD		1
#define	P_PARITY	2
#define	P_NBITS		3
#define	P_XOFF		4
#define	P_SAVE		5
#define P_EXIT		6
#define P_QUIT		7
#define	PARNUM		8	/* Number of different parameters types */

/*
**	Window creation strings
*/
#ifdef SCA
# define TEK_DEF	{ 0, 0, 1024, 768, 0, 0, 1024, 768, 0, 0, 0, 1, 0, 0, 0, 0, 3072, 2, 0, 0, 0, 0, 0 }
# define VT100_DEF	{ 150, 250, 80, 24, 0, 0, 80, 24, 1, 0, 1, 0, 0, 2, 0, 27, 3080, 0, 0, 0, 0, 0, 0 }
# define DCI_DEF	{ 0, 0, 640, 256, 0, 0, 640, 256, 0, 0, 0, 2, 0, 0, 0, 0, 3072, 5, 0, 0, 0, 0, 0 } 
# define DUMMY_DEF	{ 0, 0, 10, 10, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 256, 5, 0, 0, 0, 0, 0 }
#else
# define TEK_DEF	{ 0, 0, 1024, 768, 0, 0, 1024, 768, 0, 0, 0, 1, 0, 0, 0, 0, 3072, 2, 0, 0, 0, 0, 0 }
# define VT100_DEF	{ 150, 250, 80, 24, 0, 0, 80, 24, 1, 0, 1, 0, 0, 2, 0, 27, 3080, 0, 0, 0, 0, 0, 0 }
# define DCI_DEF	{ 0, 0, 1024, 768, 0, 0, 1024, 768, 0, 0, 0, 2, 0, 0, 0, 0, 3072, 5, 0, 0, 0, 0, 0 }
# define DUMMY_DEF	{ 0, 0, 10, 10, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 256, 5, 0, 0, 0, 0, 0 }
#endif /* SCA */
