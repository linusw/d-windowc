/* lines.c */

/*
 * This is the LINES demo program.
 * It supposes to run in a window of width 256 and of height 256+28.
 * The character font is supposed to be 9 pixels wide and 14 pixels high.
 */

/* 1986-08-26, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	<signal.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dwinc.h>

/*
 * Macros used to generate the characters in a coordinate.
 */
#define		HIY(y)		((((y) >> 7) & 0x1f) | ' ')
#define		XTRA(x, y)	((((y) << 2) & 0x0c) | (x & 0x3) | '`')
#define		LOY(y)		((((y) >> 2) & 0x1f) | '`')
#define		HIX(x)		((((x) >> 7) & 0x1f) | ' ')
#define		LOX(x)		((((x) >> 2) & 0x1f) | '@')

#define		I_HIY		0
#define		I_XTRA		1
#define		I_LOY		2
#define		I_HIX		3

#define		FAST		0
#define		SLOW		1

#define		WIOBUF		256

char		outbuf[WIOBUF];

int		x1;
int		y1;
int		x2;
int		y2;
int		xi1;
int		yi1;
int		xi2;
int		yi2;
int		color;
int		bgcolor;
struct	windat	wd;
struct	termio	termset;
struct	termio	termsav;

struct	icondat ic1 = {
	0, 0,
	0, 0,
	"A",
	0,
	I_BEGIN | I_RQST,
	0
};

struct	icondat ic2 = {
	0, 0,
	0, 0,
	"B",
	0,
	I_BEGIN | I_RQST,
	0
};

char	*bufp;		/* pointer to start of allocated memory */
int	asize;		/* size of allocated memory */

main()
{
	register char	 c;
	register int	 nhits;
	register int	 flag;
	register int	 width;
	register int	 height;
	register char	 *cp;
	register int	 speedflag;
	register WINDOW	 *wp;
	struct	 flgdata flagmod;
	char		 crd[4];
	char		 *sbrk();
	int		 clostrap();
	WINDOW		 *wastream();
	char		 *scrdmod();
	char		 *ssterm();
	char		 *sssbgfg();

	if (winstat(0, &wd) < 0) {
		wputstr(wstderr, "lines: not a window\n");
	}
	width = wd.wd_vxsz;
	height = wd.wd_vysz - 28;

	/*
	 * Modify the window flags.
	 */
	flagmod.fl_flags = W_IKYBRD;
	winflgs(0, &flagmod);

	/*
	 * Trap the close box signal and set up the terminal in an appropriate
	 * way.
	 */
	ioctl(0, TCGETA, &termsav);
	signal(SIGTERM, clostrap);
	ioctl(0, TCSETA, &termset);

	if ((int)(bufp = sbrk(4096)) < 0) {
		exit(1);
	}
	asize = 4096;

	wp = wastream(1, &outbuf[0], WIOBUF);
	wmove(wp, 0, height);
	wfill(wp, width - 1, height + 27);
	wputstr(wp, "\033:;1b");
	wstcur(wp, width / 4 - 2 * 9, height + 7, 1);
	wputstr(wp, "SLOW");
	wstcur(wp, width / 2 + width / 4 - 2 * 9, height + 7, 1);
	wputstr(wp, "FAST");
	wflush(wp);

	/*
	 * Set up two icons.
	 */
	ic1.id_xorg = 0;
	ic1.id_yorg = height;
	ic1.id_xsz = width / 2;
	ic1.id_ysz = 28;
	ic2.id_xorg = ic1.id_xsz;
	ic2.id_yorg = height;
	ic2.id_xsz = width / 2;
	ic2.id_ysz = 28;
	if (winicon(0, &ic1) < 0 || winicon(0, &ic2) < 0) {
		wputstr(wstderr, "lines: failed to set up icons\n\r");
	}

	/*
	 * Randomize the random generator.
	 */
	srand((unsigned int)getpid());

	wclip(wp, 0, 0, width - 1, height - 1);
	wflush(wp);

	speedflag = SLOW;

	for ( ; ; ) {
		bgcolor = rand() % 16;
		if (speedflag == FAST) {
			cp = sssbgfg(cp, bgcolor, 0);
			*cp++ = '\033';
			*cp++ = ':';
			*cp++ = 'J';
		}
		else {
			wssbgfg(wp, bgcolor, 0);
			wputstr(wp, "\033:J");
			wflush(wp);
		}
		while ((color = rand() % 16) == bgcolor)
			;
		wcolor(wp, color);
		if (speedflag == FAST) {
			cp = scrdmod(cp, 1, 0, color);
		}
		else {
			wcrdmod(wp, 1);
		}
		crd[I_HIY] = crd[I_XTRA] = crd[I_LOY] = crd[I_HIX] = '\0';
		x1 = rand() % width;
		y1 = rand() % height;
		x2 = rand() % width;
		y2 = rand() % height;
		xi1 = randinc();
		yi1 = randinc();
		nhits = 0;
		flag = 0;
		while (nhits < 75) {
			if (speedflag == FAST) {
				if (cp - bufp > asize - 100) {
					if ((int)sbrk(1024) == -1) {
						exit(1);
					}
					asize += 1024;
				}
				c = HIY(y1);
				if (c != crd[I_HIY]) {
					*cp++ = c;
					crd[I_HIY] = c;
				}
				c = XTRA(x1, y1);
				if (c != crd[I_XTRA]) {
					*cp++ = c;
					crd[I_XTRA] = c;
					crd[I_LOY] = LOY(y1);
					*cp++ = crd[I_LOY];
					c = HIX(x1);
					if (c != crd[I_HIX]) {
						*cp++ = c;
						crd[I_HIX] = c;
					}
				}
				else {
					c = HIX(x1);
					if (c != crd[I_HIX]) {
						crd[I_LOY] = LOY(y1);
						*cp++ = crd[I_LOY];
						*cp++ = c;
					}
					else {
						c = LOY(y1);
						if (c != crd[I_LOY]) {
							*cp++ = c;
							crd[I_LOY] = c;
						}
					}
				}
				*cp++ = LOX(x1);
				c = HIY(y2);
				if (c != crd[I_HIY]) {
					*cp++ = c;
					crd[I_HIY] = c;
				}
				c = XTRA(x2, y2);
				if (c != crd[I_XTRA]) {
					*cp++ = c;
					crd[I_XTRA] = c;
					crd[I_LOY] = LOY(y2);
					*cp++ = crd[I_LOY];
					c = HIX(x2);
					if (c != crd[I_HIX]) {
						*cp++ = c;
						crd[I_HIX] = c;
					}
				}
				else {
					c = HIX(x2);
					if (c != crd[I_HIX]) {
						crd[I_LOY] = LOY(y2);
						*cp++ = crd[I_LOY];
						*cp++ = c;
					}
					else {
						c = LOY(y2);
						if (c != crd[I_LOY]) {
							*cp++ = c;
							crd[I_LOY] = c;
						}
					}
				}
				*cp++ = LOX(x2);
			}
			else {
				wputc(wp, HIY(y1));
				wputc(wp, XTRA(x1, y1));
				wputc(wp, LOY(y1));
				wputc(wp, HIX(x1));
				wputc(wp, LOX(x1));
				wputc(wp, HIY(y2));
				wputc(wp, XTRA(x2, y2));
				wputc(wp, LOY(y2));
				wputc(wp, HIX(x2));
				wputc(wp, LOX(x2));
				wflush(wp);
			}
			x1 += xi1;
			y1 += yi1;
			x2 += xi2;
			y2 += yi2;
			if (x1 >= width) {
				x1 = width - 1;
				xi1 = -xi1;
				flag = 1;
			}
			else if (x1 < 0) {
				x1 = 0;
				xi1 = -xi1;
				flag = 1;
			}
			if (y1 >= height) {
				y1 = height - 1;
				yi1 = -yi1;
				flag = 1;
			}
			else if (y1 < 0) {
				y1 = 0;
				yi1 = -yi1;
				flag = 1;
			}
			if (x2 >= width) {
				x2 = width - 1;
				xi2 = -xi2;
				flag = 1;
			}
			else if (x2 < 0) {
				x2 = 0;
				xi2 = -xi2;
				flag = 1;
			}
			if (y2 >= height) {
				y2 = height - 1;
				yi2 = -yi2;
				flag = 1;
			}
			else if (y2 < 0) {
				y2 = 0;
				yi2 = -yi2;
				flag = 1;
			}

			if (flag != 0) {
				while ((color = rand() % 16) == bgcolor)
					;
				wcolor(wp, color);
				if (speedflag == FAST) {
					cp = ssterm(cp);
					cp = scrdmod(cp, 1, 0, color);
				}
				else {
					wsterm(wp);
					wcrdmod(wp, 1);
				}
				crd[I_HIY] = crd[I_XTRA] = crd[I_LOY] = crd[I_HIX] = '\0';
				nhits++;
				newincs();
				flag = 0;
			}
		}
		if (speedflag == FAST) {
			cp = ssterm(cp);
			write(1, bufp, cp - bufp);
		}
		else {
			wsterm(wp);
			wflush(wp);
		}
		for ( ; ; ) {
			if ((c = wgetc(wstdin)) == WEOF) {
				exit(1);
			}
			if (c == 'A') {
				speedflag = SLOW;
				break;
			}
			else if (c == 'B') {
				speedflag = FAST;
				cp = bufp;
				break;
			}
		}
	}
}



newincs()
{
	xi1 = randinc();
	yi1 = randinc();
	xi2 = randinc();
	yi2 = randinc();

	return;
}



randinc()
{
	register int	rnd;

	while ((rnd = rand() % 7 - 3) == 0)
		;

	return(rnd);
}



clostrap()
{
	ioctl(0, TCSETA, &termsav);
	exit(0);
}



exit(estat)
int	estat;
{
	_exit(estat);
}
