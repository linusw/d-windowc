/* rdparam.c */

/*
 * This function reads screen parameters from the parameter file.
 */

/* 1986-05-23, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	gc_rdpar()
 *	getval()
 *	rdskip()
 *	rdchar()
 */

#include	<grphcard.h>
#include	"../h/defs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * The size of the file read buffer.
 */
#define		FBUFSZ		128

/*
 * Global variables local to this file.
 */
static	char	Buf[FBUFSZ];	/* file read buffer */
static	char	*Bufp;		/* pointer to next character in buffer */
static	int	Bufcnt;		/* number of characters left in buffer */



/*
 * Get the values of all the parameters.
 * Returns a non-zero value if any error.
 */

int
gc_rdpar(fd, edp)
Register	int	fd;	/* file descriptor of input file */
Register struct	extdata	*edp;	/* pointer to external parameters */
{
	Register int	c;	/* read character */

	Bufcnt = 0;

	/*
	 * Read all the values.
	 */
	if (getval(fd, &edp->ed_hsr) != 0 || getval(fd, &edp->ed_hdr) != 0 ||
	    getval(fd, &edp->ed_vsr) != 0 || getval(fd, &edp->ed_vdr) != 0 ||
	    getval(fd, &edp->ed_rsm) != 0 || getval(fd, &edp->ed_xorg) != 0 ||
	    getval(fd, &edp->ed_yorg) != 0 || getval(fd, &edp->ed_xsiz) != 0 ||
	    getval(fd, &edp->ed_ysiz) != 0) {
		return(1);	/* error */
	}

	/*
	 * Check that we are at the end of the file.
	 */
	while ((c = rdskip(fd)) == ' ' || c == '\t' || c == '\n')
		;
	if (c != 0) {
		return(1);
	}

	edp->ed_xorg &= ~(PIXWORD - 1);
	edp->ed_xsiz &= ~(PIXWORD - 1);

	/*
	 * Check that the origin and the size are OK.
	 */
	if (edp->ed_xsiz == 0 || edp->ed_ysiz == 0  ||
	    edp->ed_xorg + edp->ed_xsiz > VWIDTH ||
	    edp->ed_yorg + edp->ed_ysiz > VHEIGHT) {
		return(1);
	}

	return(0);
}	/* end of gc_rdpar() */



/*
 * Read one value from the parameter file.
 * A non-zero value is returned if error.
 */

static int
getval(fd, valp)
Register int	fd;	/* file descriptor of parameter file */
unsigned short	*valp;	/* where to put the value */
{
	Register int	val;	/* value accumulator */
	Register int	c;	/* read character */

	/*
	 * Skip blanks.
	 */
	while ((c = rdskip(fd)) == ' ' || c == '\t' || c == '\n')
		;

	/*
	 * Read the value.
	 */
	val = 0;
	while (c >= '0' && c <= '9') {
		val = 10 * val + c - '0';
		c = rdskip(fd);
	}

	if (c != ' ' && c != '\t' && c != '\n') {
		return(1);	/* error */
	}
	*valp = val;

	return(0);
}	/* end of getval() */



/*
 * This function reads one character. It skips all comments, i.e. when a '#'
 * character is encountered it skips to the end of the line (or end of file).
 */

static int
rdskip(fd)
int	fd;	/* file descriptor for input file */
{
	Register int	c;	/* read character */

	if ((c = rdchar(fd)) == '#') {
		while ((c = rdchar(fd)) != 0 && c != '\n')
			;
	}

	return(c);
}	/* end of rdskip() */



/*
 * Buffered file read. Returns zero if error or end of file.
 */

static int
rdchar(fd)
int	fd;	/* file descriptor of input file */
{
	if (Bufcnt <= 0) {
		if ((Bufcnt = read(fd, &Buf[0], FBUFSZ)) <= 0) {
			return(0);
		}
		Bufp = &Buf[0];
	}
	Bufcnt--;

	return(*Bufp++);
}	/* end of rdchar() */
