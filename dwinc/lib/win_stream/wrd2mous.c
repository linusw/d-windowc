/* wrd2mous.c */

/*
 * Read the mouse position and button status on the specified window stream.
 * Separate window streams are specified for input and output.
 * The 'type' argument determines the desired type of mouse read request:
 *	type = 0: Immediately return the position and mouse button status.
 *	type = 1: Return when the position or the button status has changed.
 *	type = 2: Return when the button status has changed.
 * Returns 0 if no errors or WEOF if error or end of file.
 */

/* 1986-10-30, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wrd2mous(wpin, wpout, type, xp, yp, buttonp)
Register WINDOW	*wpin;		/* input window stream pointer */
Register WINDOW	*wpout;		/* output window stream pointer */
int		type;		/* type of mouse read request (0, 1, or 2) */
int		*xp;		/* x coordinate destination */
int		*yp;		/* y coordinate destination */
int		*buttonp;	/* button status destination */
{
	Register int	c;		/* read character */
	Register int	tmp;		/* temporary */
	Register int	ten;		/* the constant 10 */
	static	 char	*escseq[] = {
		"\033:2n",
		"\033:7M",
		"\033:8M"
	};

	/*
	 * Write the request to the window stream.
	 */
	wputstr(wpout, escseq[type]);
	wflush(wpout);

	/*
	 * Read the report.
	 */
	ten = 10;
	c = wgetc(wpin);
	while (c != WEOF) {
		while (c != ESC && c != WEOF) {
			c = wgetc(wpin);
		}
		if (c == ESC && (c = wgetc(wpin)) == ':') {
			tmp = 0;
			while ((c = wgetc(wpin)) >= '0' && c <= '9') {
				tmp = MULTIPLY(tmp, ten) + c - '0';
			}
			if (c == ';') {
				*xp = tmp;
				tmp = 0;
				while ((c = wgetc(wpin)) >= '0' && c <= '9') {
					tmp = MULTIPLY(tmp, ten) + c - '0';
				}
				if (c == ';') {
					*yp = tmp;
					if ((c = wgetc(wpin)) >= '0' && c <= '3') {
						*buttonp = c - '0';
						if ((c = wgetc(wpin)) == MOUSREP) {
							return(0);
						}
					}
				}
			}
		}
	}

	return(WEOF);
}	/* end of wrd2mous() */
