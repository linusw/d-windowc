/* walter.c */

/*
 * This command alters the size and/or the position of a window.
 * The syntax is:
 *
 *   walter [-x <n> [<n>]] [-y <n> [<n>]] [-w <n>] [-h <n>]
 *
 * Explanation of the options (the default values are shown inside
 * paranthesis):
 *   x - x coordinate of lower left corner of virtual screen [and window]
 *	 (50 and [0]).
 *   y - y coordinate of lower left corner of virtual screen [and window]
 *	 (50 and [0]).
 *   w - Width of window (100).
 *   h - Height of window (100).
 */

/* 1986-11-18, Peter Andersson, Dataindustrier DIAB AB */



#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#define		NULL		0
#define		NO		0
#define		YES		1
#define		OK		0
#define		ERROR		1
#define		STDIN		0
#define		STDERR		2

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * Structure used to alter the window.
 */
struct	waltdat Wd = {
	50, 50,
	0, 0,
	100, 100
};



/*
 * The main function.
 */

main(argc, argv)
int		argc;		/* number of arguments */
Register char	**argv;		/* pointer to the arguments */
{
	Register	char	*cp;
	Register struct waltdat	*wdp;		/* pointer to window alter data */
	int			val1;		/* used to decode numerical arguments */

	/*
	 * Decode all the options.
	 */
	wdp = &Wd;
	if (argc > 1) {
		while ((cp = *++argv) != NULL) {
			if (*cp != '-' || *(cp + 1) == '\0' || *(cp + 2) != '\0') {
				usage();
			}
			else {
				switch (*(cp + 1)) {

				case 'x':	/* lower left side - x */
					if (asctoi(*++argv, &val1) != OK) {
						usage();
					}
					wdp->ad_vxorg = val1;
					wdp->ad_wxorg = 0;
					if (asctoi(*(argv + 1), &val1) == OK) {
						argv++;
						wdp->ad_wxorg = val1;
					}
					break;

				case 'y':	/* lower left side - y */
					if (asctoi(*++argv, &val1) != OK) {
						usage();
					}
					wdp->ad_vyorg = val1;
					wdp->ad_wyorg = 0;
					if (asctoi(*(argv + 1), &val1) == OK) {
						argv++;
						wdp->ad_wyorg = val1;
					}
					break;

				case 'w':	/* width */
					if (asctoi(*++argv, &val1) != OK) {
						usage();
					}
					wdp->ad_wxsz = val1;
					break;

				case 'h':	/* height */
					if (asctoi(*++argv, &val1) != OK) {
						usage();
					}
					wdp->ad_wysz = val1;
					break;

				default:
					usage();
				}
			}
		}
	}

	/*
	 * Alter the window.
	 */
	if (WINALTER(STDIN, wdp) != 0) {
		error("walter: failed to alter window\n");
	}

	exit(0);
}	/* end of main() */



/*
 * Illegal syntax, display the correct one.
 */

usage()
{
	error("usage: walter [-x <n> [<n>]] [-y <n> [<n>]] [-w <n>] [-h <n>]\n");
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
