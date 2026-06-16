/* rmicon.c */

/*
 * This command removes the specified icons from a window or all icons if no
 * icon id's are specified.
 * The syntax is:
 *
 *	rmicon [id [id ...[id]]]
 */

/* 1986-02-25, Peter Andersson, Dataindustrier DIAB AB */



#include	<dnix/fcodes.h>
#include	<dwincmac.h>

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
	Register char	*cp;
	int		id;	/* id for icon to remove */
	Register int	estat;

	estat = 0;
	if (argc <= 1) {
		if (WINRMIC(STDIN) != 0) {
			error("rmicon: failed to remove icons\n");
			estat = 1;
		}
	}
	else {
		while ((cp = *++argv) != NULL) {
			if ((id = cnvarg(cp)) < 0) {
				error("rmicon: illegal icon id: ");
				error(cp);
				error("\n");
				estat++;
			}
			else if (WINRM1IC(STDIN, &id) != 0) {
				error("rmicon: non-existing icon: ");
				error(cp);
				error("\n");
				estat++;
			}
		}
	}

	exit(estat);
}	/* end of main() */



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if any errors, otherwise the binary value.
 */

int
cnvarg(s)
Register char	*s;
{
	Register int	val;		/* returned value */

	val = 0;
	while (*s != '\0') {
		if (*s < '0' || *s > '9') {
			return(-1);
		}
		val = 10 * val + *s++ - '0';
	}

	return(val);
}	/* end of cnvarg() */



/*
 * Display a message on the standard error output.
 */

error(s)
char	*s;
{
	write(STDERR, s, strlen(s));

	return;
}	/* end of error() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	_exit(estat);
}	/* end of exit() */
