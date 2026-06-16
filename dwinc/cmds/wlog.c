/* wlog.c */

/*
 * This command is used to enable or disable a window as "log window".
 * The syntax is:
 *
 *	wlog [-d | -e]
 */

/* 1987-09-30, Peter Andersson, Diab Data AB */



#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#define		STDIN		0	/* standard input */
#define		STDERR		2	/* standard error output */
#define		ENABLE		0
#define		DISABLE		1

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
	Register char	*cp;	/* used to decode arguments */
	Register int	action;	/* action (enable or disable) */

	action = ENABLE;
	if (argc > 2) {
		usage();
	}
	else if (argc == 2) {
		cp = *(argv + 1);
		if (*cp != '-' || (*(cp + 1) != 'd' && *(cp + 1) != 'e') || *(cp + 2) != '\0') {
			usage();
		}
		if (*(cp + 1) == 'd') {
			action = DISABLE;
		}
	}
	if (action == ENABLE) {
		if ((action = WINELOG(STDIN)) != 0) {
			if (action == -V_USED) {
				error("wlog: (another) log window is already set up\n");
			}
			error("wlog: failed to enable log window\n");
		}
	}
	else {
		if ((action = WINDLOG(STDIN)) != 0) {
			if (action == -V_NOTDEF) {
				error("wlog: this is not a log window\n");
			}
			error("wlog: failed to disable log window\n");
		}
	}

	exit(0);
}	/* end of main() */



/*
 * Display the correct syntax and then exit with false status.
 */

usage()
{
	error("usage: wlog [-d | -e]\n");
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
