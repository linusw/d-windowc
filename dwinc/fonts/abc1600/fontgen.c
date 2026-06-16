/* fontgen.c */

/*
 * This program is used to create font files to be used by the D-WindowC
 * window handler.
 */

/* 1986-02-18, Peter Andersson, Dataindustrier DIAB AB */

#include	<dwinc.h>
#include	FONTDEF		/* file containing font definition */

#define		PROTMODE	0644	/* protection mode */
#define		STDERR		2	/* standard error output */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



main(argc, argv)
int	argc;
char	**argv;
{
	Register	int	size;	/* size of font bitmap */
	Register	int	fd;	/* file descriptor */
	Register struct	chargen	*hdp;	/* pointer to font header */

	if (argc != 2) {
		error("usage: fontgen outfile\n");
	}

	/*
	 * Check that the data in the font header is OK.
	 */
	hdp = &head;
	if (hdp->cg_xfbs <= 0 || hdp->cg_yfbs <= 0) {
		error("fontgen: the size of the font box is zero or negative\n");
	}
	if (hdp->cg_min < ' ' || hdp->cg_max > 0x7f || hdp->cg_min > hdp->cg_max) {
		error("fontgen: illegal character code range\n");
	}

	/*
	 * Compute the number of bytes which the font bitmap should contain.
	 */
	size = (hdp->cg_xfbs + sizeof(word) * 8 - 1) / (sizeof(word) * 8);
	size *= sizeof(word) * hdp->cg_yfbs;
	size *= hdp->cg_max - hdp->cg_min + 1;
	if (size < sizeof(bitmap)) {
		error("fontgen: the size of the font bitmap is too small\n");
	}
	if (size > sizeof(bitmap)) {
		error("fontgen: the size of the font bitmap is too big\n");
	}

	/*
	 * Now write the header and the bitmap to the desired file.
	 */
	if ((fd = creat(*(argv + 1), PROTMODE)) < 0) {
		error("fontgen: failed to create the output file\n");
	}
	if (write(fd, (char *)hdp, sizeof(struct chargen)) != sizeof(struct chargen) ||
	    write(fd, (char *)&bitmap[0], size) != size) {
		error("fontgen: failed to write the output file\n");
	}
	close(fd);

	/*
	 * Ready.
	 */
	_exit(0);
}	/* end of main() */



/*
 * Display an error message and then exit.
 */

error(s)
char	*s;	/* error message */
{
	write(STDERR, s, strlen(s));

	_exit(1);
}	/* end of error */
