/* wszrel.c */

/*
 * This command is used to set the "size hint" for a window.
 *
 *	wszrel [-w <n>] [-h <n>]
 */

/* 1987-10-15, Peter Andersson, Diab Data AB */



#include	<dnix/fcodes.h>
#include	<dwincmac.h>
#include	<dwinc.h>

#define		STDIN		0	/* standard input */
#define		STDERR		2	/* standard error output */
#define		NULL		0	/* null pointer */

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	Register int	tmp;		/* various uses */
	Register char	c;		/* option character */
	Register char	*cp;		/* pointer to command argument */
	struct	 wszrel	wszd;		/* used to set the "size hint" */

	wszd.sz_xsz = 0;
	wszd.sz_ysz = 0;

	/*
	 * Decode the arguments.
	 */
	if (argc > 1) {
		while ((cp = *++argv) != NULL) {
			if (*cp != '-' || ((c = *(cp + 1)) != 'w' && c != 'h')) {
				usage();
			}
			else {
				if (*(cp + 2) != '\0') {
					cp += 2;
				}
				else {
					cp = *++argv;
				}
				if ((tmp = cnvarg(cp)) < 0) {
					usage();
				}
				else {
					if (c == 'w') {
						wszd.sz_xsz = tmp;
					}
					else {
						wszd.sz_ysz = tmp;
					}
				}
			}
		}
	}

	/*
	 * Issue the request to the window handler.
	 */
	if (WINSZREL(STDIN, &wszd) != 0) {
		error("wszrel: failed to set new \"size hint\"\n");
	}

	exit(0);
}	/* end of main() */



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if any errors, otherwise the binary value.
 */

int
cnvarg(s)
Register char	*s;	/* pointer to string to convert */
{
	Register int	val;	/* returned value */

	if (s == NULL) {
		return(-1);
	}
	val = 0;
	do {
		if (*s < '0' || *s > '9') {
			return(-1);
		}
		val = 10 * val + *s++ - '0';
	} while (*s != '\0');

	return(val);
}	/* end of cnvarg() */



/*
 * Display the correct syntax and then exit with false status.
 */

usage()
{
	error("usage: wszrel [-w <n>] [-h <n>]\n");
}	/* end of usage() */



/*
 * Display a message on the standard error output and then exit with false
 * status.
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
