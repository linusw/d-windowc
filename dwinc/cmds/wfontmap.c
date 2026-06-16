/* wfontmap.c */

/*
 * This command is used to change the font map table for a window.
 * The syntax is:
 *
 *	wfontmap [<fno> <new> [<fno> <new> [ ... ]]]
 *
 * <fno> and <new> are a pair of decimal numbers which says that font number
 * <fno> shall be mapped to font number <new>.
 * If no decimal number pairs are present, the font map table is set up
 * to the default, i.e. a one-to-one mapping.
 */

/* 1986-04-14, Peter Andersson, Dataindustrier DIAB AB */


#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#define		NULL		0		/* null pointer */
#define		STDIN		0		/* standard input */
#define		STDERR		2		/* standard error output */

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS


/*
 * The default font map table.
 */
struct	fontmap	Fmtbl;



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	Register char	**ap;		/* pointer to arguments */
	Register int	fontno;		/* font number to map */
	Register int	newfont;	/* font to map to */
	Register char	*cp;
	Register short	*fp;		/* pointer into font map table */

	ap = argv;

	/*
	 * Decode the arguments.
	 */
	fp = &Fmtbl.fm_tbl[0];
	while ((cp = *++ap) != NULL) {
		if (*cp < '0' || *cp > '9') {
			usage();
		}
		fontno = cnvarg(cp);
		if ((cp = *++ap) == NULL || *cp < '0' || *cp > '9') {
			usage();
		}
		newfont = cnvarg(cp);
		if (fontno < 0 || fontno > FMAXNO || newfont < 0 || newfont > FMAXNO) {
			errout("illegal font number\n");
		}
		if (fp >= &Fmtbl.fm_tbl[2*FMAPSZ]) {
			errout("too many arguments\n");
		}
		*fp = fontno;
		*(fp + 1) = newfont;
		fp += 2;
	}

	/*
	 * Now we are ready to change the font map table.
	 */
	if (WINCFMT(STDIN, &Fmtbl) != 0) {
		errout("failed to change font map table\n");
	}

	exit(0);
}	/* end of main() */



/*
 * Convert a positive decimal ASCII string to binary. The first character in
 * the string is supposed to be a decimal digit.
 * Returns a negative value if error, otherwise the binary value.
 */

int
cnvarg(cp)
Register char	*cp;	/* pointer to decimal string */
{
	Register int	val;	/* computed binary value */

	val = 0;
	while (*cp != '\0') {
		if (*cp < '0' || *cp > '9') {
			return(-1);
		}
		if ((val = 10 * val + *cp++ - '0') < 0) {
			return(-1);	/* overflow */
		}
	}

	return(val);
}	/* end of cnvarg() */



/*
 * Write the correct syntax on the standard error output and then exit.
 */

usage()
{
	error("usage: wfontmap [<fno> <new> [<fno> <new> [ ... ]]]\n");
	exit(1);
}	/* end of usage() */



/*
 * Write the name of this command and a following error message on the
 * standard error output and then exit.
 */

errout(s)
char	*s;		/* pointer to error message */
{
	error("wfontmap: ");
	error(s);

	exit(1);
}	/* end of errout() */



/*
 * Write an error message on the standard error output.
 */

error(s)
char	*s;		/* error message */
{
	write(STDERR, s, strlen(s));
	return;
}	/* end of error() */



/*
 * Avoid that a lot of unnecessary code will be loaded from the standard C
 * library.
 */

exit(stat)
int	stat;		/* exit status */
{
	_exit(stat);
}	/* end of exit() */
