/* wrd2kmous.c */

/*
 * Read the mouse position and button status or a keyboard key on the
 * specified window stream.
 * Separate window streams are specified for input and output.
 * The 'type' argument determines the desired type of mouse read request:
 *	type = 0: Immediately return the position and mouse button status.
 *	type = 1: Return when the position or the button status has changed.
 *	type = 2: Return when the button status has changed.
 * Returns 0 if a mouse change, 1 if a keyboard key, or WEOF if error or end
 * of file.
 */

/* 1988-01-12, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

/*
 * Buffer used to save the characters read if we have to "unget" them.
 */
#define		MAXREPSIZE	32

static	char	Buf[MAXREPSIZE];
static	char	*Bufp;


int
wrdkmous(wpin, wpout, type, xp, yp, buttonp)
Register WINDOW	*wpin;		/* input window stream pointer */
Register WINDOW	*wpout;		/* output window stream pointer */
int		type;		/* type of mouse read request (0, 1, or 2) */
int		*xp;		/* x coordinate destination */
int		*yp;		/* y coordinate destination */
int		*buttonp;	/* button status or keyboard key destination */
{
	Register int	c;		/* read character */
	Register int	tmp;		/* temporary */
	Register int	ten;		/* the constant 10 */
	Register char	*cp;		/* used to put characters back */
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
	Bufp = &Buf[0];
	ten = 10;
	if ((c = wgetc(wpin)) != ESC) {
		*buttonp = c;
		return(1);
	}
	if ((c = nextc(wpin)) == ':') {
		tmp = 0;
		while ((c = nextc(wpin)) >= '0' && c <= '9') {
			tmp = MULTIPLY(tmp, ten) + c - '0';
		}
		if (c == ';') {
			*xp = tmp;
			tmp = 0;
			while ((c = nextc(wpin)) >= '0' && c <= '9') {
				tmp = MULTIPLY(tmp, ten) + c - '0';
			}
			if (c == ';') {
				*yp = tmp;
				if ((c = nextc(wpin)) >= '0' && c <= '3') {
					*buttonp = c - '0';
					if ((c = nextc(wpin)) == MOUSREP) {
						return(0);
					}
				}
			}
		}
	}
	cp = Bufp;
	while (cp > &Buf[0]) {
		wungetc(*--cp, wpin);
	}
	*buttonp = ESC;

	return(1);
}	/* end of wrd2kmous() */



/*
 * This function reads one character from the specified window stream and
 * also saves the character in a buffer so we can "ungetc" the characters
 * later on if necessary.
 */

static int
nextc(wp)
Register WINDOW	*wp;
{
	Register int	c;

	if ((c = wgetc(wp)) != WEOF && Bufp < &Buf[MAXREPSIZE]) {
		*Bufp++ = c;
	}

	return(c);
}	/* end of nextc() */
