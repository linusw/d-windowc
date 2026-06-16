/* panel.c */

/*
 * Demo program which draws panels in a Tektronix 4105 window.
 */

/* 1986-10-19, Peter Andersson, Dataindustrier DIAB AB */

#include	<signal.h>
#include	<sys/types.h>
#include	<sys/ioctl.h>
#include	<sys/termio.h>
#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#define		NO		0
#define		YES		1
#define		STDIN		0
#define		STDOUT		1
#define		MAXPOLY		4
#define		MAXLINE		16
#define		SLEEPTIME	20
#define		NPANEL		0
#define		OUTBSZ		1024
#define		ESC		'\033'

int		Ttyflg = NO;
struct	termio	Ttysav;
struct	termio	Ttyset;
char		Outbuf[OUTBSZ];



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	int		polycnt;	/* max number of polygons in a panel */
	int		linecnt;	/* max number of lines in a polygon */
	int		sleeptime;	/* sleep time between each panel */
	int		npanel;		/* number of panels before quiting */
	int		wipeindex;	/* wipe index */
	int		lineindex;	/* line index */
	int		fno;		/* fill pattern number */
	Register int	count;
	Register int	panels;
	Register int	x;
	Register int	y;
	Register WINDOW	*wp;
	Register char	*cp;
	WINDOW		*wastream();
	int		closesig();

	polycnt = MAXPOLY;
	linecnt = MAXLINE;
	sleeptime = SLEEPTIME;
	npanel = NPANEL;

	if (argc > 1) {
		while ((cp = *++argv) != NULL) {
			x = asctoint(*++argv);
			if (*cp != '-' || *(cp + 2) != '\0' || x < 0) {
				usage();
			}
			switch (*(cp + 1)) {

			case 'p':	/* max number of polygons in a panel */
				if (x < 1) {
					errout("panel: illegal polygon count\n");
				}
				polycnt = x;
				break;

			case 'l':	/* max number of lines in a polygon */
				if (x < 2) {
					errout("panel: illegal line count\n");
				}
				linecnt = x;
				break;

			case 's':	/* sleep time */
				sleeptime = x;
				break;

			case 'n':	/* number of panels to draw before quiting */
				if (x < 1) {
					errout("panel: illegal panel count\n");
				}
				npanel = x;
				break;

			default:
				usage();
			}
		}
	}

	if (wintest(STDIN) < 0) {
		errout("panel: not a window\n");
	}
	wp = wastream(STDOUT, &Outbuf[0], OUTBSZ);

	/*
	 * Randomize the random generator.
	 */
	srand((unsigned int)getpid());

	/*
	 * Set the window to very raw mode.
	 */
	signal(SIGTERM, closesig);
	ioctl(STDIN, TCGETA, &Ttysav);
	Ttyflg = YES;
	ioctl(STDIN, TCSETA, &Ttyset);

	/*
	 * Make Dialog Area invisible and clear the Dialog Scroll area.
	 */
	wputc(wp, ESC);
	wputc(wp, 'L');
	wputc(wp, 'V');
	wputc(wp, '0');
	wputc(wp, ESC);
	wputc(wp, 'L');
	wputc(wp, 'Z');

	wflush(wp);

	for ( ; ; ) {

		/*
		 * Choose a random wipe index (background colour).
		 */
		wipeindex = rand() % 16;
		wputc(wp, ESC);
		wputc(wp, 'R');
		wputc(wp, 'A');
		wputc(wp, '1');
		tekint(wipeindex);
		wputc(wp, '0');

		/*
		 * Choose a random line index.
		 */
		while ((lineindex = rand() % 16) == wipeindex)
			;
		wputc(wp, ESC);
		wputc(wp, 'M');
		wputc(wp, 'L');
		tekint(lineindex);

		/*
		 * Choose a random fill pattern.
		 */
		while ((fno = rand() % (32 - 2) - 15) == -wipeindex || fno == -lineindex)
			;
		wputc(wp, ESC);
		wputc(wp, 'M');
		wputc(wp, 'P');
		tekint(fno);

		/*
		 * Choose a random number of polygons which the panel shall
		 * consists of.
		 */
		while ((panels = rand() % polycnt) == 0)
			;
		wputc(wp, ESC);
		wputc(wp, '\014');
		while (--panels >= 0) {

			/*
			 * Choose a random number of lines for the next
			 * polygon.
			 */
			while ((count = rand() % linecnt) <= 1)
				;
			wputc(wp, ESC);
			wputc(wp, 'L');
			wputc(wp, 'P');
			x = rand() % 4096;
			y = rand() % 3072;
			wputc(wp, ((y >> 7) & 0x1f) + ' ');
			wputc(wp, ((y & 3) << 2) | (x & 3) + '`');
			wputc(wp, ((y >> 2) & 0x1f) + '`');
			wputc(wp, ((x >> 7) & 0x1f) + ' ');
			wputc(wp, ((x >> 2) & 0x1f) + '@');
			wputc(wp, '1');

			while (--count >= 0) {
				x = rand() % 4096;
				y = rand() % 3072;
				wputc(wp, ESC);
				wputc(wp, 'L');
				wputc(wp, 'G');
				wputc(wp, ((y >> 7) & 0x1f) + ' ');
				wputc(wp, ((y & 3) << 2) | (x & 3) + '`');
				wputc(wp, ((y >> 2) & 0x1f) + '`');
				wputc(wp, ((x >> 7) & 0x1f) + ' ');
				wputc(wp, ((x >> 2) & 0x1f) + '@');
			}
		}
		wputc(wp, ESC);
		wputc(wp, 'L');
		wputc(wp, 'E');
		wflush(wp);

		if (sleeptime > 0) {
			sleep(sleeptime);
		}

		if (npanel > 0) {
			if (--npanel == 0) {
				break;
			}
		}
	}

	/*
	 * Clean up and exit.
	 */
	closesig();

}	/* end of main() */



/*
 * This function writes a number as a Tektronix integer to the terminal.
 */

tekint(n)
Register int	n;
{
	Register int	tmp;
	Register WINDOW	*wp;

	wp = wstdout;

	tmp = 0;
	if (n < 0) {
		n = -n;
		tmp = 1;
	}
	wputc(wp, ((n >> 10) & 0x3f) | 0x40);
	wputc(wp, ((n >> 4) & 0x3f) | 0x40);
	if (tmp != 0) {
		tmp = (n & 0x0f) | 0x20;
	}
	else {
		tmp = (n & 0x0f) | 0x30;
	}
	wputc(wp, tmp);

	return;
}	/* end of tekint() */



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if error or null pointer, otherwise the binary value.
 */

int
asctoint(s)
Register char   *s;
{
	Register int    val;		/* returned value */

	if (s == NULL || *s == '\0') {
		return(-1);
	}

	val = 0;
	while (*s != '\0') {
		if (*s < '0' || *s > '9') {
			return(-1);
		}
		val = 10 * val + *s++ - '0';
	}

	return(val);
}       /* end of asctoint() */



/*
 * We come here when the terminate signal is received.
 */

closesig()
{
	Register WINDOW	*wp;

	wp = wstdout;
	wputc(wp, ESC);
	wputc(wp, 'R');
	wputc(wp, 'A');
	wputc(wp, '1');
	wputc(wp, '0');
	wputc(wp, '0');
	wputc(wp, ESC);
	wputc(wp, '\014');

	/*
	 * Make Dialog Area visible.
	 */
	wputc(wp, ESC);
	wputc(wp, 'L');
	wputc(wp, 'V');
	wputc(wp, '1');
	wflush(wp);

	if (Ttyflg != NO) {
		ioctl(STDIN, TCSETA, &Ttysav);
	}

	exit(0);
}	/* end of closesig() */



/*
 * Display the correct syntax and then exit.
 */

usage()
{
	errout("usage: panel [-n <panels>] [-p <polygons>] [-l <lines>] [-s <sleeptime>]\n");
}	/* end of usage() */



/*
 * Write an error message to the standard error output and then exit.
 */

errout(s)
char	*s;
{
	wputstr(wstderr, s, strlen(s));
	exit(1);
}	/* end of errout() */



/*
 * Avoid loading unnecessary code from the C library.
 */

exit(stat)
int	stat;
{
	_exit(stat);
}	/* end of exit() */
