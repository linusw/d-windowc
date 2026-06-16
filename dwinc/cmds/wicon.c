/* wicon.c */

/*
 * This command sets up an icon in a window.
 * The syntax is:
 *
 *	wicon [-efilpqrsz] [-Q] [-x <n>] [-y <n>] [-w <n>] [-h <n>] [-m <n>]
 *	      [<sequence>]
 *
 * Explanation of the options (the default values are shown inside
 * paranthesis):
 *   p - Send icon sequence when left mouse button is pressed (set).
 *   r - Send icon sequence when left mouse button is released (reset).
 *   i - Invert the icon when the mouse pointer points to it. This is done by
 *	 exchanging the background and foreground window colours (reset).
 *   e - Send the icon sequence when we enter the icon area (reset).
 *   l - Send the icon sequence when we leave the icon area (reset).
 *   q - Only send the icon sequence if there is a pending read request on
 *       the window (reset).
 *   s - Check if option e or l is fulfilled upon set up (reset).
 *   z - Only send the icon sequence if it is the level zero window (reset).
 *   f - The position and size of the icon is specified in units of font
 *	 boxes (characters) (reset).
 *   Q - Do not display the icon id (reset).
 *   x - The x coordinate of the lower left corner of the icon (0).
 *   y - The y coordinate of the lower left corner of the icon (0).
 *   w - The width of the icon (10).
 *   h - The height of the icon (10).
 *   m - Invert mask. Has effect only if the 'i' option is not given (0).
 *
 * <sequence> is the icon sequence to be sent when the icon is chosen.
 */

/* 1986-02-25, Peter Andersson, Dataindustrier DIAB AB */



#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#define		STDIN		0	/* standard input */
#define		STDOUT		1	/* standard output */
#define		STDERR		2	/* standard error output */
#define		NULL		0	/* null pointer */

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS


/*
 * Structure used to set up the icon.
 */
struct	icondat	Id = {
	0, 0,
	10, 10,
	"",
	0,
	I_BEGIN,
	0
};



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	Register	word	flags;	/* icon flags */
	Register struct	icondat	*idp;	/* pointer to icon structure */
	Register	char	*str;
	Register	char	*strd;
	Register	int	c;	/* character */
	Register	int	tmp;
	Register	int	qflag;	/* 'Q' option flag */

	idp = &Id;
	flags = 0;
	qflag = 0;

	/*
	 * Decode all the arguments.
	 */
	while ((str = *++argv) != NULL) {
		if (*str != '-' || *(str + 1) == '-') {
			if (*str == '-') {
				str++;
			}

			/*
			 * It is an icon sequence.
			 */
			strd = &idp->id_seq[0];
			while (*str != '\0' && strd < &idp->id_seq[ISEQLEN]) {
				*strd++ = *str++;
			}
		}
		else {

			/*
			 * It is an option.
			 */
			str++;
			while (*str != '\0') {
				c = *str++;
				switch (c) {

				case 'p':
					flags ^= I_BEGIN;
					break;

				case 'r':
					flags ^= I_END;
					break;

				case 'i':
					flags ^= I_IEXBF;
					break;

				case 'e':
					flags ^= I_ENTER;
					break;

				case 'l':
					flags ^= I_LEAVE;
					break;

				case 'q':
					flags ^= I_RQST;
					break;

				case 's':
					flags ^= I_SETCK;
					break;

				case 'z':
					flags ^= I_LZERO;
					break;

				case 'f':
					flags ^= I_TXTSZ;
					break;

				case 'Q':
					qflag ^= 1;
					break;

				case 'x':
				case 'y':
				case 'w':
				case 'h':
					if (*str != '\0' || (tmp = cnvarg(*++argv)) < 0) {
						usage();	/* illegal syntax */
					}
					switch (c) {

					case 'x':
						idp->id_xorg = tmp;
						break;

					case 'y':
						idp->id_yorg = tmp;
						break;

					case 'w':
						idp->id_xsz = tmp;
						break;

					case 'h':
						idp->id_ysz = tmp;
						break;
					}
					break;

				case 'm':	/* invert mask */
					if (*str != '\0' || (tmp = cnvarg(*++argv)) < 0) {
						usage();	/* illegal syntax */
					}
					idp->id_imsk = tmp;
					break;
					
				default:
					usage();	/* illegal syntax */
				}
			}
		}
	}

	idp->id_flags = flags;

	/*
	 * Now we are ready to set up the icon.
	 */
	if (WINICON(STDIN, idp) != 0) {
		error("wicon: failed to set up the icon\n");
	}
	if (qflag == 0) {
		inttoasc(idp->id_id);
	}

	exit(0);
}	/* end of main() */



/*
 * Illegal syntax, display the correct one.
 */

usage()
{
	error("usage: wicon [-prielqsz] [-x <n>] [-y <n>] [-w <n>] [-h <n>]\
             [-m <n>] [<sequence>]\n");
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



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if error or NULL pointer, otherwise the binary value.
 */

int
cnvarg(s)
Register char	*s;
{
	Register int	val;		/* returned value */

	if (s == NULL) {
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



/*
 * Display an integer as a decimal number on the standard output.
 */

inttoasc(val)
Register int	val;	/* value to display */
{
	Register char	*cp;
	char		buf[3*sizeof(int)+1];

	cp = &buf[3*sizeof(int)];
	*cp = '\n';
	do {
		*--cp = val % 10 + '0';
	} while ((val /= 10) > 0);
	write(STDOUT, cp, &buf[3*sizeof(int)+1] - cp);

	return;
}	/* end of inttoasc() */
