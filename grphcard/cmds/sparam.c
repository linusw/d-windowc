/* sparam.c */

/*
 * This file contains a command which is used to create a file containing
 * screen parameters which is used by programs initializing the graphic
 * card.
 */

/* 1986-05-27, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Various constants.
 */
#define		NULL		0	/* null pointer */
#define		STDIN		0	/* standard input */
#define		STDOUT		1	/* standard output */
#define		STDERR		2	/* standard error output */
#define		FILEMODE	0644	/* mode for output file */
#define		NPARA		9	/* number of parameters in file */
#define		PARALEN		10	/* max length of one parameter */

/*
 * Codes for the different screen types.
 */
#define		UNKNOWN		0	/* unknown screen type */
#define		NOTHING		1	/* no screen type given */
#define		OTHER		2	/* another screen */
#define		CM1457A		3	/* the Hitachi CM1457A */
#define		CM1588A		4	/* the Hitachi CM1588A */
#define		CM2073A		5	/* the Hitachi CM2073A */
#define		CM8873		6	/* the Philips CM8873 */

/*
 * The contents of the files for known screen types.
 */
#define	S_CM1457A	"# Hitachi CM1457A\n29708\n2907\n514\n8194\n0\n0\n288\n648\n480\n"
#define	S_CM1588A	"# Hitachi CM1588A\n18180\n1848\n807\n8454\n0\n0\n0\n1024\n768\n"
#define	S_CM2073A	"# Hitachi CM2073A\n19719\n2616\n804\n7686\n0\n0\n0\n1024\n768\n"
#define	S_CM8873	"# Philips CM8873\n28171\n2644\n534\n5122\n0\n0\n0\n759\n512\n"

/*
 * Structure used to hold the name of a screen together with its internally
 * used code.
 */
struct	scrtype {
	char	*st_name;	/* the name of the screen */
	int	st_code;	/* internal code representing the screen */
};

/*
 * Global variables.
 */
char	*Cmdname;		/* the name of this command */

struct	scrtype	Types[] = {	/* array containing different screen types */
	"cm1457a", CM1457A,
	"cm1588a", CM1588A,
	"cm2073a", CM2073A,
	"cm8873", CM8873,
	"other", OTHER,
	NULL, 0
};

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* command argument count */
char	**argv;		/* pointer to command arguments */
{
	Register char	*cp;	/* pointer to file contents */
	Register char	*mtp;	/* monitor type */
	Register char	*fnp;	/* output file name */
	Register int	fd;	/* output file descriptor */
	Register int	size;	/* size of output file */
	char		*getpara();

	/*
	 * Decode the arguments.
	 */
	Cmdname = *argv;
	mtp = NULL;
	fnp = NULL;
	if (argc > 1) {
		while ((cp = *++argv) != NULL) {
			if (*cp == '-' && *(cp + 1) == 's' && *(cp + 2) == '\0') {
				if (mtp != NULL || (mtp = *++argv) == NULL) {
					usage();
				}
			}
			else {
				if (fnp != NULL) {
					usage();
				}
				fnp = cp;
			}
		}
	}
	if (fnp == NULL) {
		usage();
	}

	/*
	 * Get the screen type and take appropriate action.
	 */
	switch (screentype(mtp)) {

	case NOTHING:		/* just a newline */
		error("no output file created\n");
		exit(0);

	case OTHER:		/* the user wants to enter his own parameters */
		if ((cp = getpara()) == NULL) {
			exit(1);	/* error */
		}
		break;

	case CM1457A:		/* the Hitachi CM1457A screen */
		cp = S_CM1457A;
		break;

	case CM1588A:		/* the Hitachi CM1588A screen */
		cp = S_CM1588A;
		break;

	case CM2073A:		/* the Hitachi CM2073A screen */
		cp = S_CM2073A;
		break;

	case CM8873:		/* the Philips CM8873 screen */
		cp = S_CM8873;
		break;

	case UNKNOWN:		/* unknown screen type */
		errout("unknown screen type\n");
	}

	/*
	 * Output the parameters to the file.
	 */
	if ((fd = creat(fnp, FILEMODE)) < 0) {
		errout("failed to create the output file\n");
	}
	size = strlen(cp);
	if (write(fd, cp, size) != size) {
		errout("failed to write the output file\n");
	}

	/*
	 * Everything went OK, exit.
	 */
	exit(0);
}	/* end of main() */



/*
 * This function returnes the internal code for the desired screen.
 */

int
screentype(mtp)
Register char	*mtp;		/* pointer to monitor name */
{
	Register struct	scrtype	*stp;	/* pointer into array of known screens */
	char			*getline();

	if (mtp == NULL) {
		display("Choose one of - ");
		stp = &Types[0];
		while (stp->st_name != NULL) {
			display((stp++)->st_name);
			if (stp->st_name != NULL) {
				display(", ");
			}
		}
		display("\nScreen type: ");
		mtp = getline();
	}
	if (*mtp == '\0') {
		return(NOTHING);	/* empty input */
	}
	stp = &Types[0];
	while (stp->st_name != NULL) {
		if (strcmp(mtp, stp->st_name) == 0) {
			return(stp->st_code);
		}
		stp++;
	}

	/*
	 * An unknown screen type was entered.
	 */
	return(UNKNOWN);
}	/* end of screentype() */



/*
 * Get all the parameters when the choice "other" has been chosen.
 * A pointer to a string containing the entered parameters is returned.
 * A null pointer is returned if any error.
 */

char *
getpara()
{
	Register char	*cp;		/* pointer to entered line */
	Register char	*pbp;		/* pointer into parameter buffer */
	Register char	*cpstart;	/* start of entered line */
	Register char	**cpp;		/* pointer to question array */
	Register int	cnt;		/* counter */
	static	 char	parabuf[NPARA*(PARALEN+1)+1];
	static	 char	*questions[] = {
		"Value of the HSR register of the ACRTC:  ",
		"Value of the HDR register of the ACRTC:  ",
		"Value of the VSR register of the ACRTC:  ",
		"Value of the VDR register of the ACRTC:  ",
		"Raster scan mode (the RSM field of OMR): ",
		"X pixel coordinate for initial origin:   ",
		"Y pixel coordinate for initial origin:   ",
		"Width of the screen in units of pixels:  ",
		"Height of the screen in units of pixels: "
	};

	cpp = &questions[0];
	pbp = &parabuf[0];
	cnt = NPARA;
	do {
		display(*cpp++);
		cpstart = cp = getline();
		do {
			if (cp - cpstart >= PARALEN || *cp < '0' || *cp > '9') {
				error("illegal input\n");
				return((char *)NULL);
			}
			*pbp++ = *cp++;
		} while (*cp != '\0');
		*pbp++ = '\n';
	} while (--cnt > 0);

	return(&parabuf[0]);
}	/* end of getpara() */



/*
 * This function reads one line from the standard input and returns a pointer
 * to the null-terminated line.
 * Leading and trailing blanks are removed and uppercase letters are converted
 * to lowercase.
 */

char *
getline()
{
	Register char	*cp;		/* pointer into collected line */
	char		c;		/* read character */
	static	 char	linebuf[128];	/* line buffer */

	if (read(STDIN, &c, 1) != 1) {
		goto eof;
	}
	while (c == ' ' || c == '\t') {
		if (read(STDIN, &c, 1) != 1) {
			goto eof;
		}
	}
	cp = &linebuf[0];
	while (c != '\n') {
		if (cp < &linebuf[128-1]) {
			if (c >= 'A' && c <= 'Z') {
				c += 'a' - 'A';
			}
			*cp++ = c;
		}
		if (read(STDIN, &c, 1) != 1) {
			goto eof;
		}
	}
	while (--cp >= &linebuf[0] && (*cp == ' ' || *cp == '\t'))
		;
	*++cp = '\0';

	return(&linebuf[0]);

eof:		/* come here if end of file */
	linebuf[0] = '\0';
	return(&linebuf[0]);
}	/* end of getline() */



/*
 * Write a string to the standard output.
 */

display(s)
char	*s;	/* string to write */
{
	write(STDOUT, s, strlen(s));
	return;
}	/* end of display() */



/*
 * Write the correct syntax to the standard error output and then exit.
 */

usage()
{
	errdisp("usage: ");
	if (Cmdname == NULL) {
		errdisp("sparam");
	}
	else {
		errdisp(Cmdname);
	}
	errdisp(" [-s screen-type] outfile\n");
	exit(1);
}	/* end of usage() */



/*
 * Write the command name followed by an error message to the standard error
 * output and then exit.
 */

errout(s)
char	*s;	/* error message */
{
	error(s);
	exit(1);
}	/* end of errout() */



/*
 * Write the command name followed by an error message to the standard error
 * output.
 */

error(s)
char	*s;	/* error message */
{
	if (Cmdname != NULL) {
		errdisp(Cmdname);
		errdisp(": ");
	}
	errdisp(s);

	return;
}	/* end of error() */



/*
 * Write a string to the standard error output.
 */

errdisp(s)
char	*s;	/* string to write */
{
	write(STDERR, s, strlen(s));
	return;
}	/* end of errdisp() */



/*
 * Avoid a lot of code to be loaded from the C library.
 */

exit(stat)
int	stat;		/* exit status */
{
	_exit(stat);
}	/* end of exit() */
