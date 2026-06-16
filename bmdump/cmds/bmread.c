/* bmread.c */

/*
 * Command used to read the bitmap contents of a bitmapped output device.
 * The syntax is:
 *
 *	bmread [-Vl] [-f <n>] [-x <n>] [-y <n>] [-w <n>] [-h <n>] <outfile>
 *
 * Explanation of the options (the default values are shown inside
 * paranthesis):
 *   V - Write version information to the standard error output and then
 *	 exit.
 *   l - Write the bitmap status information to the standard error output
 *	 end then exit.
 *   f - File descriptor used when requesting the bitmap (0, i.e. the
 *	 standard input).
 *   x - The x coordinate of the lower left corner of the area to read (0).
 *   y - The y coordinate of the lower left corner of the area to read (0).
 *   w - The width of the area to read (the width of the device minus x).
 *   h - The height of the area to read (the height of the device minus y).
 */

/* 1987-08-20, Peter Andersson, Diab Data AB */

#include	<fcntl.h>
#include	<bmapdump.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#define		LOBYTE(x)	((x) & 0xff)
#define		HIBYTE(x)	(((x) >> 8) & 0xff)

#define		NULL		0		/* null pointer */
#define		STDIN		0		/* standard input */
#define		STDOUT		1		/* standard output */
#define		STDERR		2		/* standard error output */

#define		FILEMODE	0666		/* file mode of ouput file */

#define		BITPOS(x)	(1 << (x))
#define		VER_OPT		BITPOS(0)	/* version option */
#define		LIST_OPT	BITPOS(1)	/* list option */
#define		WIDTH_OPT	BITPOS(2)	/* width option */
#define		HEIGHT_OPT	BITPOS(3)	/* height option */

#define		VERSION		"bmread - version 1.0"

char	*Namep;		/* command name */



/*
 * The main function.
 */

int
main(argc, argv)
int		argc;		/* argument count */
Register char	**argv;		/* pointer to arguments */
{
	int			 x;		/* x origin of area to dump */
	int			 y;		/* y origin of area to dump */
	int			 w;		/* width of area to dump */
	int			 h;		/* height of area to dump */
	int			 infd;		/* file descriptor for dump request */
	Register	int	 bsize;		/* size of bitmap dump area */
	Register	int	 fd;		/* file descriptor for output file */
	Register	int	 options;	/* options flags */
	Register	char	 *cp;		/* various uses */
	Register	char	 *filep;	/* pointer to output filename */
	Register struct	bmappar	 *bparp;	/* pointer to dump parameter header */
	struct		bmapstat bmstat;	/* used to obtain bitmap status */
	unsigned	char	 parbuf[6];	/* output file parameter buffer */
	char			 *asctoint();
	char			 *sbrk();

	/*
	 * Decode the command arguments.
	 */
	if (argc < 1) {
		Namep = "bmread";
	}
	else {
		Namep = *argv;
	}
	if (argc < 2) {
		usage();
		/*NOTREACHED*/
	}
	x = 0;
	y = 0;
	infd = STDIN;
	options = 0;
	filep = NULL;
	while ((cp = *++argv) != NULL) {
		if (*cp != '\0') {
			if (*cp != '-' || *(cp + 1) == '\0' || *(cp + 1) == '-') {
				if (*cp == '-') {
					cp++;
				}
				if (filep != NULL) {
					usage();
					/*NOTREACHED*/
				}
				filep = cp;
			}
			else {
				while (*++cp != '\0') {
					switch (*cp) {
					case 'V':	/* version option */
						options |= VER_OPT;
						break;
					case 'l':	/* list option */
						options |= LIST_OPT;
						break;
					case 'f':	/* file descriptor option */
						if (*++cp == '\0') {
							if ((cp = *++argv) == NULL) {
								usage();
								/*NOTREACHED*/
							}
						}
						if ((cp = asctoint(cp, &infd)) == NULL) {
							usage();
							/*NOTREACHED*/
						}
						break;
					case 'x':	/* lower left corner - x */
						if (*++cp == '\0') {
							if ((cp = *++argv) == NULL) {
								usage();
								/*NOTREACHED*/
							}
						}
						if ((cp = asctoint(cp, &x)) == NULL) {
							usage();
							/*NOTREACHED*/
						}
						break;
					case 'y':	/* lower left corner - y */
						if (*++cp == '\0') {
							if ((cp = *++argv) == NULL) {
								usage();
								/*NOTREACHED*/
							}
						}
						if ((cp = asctoint(cp, &y)) == NULL) {
							usage();
							/*NOTREACHED*/
						}
						break;
					case 'w':	/* width option */
						if (*++cp == '\0') {
							if ((cp = *++argv) == NULL) {
								usage();
								/*NOTREACHED*/
							}
						}
						if ((cp = asctoint(cp, &w)) == NULL) {
							usage();
							/*NOTREACHED*/
						}
						options |= WIDTH_OPT;
						break;
					case 'h':	/* height option */
						if (*++cp == '\0') {
							if ((cp = *++argv) == NULL) {
								usage();
								/*NOTREACHED*/
							}
						}
						if ((cp = asctoint(cp, &h)) == NULL) {
							usage();
							/*NOTREACHED*/
						}
						options |= HEIGHT_OPT;
						break;
					default:
						usage();
						/*NOTREACHED*/
					}
				}
			}
		}
	}

	if (options & VER_OPT) {

		/*
		 * Write the version to the standard error output.
		 */
		errmsg(VERSION);
	}
	else if (biostat(infd, &bmstat) != 0) {
		errout("bitmap status request failed\n");
	}
	else if (options & LIST_OPT) {

		/*
		 * Write the bitmap status to the standard error output.
		 */
		errmsg("Width = ");
		errint(bmstat.bs_mwidth);
		errmsg("\nHeight = ");
		errint(bmstat.bs_mheight);
		errmsg("\nBits/pixel = ");
		errint(bmstat.bs_bpp);
		errmsg("\n");
	}
	else if (filep == NULL) {
		usage();
		/*NOTREACHED*/
	}
	else {

		/*
		 * Read the bitmap from the device and write it to the
		 * specified file or the standard output.
		 */
		if ((options & WIDTH_OPT) == 0) {
			w = bmstat.bs_mwidth - x;
		}
		if ((options & HEIGHT_OPT) == 0) {
			h = bmstat.bs_mheight - y;
		}
		bsize = ((bmstat.bs_bpp - 1) / (sizeof(unsigned char) * 8) + 1) * w * h;
		if ((int)(cp = sbrk(sizeof(struct bmappar) + bsize)) == -1) {
			errout("failed to allocate memory\n");
			/*NOTREACHED*/
		}
		bparp = (struct bmappar *)cp;
		bparp->bm_xorg = x;
		bparp->bm_yorg = y;
		bparp->bm_xsz = w;
		bparp->bm_ysz = h;
		if (biodump(infd, bparp, bsize) != 0) {
			errout("bitmap dump request failed\n");
		}
		if (*filep == '\0') {
			fd = STDOUT;
		}
		else if ((fd = open(filep, O_WRONLY | O_CREAT | O_TRUNC, FILEMODE)) < 0) {
			errouts("cannot create ", filep);
			/*NOTREACHED*/
		}
		parbuf[0] = LOBYTE(w);
		parbuf[1] = HIBYTE(w);
		parbuf[2] = LOBYTE(h);
		parbuf[3] = HIBYTE(h);
		parbuf[4] = LOBYTE(bmstat.bs_bpp);
		parbuf[5] = HIBYTE(bmstat.bs_bpp);
		if (write(fd, (char *)&parbuf[0], 6 * sizeof(unsigned char)) != 6 * sizeof(unsigned char) ||
		    write(fd, cp + sizeof(struct bmappar), bsize) != bsize) {
			if (*filep != '\0') {
				unlink(filep);
			}
			errout("failed to write output file\n");
		    	/*NOTREACHED*/
		}
	}

	return(0);
}	/* end of main() */



/*
 * Write the correct syntax to the standard error output and the terminate
 * with false status.
 */

usage()
{
	errmsg("usage: ");
	errmsg(Namep);
	errmsg(" [-Vl] [-x <n>] [-y <n>] [-w <n>] [-h <n>] <outfile>\n");
	exit(1);
	/*NOTREACHED*/
}	/* end of usage() */



/*
 * Write the name of this program followed by a message and a file name to the
 * standard error output and then exit with false status.
 */

errouts(s, file)
char	*s;	/* message */
char	*file;	/* filename */
{
	errmsg(Namep);
	errmsg(": ");
	errmsg(s);
	errmsg(file);
	errmsg("\n");
	exit(1);
	/*NOTREACHED*/
}	/* end of errouts() */



/*
 * Write the name of this program followed by a message to the standard error
 * output and then exit with false status.
 */

errout(s)
char	*s;	/* message */
{
	errmsg(Namep);
	errmsg(": ");
	errmsg(s);
	exit(1);
	/*NOTREACHED*/
}	/* end of errout() */



/*
 * Write an integer as a decimal number to the standard error output.
 */

errint(val)
Register int	val;	/* value to write */
{
	Register char	*cp;			/* temporary pointer */
	char		buf[3*sizeof(int)];	/* conversion buffer */

	cp = &buf[3*sizeof(int)-1];
	*cp = '\0';
	if (val <= 0) {
		*--cp = '0';
	}
	else {
		do {
			*--cp = val % 10 + '0';
		} while ((val /= 10) > 0);
	}
	errmsg(cp);

	return;
}	/* end of errint() */



/*
 * Write a string to the standard error output.
 */

errmsg(s)
char	*s;	/* string to write */
{
	write(STDERR, s, strlen(s));
	return;
}	/* end of errmsg() */



/*
 * Convert an decimal ascii string to binary. Returns a pointer to the the
 * last digit in the number if no errors, otherwise a null pointer.
 */

char *
asctoint(cp, valp)
Register char	*cp;	/* pointer to string to convert */
int		*valp;	/* where to put the result */
{
	Register int	val;	/* converted value */

	val = 0;
	do {
		if (*cp < '0' || *cp > '9') {
			return(NULL);
		}
		val = 10 * val + *cp++ - '0';
	} while (*cp != '\0');
	*valp = val;

	return(cp - 1);
}	/* end of asctoint() */



/*
 * Exit.
 */

exit(stat)
int	stat;
{
	_exit(stat);
	/*NOTREACHED*/
}	/* end of exit() */
