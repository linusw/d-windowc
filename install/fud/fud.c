/* fud.c */

/*
 * This program is intended to be used to update system files during
 * installation of new program packages.
 *
 * Syntax:
 *	fud [-c] [-s <c>] [-f <n>] [-a <string>] [-b <string>] <line> <file>
 */

/* 1987-05-05, Peter Andersson, Diab Data AB */

#include	<stdio.h>
#include	<fcntl.h>
#include	<sys/types.h>
#include	<sys/stat.h>

#define		NO		0
#define		YES		1
#define		OK		0
#define		ERROR		1
#define		EQUAL		0
#define		NOTEQUAL	1

#define		BITPOS(x)	(1 << (x))
#define		CHNG_OPT	BITPOS(0)	/* change option */

#define		DFLTNAME	"fud"		/* default program name */

char	*Progname;	/* name of this program */



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointers to arguments */
{
	int		opts;		/* option flags */
	int		separator;	/* field separator character */
	int		fieldno;	/* significant field */
	int		i;		/* various uses */
	int		lineno;		/* line number */
	int		flineno;	/* field line number */
	int		alineno;	/* after line number */
	int		blineno;	/* before line number */
	char		*line;		/* pointer to new line */
	char		*file;		/* pointer to file to update */
	char		*after;		/* pointer to field to put the string after */
	char		*before;	/* pointer to field to put the string before */
	char		*cp;		/* various uses */
	char		*fieldp;	/* pointer to significant field */
	char		*tmpnam;	/* temporary file name */
	FILE		*fpin;		/* input file pointer */
	FILE		*fpout;		/* output file pointer */
	struct	stat	statbuf;	/* used to stat old file */
	char		*mktemp();
	char		*getline();
	void		putline();

	if ((Progname = *argv) == NULL) {
		Progname = DFLTNAME;
		usage();
	}
	else {

		/*
		 * Decode the arguments.
		 */
		opts = 0;
		separator = ':';
		fieldno = 1 - 1;
		line = NULL;
		file = NULL;
		after = NULL;
		before = NULL;
		while ((cp = *++argv) != NULL) {
			if (*cp == '-') {
				if (*++cp != '-') {
					while (*cp != '\0') {
						switch (*cp++) {
						case 'a':	/* after option */
							if (*cp == '\0') {
								if ((cp = *++argv) == NULL ||
								    *cp == '\0') {
									usage();
								}
							}
							after = cp;
							before = NULL;
							while (*++cp != '\0')
								;
							break;
						case 'b':	/* before option */
							if (*cp == '\0') {
								if ((cp = *++argv) == NULL ||
								    *cp == '\0') {
									usage();
								}
							}
							before = cp;
							after = NULL;
							while (*++cp != '\0')
								;
							break;
						case 'c':	/* change option */
							opts |= CHNG_OPT;
							break;
						case 'f':	/* field number */
							if (*cp == '\0') {
								if ((cp = *++argv) == NULL) {
									usage();
								}
							}
							if ((fieldno = asctoint(cp) - 1) < 0) {
								usage();
							}
							while (*cp != '\0') {
								cp++;
							}
							break;
						case 's':	/* separator character */
							if (*cp == '\0') {
								if ((cp = *++argv) == NULL) {
									usage();
								}
							}
							if (*cp == '\0' || *(cp + 1) != '\0') {
								usage();
							}
							separator = *cp++;
							break;
						default:
							usage();
						}
					}
					continue;
				}
			}
			if (line == NULL) {
				line = cp;
			}
			else if (file == NULL) {
				file = cp;
			}
			else {
				usage();
			}
		}
	}
	if (file == NULL) {
		usage();
	}

	/*
	 * Find the field which determines which line in the file that shall
	 * be replaced.
	 */
	fieldp = line;
	if (fieldno > 0) {
		i = fieldno;
		while (*fieldp != '\0') {
			if (*fieldp == separator) {
				i--;
				if (i == 0) {
					fieldp++;
					break;
				}
			}
			fieldp++;
		}
	}
	if (*fieldp == '\0') {
		fprintf(stderr, "%s: field %d does not exist\n", Progname, fieldno);
		return(1);
	}
	if (after != NULL && strcmp(after, fieldp) == 0) {
		fprintf(stderr, "%s: the field is the same as the -a option string\n", Progname);
		return(1);
	}
	if (before != NULL && strcmp(before, fieldp) == 0) {
		fprintf(stderr, "%s: the field is the same as the -b option string\n", Progname);
		return(1);
	}

	/*
	 * Pass 1. Read the file and find the line numbers of the significant
	 * lines.
	 */
	lineno = 1;
	alineno = 0;
	blineno = 0;
	flineno = 0;

	/*
	 * Open the existing file.
	 */
	if ((fpin = fopen(file, "r")) == NULL) {
		fprintf(stderr, "%s: failed to open \"%s\"\n", Progname, file);
		return(1);
	}

	/*
	 * Read the lines one by one from the old file.
	 */
	clearerr(fpin);
	while ((cp = getline(fpin)) != NULL) {
		if (before != NULL && blineno == 0) {
			if (fieldcmp(cp, before, separator, fieldno) == EQUAL) {
				blineno = lineno;
			}
		}
		if (after != NULL) {
			if (fieldcmp(cp, after, separator, fieldno) == EQUAL) {
				alineno = lineno;
			}
		}
		if (fieldcmp(cp, fieldp, separator, fieldno) == EQUAL) {
			flineno = lineno;
		}
		lineno++;
	}

	/*
	 * Make sure that we have come to the end of the file and not
	 * got a read error.
	 */
	if (ferror(fpin) != 0 || feof(fpin) == 0) {
		fprintf(stderr, "%s: error while reading \"%s\"\n", Progname, file);
		return(1);
	}
	if (fclose(fpin) != 0) {
		(void)fprintf(stderr, "%s: failed to close (?) \"%s\"\n", Progname, file);
		(void)unlink(tmpnam);
		return(1);
	}

	/*
	 * Pass two. Modify the existing file.
	 *
	 * Get the status of the old file so the new one gets the same mode,
	 * uid, and gid.
	 */
	if (stat(file, &statbuf) < 0) {
		fprintf(stderr, "%s: failed to stat \"%s\"\n", Progname, file);
		return(1);
	}

	/*
	 * Make a temporary filename.
	 */
	tmpnam = mktemp("/tmp/fudXXXXXX");

	/*
	 * Open the existing file and create the new one.
	 */
	if ((fpin = fopen(file, "r")) == NULL) {
		fprintf(stderr, "%s: failed to open \"%s\"\n", Progname, file);
		return(1);
	}
	if ((fpout = fopen(tmpnam, "w")) == NULL) {
		fprintf(stderr, "%s: failed to create \"%s\"\n", Progname, tmpnam);
		return(1);
	}

	/*
	 * Copy the lines while modifying.
	 */
	clearerr(fpin);
	clearerr(fpout);
	if (before != NULL && blineno == 0) {
		putline(fpout, line);
	}
	lineno = 1;
	while ((cp = getline(fpin)) != NULL) {
		if (before != NULL) {
			if (blineno == lineno) {
				putline(fpout, line);
			}
			if (flineno != lineno) {
				putline(fpout, cp);
			}
		}
		else if (after != NULL) {
			if (flineno != lineno) {
				putline(fpout, cp);
			}
			if (alineno == lineno) {
				putline(fpout, line);
			}
		}
		else {
			if (flineno == lineno && (opts & CHNG_OPT)) {
				cp = line;
			}
			putline(fpout, cp);
		}
		lineno++;
	}
	if ((after != NULL && alineno == 0) || (after == NULL && before == NULL && flineno == 0)) {
		putline(fpout, line);
	}

	/*
	 * Make sure that we have come to the end of the file and not
	 * got a read error.
	 */
	if (ferror(fpin) != 0 || feof(fpin) == 0) {
		fprintf(stderr, "%s: error while reading \"%s\"\n", Progname, file);
		return(1);
	}
	if (fclose(fpin) != 0) {
		(void)fprintf(stderr, "%s: failed to close (?) \"%s\"\n", Progname, file);
		(void)unlink(tmpnam);
		return(1);
	}

	/*
	 * Make sure that we did not got a write error while writing
	 * the new file.
	 */
	if (ferror(fpout) != 0) {
		fprintf(stderr, "%s: error while writing \"%s\"\n", Progname, tmpnam);
		(void)fclose(fpout);
		(void)unlink(tmpnam);
		return(1);
	}
	if (fclose(fpout) != 0) {
		(void)fprintf(stderr, "%s: failed to close (?) \"%s\"\n", Progname, tmpnam);
		(void)unlink(tmpnam);
		return(1);
	}

	if (after == NULL && before == NULL && flineno != 0 && (opts & CHNG_OPT)) {

		/*
		 * No changes were necessary, remove the temporary file.
		 */
		(void)unlink(tmpnam);
	}
	else {

		/*
		 * Unlink the old file.
		 */
		 if (unlink(file) < 0) {
		 	(void)fprintf(stderr, "%s: cannot unlink \"%s\"\n", Progname, file);
		 	(void)unlink(tmpnam);
		 	return(1);
		}

		/*
		 * Change the name of the new temporary file to the name of
		 * the old file.
		 */
		if (link(tmpnam, file) < 0) {
			if (copy(tmpnam, file) != OK) {
				(void)fprintf(stderr, "%s: cannot move \"%s\" to \"%s\"\n",
				              Progname, tmpnam, file);
				return(1);
			}
		}

		/*
		 * Unlink the temporary file and change mode, uid, and gid on
		 * the new file.
		 */
		(void)unlink(tmpnam);
		(void)chmod(file, (int)statbuf.st_mode);
		(void)chown(file, (int)statbuf.st_uid, (int)statbuf.st_gid);
	}

	return(0);
}	/* main() */



/*
 * Write the correct syntax to the standard error output and then exit.
 */

usage()
{
	fprintf(stderr, "usage: %s  [-c] [-s <c>] [-f <n>] <line> <file>\n", Progname);
	exit(1);
}	/* usage() */



/*
 * Copy the source file to the destination file. Returns OK if no errors,
 * otherwise ERROR.
 */

int
copy(snamp, dnamp)
char	*snamp;		/* pointer to source file name */
char	*dnamp;		/* pointer to destination file name */
{
	int	fdin;		/* file descriptor, source */
	int	fdout;		/* file descriptor, destination */
	int	cnt;		/* character count */
	char	buf[512];	/* copy buffer */

	if ((fdin = open(snamp, O_RDONLY)) < 0) {
		return(ERROR);
	}
	if ((fdout = open(dnamp, O_WRONLY | O_CREAT | O_TRUNC, 0644)) < 0) {
		(void)close(fdin);
		return(ERROR);
	}
	while ((cnt = read(fdin, &buf[0], 512)) > 0) {
		if (write(fdout, &buf[0], cnt) != cnt) {
			cnt = -1;
			break;
		}
	}
	(void)close(fdin);
	(void)close(fdout);
	if (cnt < 0) {
		(void)unlink(dnamp);
		return(ERROR);
	}

	return(OK);
}	/* copy() */



/*
 * Convert a non-negative ASCII decimal number to binary. Returns a negative
 * number if error.
 */

int
asctoint(s)
char	*s;	/* pointer to decimal number */
{
	int	val;	/* to hold binary value */

	val = 0;
	do {
		if (*s < '0' || *s > '9') {
			return(-1);
		}
		val = 10 * val + *s++ - '0';
	} while (*s != '\0');

	return(val);
}	/* asctoint() */



/*
 * Get one line of input from the specified file. The newline at the end of
 * the line is replaced by a null character.
 * A pointer to the line is returned or a null pointer if end of file, error,
 * or memory allocation error.
 */

char *
getline(fp)
FILE	*fp;		/* file pointer */
{
	int		c;		/* read character */
	int		len;		/* remaining length of buffer */
	char		*cp;		/* pointer into buffer */
	static	char	*lp = NULL;	/* pointer to line buffer */
	static	int	llen;		/* total length of buffer */
	char		*malloc();
	char		*realloc();

	if (lp == NULL) {
		if ((lp = malloc(512)) == NULL) {
			return(NULL);
		}
		llen = 512;
	}
	cp = lp;
	len = llen;
	do {
		if ((c = getc(fp)) == EOF) {
			return(NULL);
		}
		if (len == 0) {
			if ((lp = realloc(lp, llen + 512)) == NULL) {
				return(NULL);
			}
			cp = lp + llen;
			llen += 512;
			len = 512;
		}
		*cp++ = c;
		len--;
	} while (c != '\n');
	*(cp - 1) = '\0';

	return(lp);
}	/* getline() */



/*
 * Write one line to the specified file. The line shall be terminated by
 * a null character, which is replaced by a newline by this routine.
 */

void
putline(fp, lp)
FILE	*fp;	/* file pointer */
char	*lp;	/* pointer to line */
{
	while (*lp != '\0') {
		putc(*lp, fp);
		lp++;
	}
	putc('\n', fp);

	return;
}	/* putline() */



/*
 * Compare the specified field in a string with a "field string". If the
 * field and the "field string" are equal, EQUAL is returned, else NOTEQUAL.
 */

int
fieldcmp(cp, fieldp, separator, fieldno)
char	*cp;		/* string containing field */
char	*fieldp;	/* pointer to "field string" */
int	separator;	/* field separator string */
int	fieldno;	/* field number */
{
	while (fieldno > 0 && *cp != '\0') {
		if (*cp == separator) {
			fieldno--;
		}
		cp++;
	}
	if (*cp != '\0') {
		while (*cp == *fieldp && *cp != '\0' && *cp != separator) {
			cp++;
			fieldp++;
		}
		if ((*cp == '\0' || *cp == separator) && (*fieldp == '\0' || *fieldp == separator)) {
			return(EQUAL);
		}
	}

	return(NOTEQUAL);
}	/* fieldcmp() */
