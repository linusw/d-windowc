struct cmddat	cmd_struct;		/* Translated input command */
struct halrm	Dc_alrm;		/* Host Alarm data */

struct bootrec	Nvram;			/* Contents of nvram */
struct itrq	Tq_par;			/* NOWAIT structure */

short	Hrd_cpy;			/* Hard Copy device # */
short	Input_tty;			/* Flag for tty input recieved */
short	Signflg;			/* Signon flag */
byte	*Signstr;			/* Signon string pointer */
int	Tty;				/* File descriptor for tty-port */
int	Mnt;				/* Mount file descriptor */
int	Dmy;				/* Dummy Window descriptor */
int	Tq_fd;				/* Trap queue file descriptor */
byte	In_buf[INBFSZ];			/* TTY input buffer */

int	Dc_req[REQSZ];			/* NOWAIT request numbers */
byte	*Dc_buf[REQSZ];			/* Datacolor window input buffers */
byte	Requestbuf[REQSZ * TERM_BFSZ];	/* NOWAIT Request Buffers */

char	*Mntfile;			/* Mount file name */
char	*Commands[NRCMDS] = {		/* cmd reference strings */
		"WRIT",		/* Write to window */
		"OPEN",		/* Open and Create window */
		"CLOS",		/* Close window */
		"IOCT",		/* ioctl : set window port parameters */
		"HEAD",		/* Insert header in window boarder */
		"ALTR",		/* Alter window position and size */
		"LEVZ",		/* Move window to level zero */
		"RMWN",		/* Remove all open windows */
		"STAT",		/* Get window status */
		"FLAG",		/* Alter window flags */
		"ICON",		/* Icon support */
		"RMIC",		/* Remove all icon's */
		"RMOI",		/* Remove one icon */
		"MPNT",		/* Change mouse pointer */
		"CHBG",		/* Change background pattern */
		"NCNT",		/* Get # open windows */
		"RSTR",		/* Restore screen */
		"CCMT"		/* Change colour map table */
	} ;

/*
** Setup globals
*/

byte	numpar[PARNUM] = {5, 5, 4, 3, 3, 1, 1, 1};
char	*param[PARNUM] = {
/* P_EMUL */	"MODE:\000VT100\000TEK4105\000DATACOLOR I\000DATACOLOR II",
/* P_BAUD */	"BAUD RATE:\0004800\0009600\00019200\00038400",
/* P_PARITY */	"PARITY:\000NONE\000ODD\000EVEN\000 ",
/* P_NBITS */	"CHARACTER SIZE:\0008 BIT\0007 BIT",
/* P_XOFF */	"INPUT CONTROL:\000XOFF\000NONE",
/* P_SAVE */	"SAVE NVRAM",
/* P_EXIT */	"EXIT & SET",
/* P_QUIT */	"QUIT"
};


int	Config;

