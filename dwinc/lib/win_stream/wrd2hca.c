/* wrd2hca.c */

/*
 * Read the haircross area on the specified window stream. Separate window
 * streams are specified for input and output.
 * Returns 0 if no errors or WEOF if error or end of file.
 */

/* 1987-10-07, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wrd2hca(wpin, wpout, xp, yp, wdp, htp)
Register WINDOW	*wpin;		/* window input stream pointer */
WINDOW		*wpout;		/* window output stream pointer */
int		*xp;		/* origin - x */
int		*yp;		/* origin - y */
int		*wdp;		/* width */
int		*htp;		/* height */
{
	Register int	c;		/* read character */
	Register int	tmp;		/* temporary */
	Register int	ten;		/* the constant 10 */

	/*
	 * Write the request to the window stream.
	 */
	wputstr(wpout, "\033:4n");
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
			*xp = tmp;
			if (c == ';') {
				tmp = 0;
				while ((c = wgetc(wpin)) >= '0' && c <= '9') {
					tmp = MULTIPLY(tmp, ten) + c - '0';
				}
				*yp = tmp;
				if (c == ';') {
					tmp = 0;
					while ((c = wgetc(wpin)) >= '0' && c <= '9') {
						tmp = MULTIPLY(tmp, ten) + c - '0';
					}
					*wdp = tmp;
					if (c == ';') {
						tmp = 0;
						while ((c = wgetc(wpin)) >= '0' && c <= '9') {
							tmp = MULTIPLY(tmp, ten) + c - '0';
						}
						*htp = tmp;
						if (c == HCROSSREP) {
							return(0);
						}
					}
				}
			}
		}
	}

	return(WEOF);
}	/* end of wrd2hca() */
