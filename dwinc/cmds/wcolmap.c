/* wcolmap.c */

/*
 * This command is used to change the colour map table for a window.
 * The syntax is:
 *
 *	wcolmap [<index> <new> [<index> <new> [ ... ]]]
 *
 * <index> and <new> are a pair of decimal numbers which says that colour
 * index <index> shall be mapped to colour <new>.
 * If no decimal number pairs are present, the colour map table is set up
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
 * The default colour map table.
 */
struct	colmap	Cmtbl = {
	  0,   1,   2,   3,   4,   5,   6,   7,
	  8,   9,  10,  11,  12,  13,  14,  15,
	 16,  17,  18,  19,  20,  21,  22,  23,
	 24,  25,  26,  27,  28,  29,  30,  31,
	 32,  33,  34,  35,  36,  37,  38,  39,
	 40,  41,  42,  43,  44,  45,  46,  47,
	 48,  49,  50,  51,  52,  53,  54,  55,
	 56,  57,  58,  59,  60,  61,  62,  63,
	 64,  65,  66,  67,  68,  69,  70,  71,
	 72,  73,  74,  75,  76,  77,  78,  79,
	 80,  81,  82,  83,  84,  85,  86,  87,
	 88,  89,  90,  91,  92,  93,  94,  95,
	 96,  97,  98,  99, 100, 101, 102, 103,
	104, 105, 106, 107, 108, 109, 110, 111,
	112, 113, 114, 115, 116, 117, 118, 119,
	120, 121, 122, 123, 124, 125, 126, 127,
	128, 129, 130, 131, 132, 133, 134, 135,
	136, 137, 138, 139, 140, 141, 142, 143,
	144, 145, 146, 147, 148, 149, 150, 151,
	152, 153, 154, 155, 156, 157, 158, 159,
	160, 161, 162, 163, 164, 165, 166, 167,
	168, 169, 170, 171, 172, 173, 174, 175,
	176, 177, 178, 179, 180, 181, 182, 183,
	184, 185, 186, 187, 188, 189, 190, 191,
	192, 193, 194, 195, 196, 197, 198, 199,
	200, 201, 202, 203, 204, 205, 206, 207,
	208, 209, 210, 211, 212, 213, 214, 215,
	216, 217, 218, 219, 220, 221, 222, 223,
	224, 225, 226, 227, 228, 229, 230, 231,
	232, 233, 234, 235, 236, 237, 238, 239,
	240, 241, 242, 243, 244, 245, 246, 247,
	248, 249, 250, 251, 252, 253, 254, 255
};



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	Register char	**ap;		/* pointer to arguments */
	Register int	colno;		/* colour number to map */
	Register int	newcol;		/* colour to map to */
	Register char	*cp;

	ap = argv;

	/*
	 * Decode the arguments.
	 */
	while ((cp = *++ap) != NULL) {
		if (*cp < '0' || *cp > '9') {
			usage();
		}
		colno = cnvarg(cp);
		if ((cp = *++ap) == NULL || *cp < '0' || *cp > '9') {
			usage();
		}
		newcol = cnvarg(cp);
		if (colno < 0 || colno >= CMAPSZ || newcol < 0 || newcol >= CMAPSZ) {
			errout("illegal colour number\n");
		}
		Cmtbl.cm_tbl[colno] = newcol;
	}

	/*
	 * Now we are ready to change the colour map table.
	 */
	if (WINCCMT(STDIN, &Cmtbl) != 0) {
		errout("failed to change colour map table\n");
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
	error("usage: wcolmap [<index> <new> [<index> <new> [ ... ]]]\n");
	exit(1);
}	/* end of usage() */



/*
 * Write the name of this command and a following error message on the
 * standard error output and then exit.
 */

errout(s)
char	*s;		/* pointer to error message */
{
	error("wcolmap: ");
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
