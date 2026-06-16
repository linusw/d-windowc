/* lemvg100.c */

/*
 * Driver for the D-WindowC window handler (VG100 emulator).
 */

/* 1987-08-11, Peter Andersson, Diab Data AB */

#include	"lem.h"
#include	"lemfont.h"
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dwinc.h>
#include	<vg100io.h>

#define		ESC		'\033'		/* escape character */
#define		STDIN		0		/* standard input */
#define		STDOUT		1		/* standard output */
#define		RED		2		/* red color */
#define		BLUE		4		/* blue color */
#define		SOLID		0		/* solid line */
#define		DASHED		2		/* dashed line */
#define		DOTTED		8		/* dotted line */
#define		NO		0
#define		YES		1
#define		OUTBSZ		(16 * 1024)	/* output buffer size */

static	struct	termio	ttysav;			/* used to save TTY parameters */
static	struct	termio	ttyset;			/* used to set very raw TTY mode */
static	int		ttyflg = NO;		/* 'ttysav' contains parameters flag */
static	WINDOW		*winstream;		/* input window stream */
static	WINDOW		*woutstream = NULL;	/* output window stream */
static	char		outbuf[OUTBSZ];		/* output buffer */
static	int		curonflag = NO;		/* cursor enabled when lemming started */
static	char		sysmsg[120];		/* system message buffer */
static	char		*sysmsgp = &sysmsg[0];	/* pointer beyond text in sysmsg[] */
static	int		wsysmsg = 0;		/* width of system message */


start()
{
	struct	windat	wd;
	WINDOW		*wastream();

	if (winstat(STDIN, &wd) != 0) {
		err("not a window", (char *)NULL);
	}
	if (wd.wd_ttyp != T_VG100 && wd.wd_ttyp != T_VG200) {
		err("not a VG100/VG200 emulating window", (char *)NULL);
	}
	if (wd.wd_wbcol == RED || wd.wd_wfcol == RED || wd.wd_wbcol == BLUE || wd.wd_wfcol == BLUE) {
		err("window background/foreground colors must not be red or blue", (char *)NULL);
	}

	/*
	 * Set global variables used by higher level routines.
	 */
	screenw = wd.wd_vxsz;
	screenh = wd.wd_vysz;
	cblack = wd.wd_wbcol;
	cwhite = wd.wd_wfcol;
	cred = RED;
	cgreen = BLUE;		/* use blue color instead of green */
	tickdot = 0;

	/*
	 * Set up the window to very raw mode.
	 */
	(void)ioctl(STDIN, TCGETA, &ttysav);
	ttyflg = YES;
	(void)ioctl(STDIN, TCSETA, &ttyset);

	/*
	 * Assign window streams to the standard input and output.
	 */
	winstream = wastream(STDIN, (char *)NULL, 0);
	woutstream = wastream(STDOUT, &outbuf[0], OUTBSZ);

	/*
	 * Turn off the alpha cursor if it is enabled.
	 */
	if (wd.wd_flags & W_CURON) {
		wputstr(woutstream, "\033[?25l");
		curonflag = YES;
	}

	/*
	 * Turn on the Cross-Hair mouse cursor.
	 */
	wonhc(woutstream, 0, 0, screenw - 1, screenh - 1);

	/*
	 * Request for mouse report.
	 */
	wputstr(woutstream, "\033:8M");

	/*
	 * Clear the window.
	 */
	erase();

	return;
}	/* start() */



stop()
{
	if (woutstream != NULL) {
		wputstr(woutstream, "\033:M");		/* abort mouse request */
		if (curonflag != NO) {
			wputstr(woutstream, "\033[?25h");
		}
		woffhc(woutstream);
		erase();
		wflush(woutstream);
	}
	if (ttyflg != NO) {
		(void)ioctl(STDIN, TCSETA, &ttysav);
	}

	return;
}	/* stop() */



int
getevent(xdown, ydown, xup, yup, ch)
int	*xdown;
int	*ydown;
int	*xup;
int	*yup;
char	*ch;
{
	register int	c;	/* read character */
	int		x;	/* mouse coordinate - x */
	int		y;	/* mouse coordinate - y */
	int		button;	/* mouse button status */

	wflush(woutstream);
	if ((c = wgetc(winstream)) == WEOF) {
		goto readerr;
	}
	if (c >= ' ' && c <= '~') {
		*ch = c;
		return(ALPHA);
	}
	if (c > ' ' && c != '\177') {
		return(NOEVT);
	}
	if (c == ESC) {

		/*
		 * It may be a mouse report.
		 */
		if (rdmouse(&x, &y, &button) != NO) {
			if ((button & 1) == 0) {
				if (button & 2) {	/* middle button means ESC */
					*ch = ESC;
					return(CNTRL);
				}
				return(NOEVT);
			}
			*xdown = x;
			*ydown = y;

			/*
			 * Wait until the button is released.
			 */
			for ( ; ; ) {
				do {
					if ((c = wgetc(winstream)) == WEOF) {
						goto readerr;
					}
				} 
				while (c != ESC);
				if (rdmouse(&x, &y, &button) != NO) {
					if ((button & 1) == 0) {
						*xup = x;
						*yup = y;
						return(MOUSE);
					}
				}
			}
		}
	}
	/*
	 * Control character.
	 */
	*ch = c;
	return(CNTRL);

readerr:
	err("the window seems to have disappeared", (char *)NULL);
	/*NOTREACHED*/
}	/* getevent() */



static int
rdmouse(xp, yp, buttonp)
int	*xp;
int	*yp;
int	*buttonp;
{
	register int	c;	/* read character */
	register int	x;	/* x coordinate */
	register int	y;	/* y coordinate */

	if ((c = wgetc(winstream)) != ':') {
		goto nomouse;
	}
	x = 0;
	while ((c = wgetc(winstream)) >= '0' && c <= '9') {
		x = 10 * x + c - '0';
	}
	if (c != ';') {
		goto nomouse;
	}
	y = 0;
	while ((c = wgetc(winstream)) >= '0' && c <= '9') {
		y = 10 * y + c - '0';
	}
	if (c != ';') {
		goto nomouse;
	}
	if ((c = wgetc(winstream)) < '0' || c > '3') {
		goto nomouse;
	}
	*buttonp = c - '0';
	if ((c = wgetc(winstream)) != 'P') {
		goto nomouse;
	}
	*xp = x;
	*yp = y;
	wputstr(woutstream, "\033:8M");
	wflush(woutstream);
	return(YES);

nomouse:
	wungetc(c, winstream);
	return(NO);
}	/* rdmouse() */



setpixelrunh(x0, y0, wid, col, dotflag)
int	x0;
int	y0;
int	wid;
int	col;
int	dotflag;
{
	wmove(woutstream, x0, y0);
	wcolor(woutstream, col);
	wline(woutstream, x0 + wid - 1, y0);

	return;
}	/* setpixelrunh() */



setpixelrunv(x0, y0, wid, col, dotflag)
int	x0;
int	y0;
int	wid;
int	col;
int	dotflag;
{
	wmove(woutstream, x0, y0);
	wcolor(woutstream, col);
	wline(woutstream, x0, y0 + wid - 1);

	return;
}	/* setpixelrunv() */



drawvec(x0, y0, x1, y1, col, wid, emph)
int	x0;
int	y0;
int	x1;
int	y1;
int	col;
int	wid;
int	emph;
{
	int	begin;		/* beginning of line */
	int	end;		/* end of line */

	/*
	 * Set appropriate pattern and color.
	 */
	if (emph == EMPHBOLD) {
		wpattern(woutstream, DASHED);
	}
	else if (emph != EMPHNONE) {
		wpattern(woutstream, DOTTED);
	}
	wcolor(woutstream, col);

	/*
	 * Draw the line.
	 */
	if (wid <= 1) {
		wmove(woutstream, x0, y0);
		wline(woutstream, x1, y1);
	}
	else {
		end = wid / 2;
		if (ABS(x1 - x0) <= ABS(y1 - y0)) {
			begin = x0 - end;
			end = x1 - end;
			while (--wid >= 0) {
				wmove(woutstream, begin, y0);
				wline(woutstream, end, y1);
				begin++;
				end++;
			}
		}
		else {
			begin = y0 - end;
			end = y1 - end;
			while (--wid >= 0) {
				wmove(woutstream, x0, begin);
				wline(woutstream, x1, end);
				begin++;
				end++;
			}
		}
	}

	/*
	 * Reset the pattern.
	 */
	wpattern(woutstream, SOLID);

	return;
}	/* drawvec() */



charshow(cp)
register char	*cp;
{
	fontwrite(SYSFONT, wsysmsg + 10, 10, cp, EMPHNONE, cgreen);
	wsysmsg += fontmeasure(bfont[SYSFONT], cp, EMPHNONE);
	while (*cp != '\0') {
		*sysmsgp++ = *cp++;
	}
	*sysmsgp = '\0';

	return;
}	/* charshow() */



charunshow(n)
int	n;
{
	register int	tmp;

	tmp = sysmsgp - &sysmsg[0];
	if (tmp > n) {
		tmp = n;
	}
	sysmsgp -= tmp;
	wsysmsg -= fontmeasure(bfont[SYSFONT], sysmsgp, EMPHNONE);
	fontwrite(SYSFONT, wsysmsg + 10, 10, sysmsgp, EMPHNONE, cblack);
	*sysmsgp = '\0';

	return;
}	/* charunshow() */



erase()
{
	wclrall(woutstream);

	return;
}	/* erase() */



writescan(x, y, pixels, outaddr, color)
int		x;
int		y;
int		pixels;
register long	*outaddr;
int		color;
{
	register WINDOW	*wp;
	register int	bitno;
	register long	val;
	register int	c;

	if (pixels > 0) {	/* should always be the case */
		wp = woutstream;
		y = screenh - y - 1;
		wputstr(wp, "\033P:");
		witoa(wp, x);
		wputc(wp, ';');
		witoa(wp, y);
		wputc(wp, ';');
		witoa(wp, x + pixels - 1);
		wputc(wp, ';');
		witoa(wp, y);
		wputc(wp, 'w');
		bitno = 0;
		do {
			if (bitno == 0) {
				val = *outaddr++;
				bitno = 32;
			}
			if ((val & (1 << 31)) == 0) {
				c = cblack + ' ';
			}
			else {
				c = color + ' ';
			}
			val <<= 1;
			bitno--;
			wputc(wp, c);
		} while (--pixels > 0);
		wputstr(wp, "\033\\");
	}

	return;
}	/* writescan() */
