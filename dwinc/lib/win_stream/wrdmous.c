/* wrdmous.c */

/*
 * Read the mouse position and button status on the specified window stream.
 * The 'type' argument determines the desired type of mouse read request:
 *	type = 0: Immediately return the position and mouse button status.
 *	type = 1: Return when the position or the button status has changed.
 *	type = 2: Return when the button status has changed.
 * Returns 0 if no errors or WEOF if error or end of file.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wrdmous(wp, type, xp, yp, buttonp)
Register WINDOW	*wp;		/* window stream pointer */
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
	wputstr(wp, escseq[type]);

	/*
	 * Read the report.
	 */
	ten = 10;
	c = wgetc(wp);
	while (c != WEOF) {
		while (c != ESC && c != WEOF) {
			c = wgetc(wp);
		}
		if (c == ESC && (c = wgetc(wp)) == ':') {
			tmp = 0;
			while ((c = wgetc(wp)) >= '0' && c <= '9') {
				tmp = MULTIPLY(tmp, ten) + c - '0';
			}
			if (c == ';') {
				*xp = tmp;
				tmp = 0;
				while ((c = wgetc(wp)) >= '0' && c <= '9') {
					tmp = MULTIPLY(tmp, ten) + c - '0';
				}
				if (c == ';') {
					*yp = tmp;
					if ((c = wgetc(wp)) >= '0' && c <= '3') {
						*buttonp = c - '0';
						if ((c = wgetc(wp)) == MOUSREP) {
							return(0);
						}
					}
				}
			}
		}
	}

	return(WEOF);
}	/* end of wrdmous() */
