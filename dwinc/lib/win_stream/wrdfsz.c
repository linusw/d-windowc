/* wrdfsz.c */

/*
 * Read the font size on the specified window stream.
 * Returns 0 if no errors or WEOF if error or end of file.
 */

/* 1986-11-09, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wrdfsz(wp, xszp, yszp)
Register WINDOW	*wp;		/* window stream pointer */
int		*xszp;		/* x size destination */
int		*yszp;		/* y size destination */
{
	Register int	c;		/* read character */
	Register int	tmp;		/* temporary */
	Register int	ten;		/* the constant 10 */

	/*
	 * Write the request to the window stream.
	 */
	wputstr(wp, "\033:3n");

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
			while ((c = wgetc(wp)) >= '0' && c <= '9')
				;
			if (c == ';') {
				while ((c = wgetc(wp)) >= '0' && c <= '9')
					;
				if (c == ';') {
					tmp = 0;
					while ((c = wgetc(wp)) >= '0' && c <= '9') {
						tmp = MULTIPLY(tmp, ten) + c - '0';
					}
					if (c == ';') {
						*xszp = tmp;
						tmp = 0;
						while ((c = wgetc(wp)) >= '0' && c <= '9') {
							tmp = MULTIPLY(tmp, ten) + c - '0';
						}
						*yszp = tmp;
						if (c == ';') {
							while ((c = wgetc(wp)) >= '0' && c <= '9')
								;
							if (c == ';') {
								while ((c = wgetc(wp)) >= '0' && c <= '9')
									;
								if (c == WINREP) {
									return(0);
								}
							}
						}
					}
				}
			}
		}
	}

	return(WEOF);
}	/* end of wrdfsz() */
