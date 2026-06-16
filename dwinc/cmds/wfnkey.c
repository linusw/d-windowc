/* wfnkey.c */

/*
 * This command is used to program one of the top row function keys.
 *
 *	wfnkey [-cs] <key> [<string>]
 */

/* 1987-10-15, Peter Andersson, Diab Data AB */



#include	<dnix/fcodes.h>
#include	<dwincmac.h>
#include	<dwinc.h>

#define		NO		0
#define		YES		1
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
	Register int	key;		/* function key to program */
	Register int	copt;		/* c option flag */
	Register int	sopt;		/* s option flag */
	Register char	*cp;		/* used to decode command arguments */
	Register char	*str;		/* pointer to program string */
	char		*sbrk();

	/*
	 * Decode the arguments.
	 */
	copt = NO;
	sopt = NO;
	tmp = 0;
	if (argc > 0) {
		while ((cp = *++argv) != NULL) {
			if (*cp == '-' && *(cp + 1) != '-') {
				cp++;
				do {
					switch (*cp) {
					case 'c':	/* control option */
						copt = YES;
						break;
					case 's':	/* shift option */
						sopt = YES;
						break;
					default:
						usage();
					}
				} while (*++cp != '\0');
			}
			else {
				if (tmp == 0) {
					if ((key = cnvarg(cp)) < 0) {
						usage();
					}
					tmp = 1;
				}
				else if (tmp == 1) {
					if (*cp == '-') {
						cp++;
					}
					str = cp;
					tmp = 2;
				}
				else {
					usage();
				}
			}
		}
	}
	if (tmp == 0) {
		usage();
	}
	if (key < 1 || key > 20) {
		error("wfnkey: illegal key number\n");
	}

	/*
	 * Compute the length of the string.
	 */
	if (tmp == 1) {
		tmp = 0;
	}
	else {
		tmp = strlen(str);
	}

	/*
	 * Allocate space to use for the request.
	 */
	if ((int)(cp = sbrk(sizeof(struct wfnkey) + tmp)) == -1) {
		error("wfnkey: failed to allocate memory\n");
	}

	/*
	 * Convert the string and fill in the header structure.
	 */
	if (tmp > 0) {
		tmp = cnvstr(str, cp + sizeof(struct wfnkey));
	}
	((struct wfnkey *)cp)->wfn_len = tmp;
	((struct wfnkey *)cp)->wfn_key = key;
	key = WFN_N;
	if (copt == NO) {
		if (sopt != NO) {
			key = WFN_S;
		}
	}
	else {
		if (sopt == NO) {
			key = WFN_C;
		}
		else {
			key = WFN_SC;
		}
	}
	((struct wfnkey *)cp)->wfn_kstat = key;

	/*
	 * Issue the request.
	 */
	if (WINFNKEY(STDIN, cp, sizeof(struct wfnkey) + tmp) != 0) {
		error("wfnkey: failed to program the function key\n");
	}

	exit(0);
}	/* end of main() */



/*
 * Convert a string containing escaped characters.
 */

int
cnvstr(sp, dp)
Register char	*sp;	/* source pointer */
Register char	*dp;	/* destination pointer */
{
	Register int	cnt;	/* length of converted string */
	Register int	n;	/* value of octal number */
	Register int	i;	/* counter */

	cnt = 0;
	while (*sp != '\0') {
		if (*sp != '\\' || *(sp + 1) == '\0') {
			*dp = *sp++;
		}
		else {
			sp++;
			if (*sp >= '0' && *sp <= '9') {
				n = 0;
				i = 3;
				do {
					n = 8 * n + *sp++ - '0';
				} while (--i > 0 && *sp >= '0' && *sp <= '9');
				*dp = n;
			}
			else {
				switch (*sp) {
				case 'n':	/* newline */
					*dp = '\n';
					break;
				case 't':	/* tab */
					*dp = '\t';
					break;
				case 'b':	/* backspace */
					*dp = '\b';
					break;
				case 'r':	/* carriage return */
					*dp = '\r';
					break;
				case 'f':	/* formfeed */
					*dp = '\f';
					break;
				default:
					*dp = *sp;
					break;
				}
				sp++;
			}
		}
		dp++;
		cnt++;
	}

	return(cnt);
}	/* end of cnvstr() */



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if any errors, otherwise the binary value.
 */

int
cnvarg(s)
Register char	*s;	/* pointer to string to convert */
{
	Register int	val;	/* returned value */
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
	error("usage: wfnkey [-cs] <key> [<string>]\n");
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
