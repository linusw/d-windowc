/* ckascii.c */

/*
 * This program checks that all the files specified as arguments are ASCII
 * files.
 * An ASCII file must not contain any other characters than ' ' - '~', tab,
 * or newline and it must end with a newline.
 */

/* 1986-10-22, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#define		OK		0		/* OK exit status */
#define		CANTOPEN	(1 << 0)	/* cannot open file */
#define		ILLCHAR		(1 << 1)	/* illegal character */
#define		CANTREAD	(1 << 2)	/* failed to read file */
#define		NONL		(1 << 3)	/* not a newline at the end */

#define		RDBUFSZ		4096		/* read buffer size */

char	Rdbuf[RDBUFSZ];				/* read buffer */

main(argc, argv)
int	argc;
char	**argv;
{
	Register int	fd;		/* file descriptor */
	Register int	estat;		/* exit status */

	estat = OK;
	if (argc > 1) {
		while (*++argv != NULL) {
			fprintf(stderr, "%s - ", *argv);
			if ((fd = open(*argv, 0)) < 0) {
				fprintf(stderr, "cannot open\n");
				estat |= CANTOPEN;
			}
			else {
				estat |= ckfile(fd);
				close(fd);
			}
		}
	}

	exit(estat);
}	/* end of main() */



/*
 * Check that a file is an ASCII file.
 */

int
ckfile(fd)
Register int	fd;
{
	Register int	cnt;
	Register char	*cp;
	Register char	c;
	Register int	line;

	line = 1;
	c = '\n';
	while ((cnt = read(fd, &Rdbuf[0], RDBUFSZ)) > 0) {
		cp = &Rdbuf[0];
		do {
			if (*cp == '\n') {
				line++;
			}
			else if ((*cp < ' ' || *cp > '~') && *cp != '\t') {
				fprintf(stderr, "illegal character, line %d\n", line);
				return(ILLCHAR);
			}
			c = *cp++;
		} while (--cnt > 0);
	}

	if (cnt < 0) {
		fprintf(stderr, "failed to read\n");
		return(CANTREAD);
	}
	if (c != '\n') {
		fprintf(stderr, "does not end with a newline\n");
		return(NONL);
	}
	fprintf(stderr, "Ok\n");

	return(OK);
}	/* end of ckfile() */
