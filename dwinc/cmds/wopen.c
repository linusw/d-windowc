/* wopen.c */

/*
 * This command creates a new window with the status of a terminal and
 * executes the command given as argument in it (if no command is specified,
 * a shell is executed).
 * The syntax is:
 *
 *   wopen [-ABCFKLMOSTW] [-x <n> [<n>]] [-y <n> [<n>]] [-w <n> [<n>]]
 *	   [-h <n> [<n>]] [-c <n> <n> [<n> <n> [<n>]]] [-b <border>]
 *	   [-f <n>] [-t <term>] [-i chmsv] [-s sig<n>] [<command>]
 *
 * Explanation of the options (the default values are shown inside
 * paranthesis):
 *   A - The whole virtual screen must be visible flag (reset).
 *   B - Save the bitmap contents of the window flag (reset).
 *   C - Text cursor on flag (set).
 *   F - Size an window position in units of font (text) boxes flag (set).
 *   K - Ignore keyboard input flag (reset).
 *   L - Lock window on top level flag (reset).
 *   M - Window must not be moved flag (reset).
 *   O - Window must not be overlapped flag (reset).
 *   S - Special window flag (reset).
 *   T - Save the text contents of the window flag (set).
 *   W - Wait for <command> to terminate (reset).
 *   x - x coordinate of lower left corner of virtual screen [and window]
 *	 (50 and [0]).
 *   y - y coordinate of lower left corner of virtual screen [and window]
 *	 (50 and [0]).
 *   w - Width of virtual screen [and window] (80 and [80]).
 *   h - Height of virtual screen [and window] (24 and [24]).
 *   c - Window colours (white background and black foreground).
 *   b - Border type (double lines border).
 *   f - Initial font number (0).
 *   t - Terminal type (VG100).
 *   i - Window border icon boxes (all except the close box).
 *   s - Signals (all signals are set to 0).
 *
 * If this program is compiled with the constant WACTIVATE defined, the
 * 'wactivate' command is generated instead. The syntax is identical.
 */

/* 1986-11-12, Peter Andersson, Dataindustrier DIAB AB */



#include	<stdio.h>
#include	<signal.h>
#include	<fcntl.h>
#ifndef F_SETCT
#define		F_SETCT		97	/* this is a DIAB feature */
#endif  F_SETCT
#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>
#include	<adm3a.h>

#define		NO		0
#define		YES		1
#define		OK		0
#define		ERROR		1
#define		STDIN		0
#define		STDOUT		1
#define		STDERR		2
#define		SUPERCH		3
#define		BLACK		0
#define		WHITE		1

#ifndef WACTIVATE
#define		SW_WAIT		(1 << 0)
#endif  WACTIVATE

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * Structure used to create the window.
 */
struct	windat Wd = {
	50, 50,
	80, 24,
	0, 0,
	80, 24,
	WHITE, BLACK,
	WHITE, BLACK,
	WHITE ^ BLACK,
	DLBORDER,
	0,
	BX_SIZE | BX_MOVE | BX_HSCR | BX_VSCR,
	W_STEXT | W_TXTSZ | W_CURON | W_BLNKON | W_IEXBF,
	T_VG100,
	A3_FDX | A3_CURCTL | A3_AUTONL | A3_BEEP | A3_CLRSCR | A3_ADV,
	0,
	0,
	0,
	0
};

/*
 * Structure used to hold a pointer to a string together with a corresponding
 * numerical code.
 */
struct	strcode {
	char	*sc_str;
	int	sc_code;
};

/*
 * This array is used to decode the border type option.
 */
struct	strcode	Brdtyp[] = {
	"no", NOBORDER,
	"sl", SLBORDER,
	"dl", DLBORDER,
	"dsss", DSSSBORD,
	"sdss", SDSSBORD,
	"ssds", SSDSBORD,
	"sssd", SSSDBORD,
	"ddss", DDSSBORD,
	"dsds", DSDSBORD,
	"dssd", DSSDBORD,
	"sdds", SDDSBORD,
	"sdsd", SDSDBORD,
	"ssdd", SSDDBORD,
	"ddds", DDDSBORD,
	"ddsd", DDSDBORD,
	"dsdd", DSDDBORD,
	"sddd", SDDDBORD,
	NULL, -1
};

/*
 * This array is used to decode the terminal type option.
 */
struct	strcode	Trmtyp[] = {
	"vg100", T_VG100,
	"vt100", T_VG100,
	"vg200", T_VG200,
	"vt200", T_VG200,
	"t4105", T_T4105,
	"t4010", T_T4010,
	"adm", T_ADM3A,
	"adm3a", T_ADM3A,
	"dc2", T_DC2,
	NULL, -1
};



/*
 * The main function.
 */

main(argc, argv)
int		argc;		/* number of arguments */
Register char	**argv;		/* pointer to the arguments */
{
	Register	char	*cp;
	Register	char	*cp1;
	Register struct windat	*wdp;		/* pointer to window data */
	char			*mnt;		/* window handler mount file name */
	Register	int	i;		/* loop index */
#ifndef WACTIVATE
	Register	int	flags;		/* switch flags */
#endif  WACTIVATE
	int			val1;		/* used to decode numerical arguments */
	int			val2;		/* used to decode numerical arguments */
	static		char	*dfltcmd[] = { "sh", NULL };
#ifdef WACTIVATE
	Register	int	forkflag;	/* fork flag */
	char			*getenv();
#else
	char			*ttyname();
#endif WACTIVATE

#ifdef WACTIVATE
	if ((mnt = getenv("WINMNT")) == NULL) {
		error("wactivate: no WINMNT environment variable\n");
	}
	if (WINTEST(STDIN) == 0) {
		error("wactivate: handler already in window mode\n");
	}
	forkflag = NO;
	if (WINON(STDIN) != 0) {

		/*
		 * We have to enable the terminal mode first.
		 */
		close(STDIN);
		if (open(mnt, 2) != STDIN) {
			error("wactivate: failed to activate terminal mode\n");
		}
		if (WINON(STDIN) != 0) {
			error("wactivate: failed to activate window mode\n");
		}
		forkflag = YES;
	}

	/*
	 * Make sure that file descriptor STDIN becomes SUPERCH and close
	 * all other channels except STDERR.
	 */
	for (i = SUPERCH ; i < _NFILE ; i++) {
		close(i);
	}
	fcntl(STDIN, F_DUPFD, SUPERCH);
	close(STDIN);
	close(STDOUT);
#else

	/*
	 * Get the window handler mount file.
	 */
	if ((mnt = ttyname(STDIN)) == NULL) {
		error("wopen: not a window\n");
	}
#endif WACTIVATE

	/*
	 * Decode all the options.
	 */
	wdp = &Wd;
	cp = NULL;
#ifndef WACTIVATE
	flags = 0;
#endif  WACTIVATE
	if (argc > 1) {
		while ((cp = *++argv) != NULL && *cp == '-') {
			while (*++cp != '\0') {
				if (*cp >= 'A' && *cp <= 'Z') {

					switch (*cp) {

					case 'B':	/* save bitmap */
						wdp->wd_flags ^= W_SBMAP;
						wdp->wd_flags &= ~W_STEXT;
						break;

					case 'T':	/* save text contents */
						wdp->wd_flags ^= W_STEXT;
						wdp->wd_flags &= ~W_SBMAP;
						break;

					case 'F':	/* size in units of font boxes */
						wdp->wd_flags ^= W_TXTSZ;
						break;

					case 'L':	/* lock on top level */
						wdp->wd_flags ^= W_LOCK;
						break;

					case 'O':	/* not allowed to overlap */
						wdp->wd_flags ^= W_NOVER;
						break;

					case 'M':	/* not allowed to move */
						wdp->wd_flags ^= W_NOMOVE;
						break;

					case 'A':	/* whole virtual screen must be visible */
						wdp->wd_flags ^= W_ALLSCR;
						break;

					case 'S':	/* special window */
						wdp->wd_flags ^= W_SPEC;
						break;

					case 'K':	/* ignore keyboard input */
						wdp->wd_flags ^= W_IKYBRD;
						break;

					case 'C':	/* cursor visible */
						wdp->wd_flags ^= W_CURON;
						break;

#ifndef WACTIVATE
					case 'W':	/* wait for  termination */
						flags ^= SW_WAIT;
						break;
#endif  WACTIVATE

					default:
						usage();
					}
				}
				else if (*(cp + 1) != '\0') {
					usage();
				}
				else {

					switch (*cp) {

					case 'x':	/* lower left side - x */
						if (asctoi(*++argv, &val1) != OK) {
							usage();
						}
						wdp->wd_vxorg = val1;
						wdp->wd_wxorg = 0;
						if (asctoi(*(argv + 1), &val1) == OK) {
							argv++;
							wdp->wd_wxorg = val1;
						}
						break;

					case 'y':	/* lower left side - y */
						if (asctoi(*++argv, &val1) != OK) {
							usage();
						}
						wdp->wd_vyorg = val1;
						wdp->wd_wyorg = 0;
						if (asctoi(*(argv + 1), &val1) == OK) {
							argv++;
							wdp->wd_wyorg = val1;
						}
						break;

					case 'w':	/* width */
						if (asctoi(*++argv, &val1) != OK) {
							usage();
						}
						wdp->wd_vxsz = wdp->wd_wxsz = val1;
						if (asctoi(*(argv + 1), &val1) == OK) {
							argv++;
							wdp->wd_wxsz = val1;
						}
						break;

					case 'h':	/* height */
						if (asctoi(*++argv, &val1) != OK) {
							usage();
						}
						wdp->wd_vysz = wdp->wd_wysz = val1;
						if (asctoi(*(argv + 1), &val1) == OK) {
							argv++;
							wdp->wd_wysz = val1;
						}
						break;

					case 'c':	/* colours */
						wdp->wd_flags |= W_IEXBF;
						if (asctoi(*(argv + 1), &val1) != OK ||
						    asctoi(*(argv + 2), &val2) != OK) {
							usage();
						}
						argv += 2;
						wdp->wd_bbcol = wdp->wd_wbcol = val1;
						wdp->wd_bfcol = wdp->wd_wfcol = val2;
						if (asctoi(*(argv + 1), &val1) == OK) {
							if (asctoi(*(argv + 2), &val2) != OK) {
								usage();
							}
							argv += 2;
							wdp->wd_wbcol = val1;
							wdp->wd_wfcol = val2;
							if (asctoi(*(argv + 1), &val1) == OK) {
								argv++;
								wdp->wd_imsk = val1;
								wdp->wd_flags &= ~W_IEXBF;
							}
						}
						break;

					case 'b':	/* border type */
						if ((wdp->wd_bord = scheck(*++argv, &Brdtyp[0])) < 0) {
							usage();
						}
						break;

					case 'f':	/* initial font no. */
						if (asctoi(*++argv, &val1) != OK) {
							usage();
						}
						wdp->wd_symb = val1;
						break;

					case 'i':	/* border icon boxes */
						if ((cp1 = *++argv) == NULL) {
							usage();
						}
						while (*cp1 != '\0') {
							switch (*cp1++) {

							case 'h':
								wdp->wd_box ^= BX_HSCR;
								break;

							case 'v':
								wdp->wd_box ^= BX_VSCR;
								break;

							case 'c':
								wdp->wd_box ^= BX_CLOS;
								break;

							case 's':
								wdp->wd_box ^= BX_SIZE;
								break;

							case 'm':
								wdp->wd_box ^= BX_MOVE;
								break;

							default:
								usage();
							}
						}
						break;

					case 't':	/* terminal type */
						if ((wdp->wd_ttyp = scheck(*++argv, &Trmtyp[0])) < 0) {
							usage();
						}
						break;

					case 's':	/* signals */
						if ((cp1 = *++argv) == NULL || *cp1 == '\0' ||
						    asctoi(cp1 + 1, &val1) != OK) {
							usage();
						}
						switch (*cp1) {

						case 'c':	/* close box signal */
							wdp->wd_clsig = val1;
							break;

						case 'a':	/* alter (change) signal */
							wdp->wd_chsig = val1;
							break;

						case 't':	/* top signal */
							wdp->wd_tsig = val1;
							break;

						case 'n':	/* not top signal */
							wdp->wd_ntsig = val1;
							break;

						default:
							usage();
						}
						break;

					default:
						usage();
					}
				}
			}
		}
	}

	if (cp == NULL) {
		argv = dfltcmd;		/* no arguments left for the command */
	}

	/*
	 * Let the program fly.
	 */
#ifdef WACTIVATE
	if (forkflag != NO) {
		if (fork() != 0) {
			exit(0);
		}
	}
#else
	if ((flags & SW_WAIT) == 0) {
		if (fork() != 0) {
			exit(0);
		}
	}
#endif WACTIVATE

	/*
	 * Set all signals to default.
	 */
	for (i = 1 ; i < NSIG ; i++) {
		signal(i, SIG_DFL);
	}

#ifndef WACTIVATE
	/*
	 * Close all open files.
	 */
	for (i = 0 ; i < _NFILE ; i++) {
		if (i != STDERR) {
			close(i);
		}
	}
#endif  WACTIVATE

	/*
	 * Set up a new process group (equal to the process id).
	 */
	if (setpgrp() < 0 ||

	/*
	 * Open a channel for the new window.
	 */
	    open(mnt, 2) != 0 ||

	/*
	 * Set up a new controlling terminal.
	 */
	    fcntl(0, F_SETCT, 0) < 0 ||

	/*
	 * Create the window.
	 */
	    WINCREAT(0, wdp) != 0) {
#ifdef WACTIVATE
		error("wactivate: failed to open window\n");
#else
		error("wopen: failed to open window\n");
#endif WACTIVATE
	}

	/*
	 * Close the standard error output and do two dup's to create the
	 * standard output and error output.
	 */
	close(STDERR);
	dup(0);
	dup(0);

	/*
	 * Execute the desired command.
	 */
	execvp(*argv, argv);

	/*
	 * The execution failed.
	 */
#ifdef WACTIVATE
	cp = "wactivate: failed to execute the command\n";
#else
	cp = "wopen: failed to execute the command\n";
#endif WACTIVATE
	write(STDERR, cp, strlen(cp));
	sleep(3);

	exit(1);
}	/* end of main() */



/*
 * Illegal syntax, display the correct one.
 */

usage()
{
#ifdef WACTIVATE
	error("usage: wactivate [-ABCFKLMOST] [-x <n> [<n>]] [-y <n> [<n>]] [-w <n> [<n>]]\n\
                 [-h <n> [<n>]] [-c <n> <n> [<n> <n> [<n>]]] [-b <border>]\n\
                 [-f <n>] [-t <term>] [-i chmsv] [-s sig<n>] [<command>]\n");
#else
	error("usage: wopen [-ABCFKLMOSTW] [-x <n> [<n>]] [-y <n> [<n>]] [-w <n> [<n>]]\n\
             [-h <n> [<n>]] [-c <n> <n> [<n> <n> [<n>]]] [-b <border>]\n\
             [-f <n>] [-t <term>] [-i chmsv] [-s sig<n>] [<command>]\n");
#endif WACTIVATE
}	/* end of usage() */



/*
 * Display an error message on the standard output and then exit.
 */

error(s)
char	*s;
{
	write(STDERR, s, strlen(s));
	exit(1);
}	/* error() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	_exit(estat);
}	/* end of exit() */



/*
 * Convert a signed decimal ASCII string to binary.
 * Returns OK if no errors, otherwise ERROR.
 */

int
asctoi(s, valp)
Register char	*s;		/* pointer to string to convert */
int		*valp;		/* where to but integer value of string */
{
	Register int	val;		/* returned value */
	Register int	sign;		/* sign flag */

	if (s == NULL || *s == '\0') {
		return(ERROR);
	}
	sign = NO;
	if (*s == '-') {
		if (*++s == '\0') {
			return(ERROR);
		}
		sign = YES;
	}
	val = 0;
	while (*s != '\0') {
		if (*s < '0' || *s > '9') {
			return(ERROR);
		}
		val = 10 * val + *s++ - '0';
	}
	if (sign != NO) {
		val = -val;
	}
	*valp = val;

	return(OK);
}	/* end of asctoi() */



/*
 * This function returns a code corresponding to a string in an option. If the
 * string is not valid, a negative value is returned.
 */

int
scheck(s, scp)
Register	char	*s;	/* string to find a corresponding code for */
Register struct	strcode	*scp;	/* pointer to table of legal strings */
{
	if (s == NULL) {
		return(-1);
	}
	while (scp->sc_str != NULL) {
		if (strcmp(s, scp->sc_str) == 0) {
			break;
		}
		scp++;
	}

	return(scp->sc_code);
}	/* end of scheck() */
