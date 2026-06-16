/* wtop.c */

/*
 * This command moves a window to the top level.
 * The syntax is:
 *
 *	wtop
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



main()
{
	int		 estat;		/* exit status */

	estat = 0;
	if (WINLEVEL(STDIN) != 0) {
		write(STDERR, "wtop: failed to move window to top level\n", 41);
		estat = 1;
	}

	exit(estat);
}	/* end of main() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	_exit(estat);
}	/* end of exit() */
