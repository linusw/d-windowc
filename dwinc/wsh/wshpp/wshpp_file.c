/* wshpp_file.c */

/*
 * This file contains routines to read the input text file for the window
 * shell preprocessor - wshpp.
 */

/* 1986-08-21, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	creadchar()
 *	backchar()
 *	skipeoln()
 *	nreadchar()
 *	readchar()
 */

#include	<dwinc.h>
#include	"../h/wsh.h"
#include	"wshpp_defs.h"
#include	"wshpp_type.h"
#include	"wshpp_glbl.h"

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS

#define		PUTBACK		16	/* max number of characters possibe to put back */
#define		INBUFSIZE	512	/* size of input buffer */

/*
 * Global variables local to this file.
 */
static	char	Inbuf[PUTBACK+INBUFSIZE];	/* input buffer */
static	char	*Inbufp;			/* pointer to next char to read */
static	int	Count = 0;			/* # of chars left in input buffer */



/*
 * This function returns the next character from the input file. It
 * automatically skips escaped newlines and comments.
 * EOFILE is returned if end of file or error.
 */

int
creadchar()
{
	Register int	c;		/* read character */
	Register int	nesting;	/* comment nesting depth */

	while ((c = nreadchar()) == '/') {
		if ((c = nreadchar()) != '*') {
			backchar(c);
			c = '/';
			break;
		}
		else {

			/*
			 * Skip comment.
			 */
			nesting = 1;
			while (nesting > 0 && c != EOFILE) {
				if ((c = nreadchar()) == '*') {
					if ((c = nreadchar()) == '/') {
						nesting--;
					}
					else {
						backchar(c);
					}
				}
				else if (c == '/') {
					if ((c = nreadchar()) == '*') {
						nesting++;
					}
					else {
						backchar(c);
					}
				}
			}
		}
	}

	return(c);
}	/* end of creadchar() */



/*
 * This function puts a character back on the input buffer. Max. PUTBACK
 * characters can be put back.
 */

backchar(c)
int	c;		/* character to put back */
{
	if (c != EOFILE) {
		*--Inbufp = c;
		Count++;
		if (c == '\n') {
			Glbl.lineno--;
		}
	}

	return;
}	/* end of backchar() */



/*
 * Skip until the end of the current line. It is arranged so that the next
 * time a read is done it returns a newline.
 */

skipeoln()
{
	int	c;

	while ((c = creadchar()) != '\n' && c != EOFILE)
		;
	backchar(c);

	return;
}	/* end of skipeoln() */



/*
 * This function returns the next character from the input file. It
 * automatically skips escaped newlines.
 * EOFILE is returned if end of file or error.
 */

static int
nreadchar()
{
	Register int	c;	/* read character */

	while ((c = readchar()) == '\\') {
		if ((c = readchar()) != '\n') {
			backchar(c);
			c = '\\';
			break;
		}
	}

	return(c);
}	/* end of nreadchar() */



/*
 * Read the next character from the file. Returns EOFILE if end of file or
 * error.
 */

static int
readchar()
{
	int		c;		/* read character */
	static	int	eof = NO;	/* end of file flag */

	if (Count <= 0) {
		if (eof != NO || (Count = read(Glbl.inputfd, &Inbuf[PUTBACK], INBUFSIZE)) <= 0) {
			eof = YES;
			return(EOFILE);
		}
		Inbufp = &Inbuf[PUTBACK];
	}
	Count--;
	if ((c = *Inbufp++ & CMASK) == '\n') {
		Glbl.lineno++;		/* next line */
	}

	return(c);
}	/* end of readchar() */
