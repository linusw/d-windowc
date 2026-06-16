/* whead.c */

/*
 * This command inserts a header in a window.
 * The syntax is:
 *
 *	whead [-i] [-t] [-f <n>] [<header>]
 *
 * Explanation of the options (the default values are shown inside
 * paranthesis):
 *   i - Invert the header flag (reset).
 *   t - Invert the top header flag (reset).
 *   f - symbol generator (0).
 *
 * If no <header> is given, the present header will be removed.
 */

/* 1986-02-25, Peter Andersson, Dataindustrier DIAB AB */


#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#define		STDIN		0
#define		STDERR		2
#define		NULL		0

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS


/*
 * Structure used to insert the header.
 */
struct	headata	Hd;



main(argc, argv)
int	argc;		/* number of arguments */
char	**argv;		/* pointer to argument list */
{
	Register	  char	  *strs;
	Register unsigned char	  *strd;
	Register struct	  headata *hdp;

	hdp = &Hd;
	/* hdp->hd_str[0] = '\0'; */
	/* hdp->hd_sgn = 0; */
	/* hdp->hd_flags = 0; */
	while ((strs = *++argv) != NULL) {
		if (*strs != '-' || *(strs + 1) == '-') {
			if (*strs == '-') {
				strs++;
			}

			/*
			 * It is the window header.
			 */
			strd = &hdp->hd_str[0];
			while (*strs != '\0' && strd < &hdp->hd_str[HDRSIZE]) {
				*strd++ = *strs++;
			}
		}
		else {
			while (*++strs != '\0') {
				switch (*strs) {
				case 'i':		/* invert header */
					hdp->hd_flags ^= H_INVHD;
					break;

				case 't':		/* invert top header */
					hdp->hd_flags ^= H_INVTOP;
					break;

				case 'f':		/* symbol generator */
					if (*(strs + 1) != '\0' || (hdp->hd_sgn = cnvarg(*++argv)) < 0) {
						usage();
					}
					break;

				default:		/* otherwise error */
					usage();
				}
			}
		}
	}

	if (WINHEAD(STDIN, hdp) != 0) {
		error("whead: failed to insert window header\n");
	}

	exit(0);
}	/* end of main() */



/*
 * Illegal syntax, display the correct one.
 */

usage()
{
	error("usage: whead [-i] [-t] [-f <n>] [<header>]\n");
}	/* end of usage() */



/*
 * Display a message on standard error output and then exit.
 */

error(s)
char	*s;
{
	write(STDERR, s, strlen(s));
	exit(1);
}	/* end of error() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	_exit(estat);
}	/* end of exit() */



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if error or null pointer, otherwise the binary value.
 */

int
cnvarg(s)
Register char	*s;
{
	Register int	val;		/* returned value */

	if (s == NULL || *s == '\0') {
		return(-1);
	}

	val = 0;
	while (*s != '\0') {
		if (*s < '0' || *s > '9') {
			return(-1);
		}
		val = 10 * val + *s++ - '0';
	}

	return(val);
}	/* end of cnvarg() */
