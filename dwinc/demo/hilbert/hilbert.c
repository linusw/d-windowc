/* hilbert.c */

/*
 * This program draws Hilbert curves.
 * It supposes the window to be 190 pixels wide and 260 pixels high and have
 * background colour 1 and foreground colour 0.
 */

/* 1986-06-06, Peter Andersson, Dataindustrier DIAB AB */


#include	<vg100io.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dwinc.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


#define		WIOBUF		256

char	outbuf[WIOBUF];

struct	termio	termset;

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

struct	icondat ic3 = {
	0, 0,
	0, 0,
	"C",
	0,
	I_BEGIN | I_RQST,
	0
};


int	order;
int	turn;
int	x;
int	y;
int	dx;
int	dy;
int	col;


main(argc, argv)
int	argc;
char	**argv;
{
	Register WINDOW	*wp;
	int		avoidcol;
	char		c;
	struct	flgdata	flagmod;
	WINDOW		*wastream();

	/*
	 * Modify the window flags.
	 */
	flagmod.fl_flags = W_IKYBRD;
	winflgs(0, &flagmod);

	/*
	 * Set the window to "very raw" mode.
	 */
	ioctl(0, TCSETA, &termset);

	avoidcol = 1;
	srand((unsigned int)getpid());
	while ((col = rand() % 16) == avoidcol)
		;

	wp = wastream(1, &outbuf[0], WIOBUF);
	wputstr(wp, "\033:;190m\033:189;260f");
	wscbgfg(wp, 0, col);
	wputstr(wp, "\033:58;232m\033:1HCOLOUR\033:0;1b\033:45;218m\033:1H\
ORDER = 5\033:67;204m\033:1HDRAW");
	wflush(wp);
	wcolor(wp, col);

	/*
	 * Set up three icons.
	 */
	ic1.id_xorg = 0;
	ic1.id_yorg = 204;
	ic1.id_xsz = 190;
	ic1.id_ysz = 14;
	ic2.id_xorg = 0;
	ic2.id_yorg = 204 + 14;
	ic2.id_xsz = ic1.id_xsz;
	ic2.id_ysz = ic1.id_ysz;
	ic3.id_xorg = 0;
	ic3.id_yorg = 204 + 14 + 14;
	ic3.id_xsz = ic1.id_xsz;
	ic3.id_ysz = ic1.id_ysz;
	if (winicon(0, &ic1) < 0 || winicon(0, &ic2) < 0 || winicon(0, &ic3) < 0) {
		wputstr(wstderr, "hilbert: failed to set up icons\n\r");
		exit(1);
	}

	order = 5;
	hilbertcurve(wp);
	for ( ; ; ) {
		if ((c = wgetc(wstdin)) == WEOF) {
			break;
		}
		switch (c) {

		case 'A':	/* draw a hilbert curve */
			hilbertcurve(wp);
			break;

		case 'B':	/* change order */
			if (++order > 6) {
				order = 2;
			}
			wputstr(wp, "\033:45;218m\033:1HORDER = ");
			witoa(wp, order);
			wflush(wp);
			break;

		case 'C':	/* change colour */
			if (++col >15) {
				col = 2;
			}
			wscbgfg(wp, 0, col);
			wcolor(wp, col);
			wputstr(wp, "\033:58;232m\033:1HCOLOUR\033:0;1b");
			wflush(wp);
			break;
		}
	}
	exit(1);
}



hilbertcurve(wp)
Register WINDOW	*wp;
{
	dy = 192 / (1 << order);
	turn = -1;
	dx = 0;
	x = 0;
	y = 0;
	wputstr(wp, "\033:;;189;189L\033:J");
	wflush(wp);
	recurs(wp);
	wputstr(wp, "\033:L");
	wflush(wp);

	return;
}



recurs(wp)
Register WINDOW	*wp;
{
	Register int	tmp;

	order--;
	turn = -turn;
	tmp = dy;
	dy = -(turn * dx);
	dx = turn * tmp;
	if (order > 0) {
		recurs(wp);
	}
	x += dx;
	y += dy;
	wline(wp, x, y);
	wflush(wp);
	turn = -turn;
	tmp = dy;
	dy = -(turn * dx);
	dx = turn * tmp;
	if (order > 0) {
		recurs(wp);
	}
	x += dx;
	y += dy;
	wline(wp, x, y);
	wflush(wp);
	if (order > 0) {
		recurs(wp);
	}
	tmp = dy;
	dy = -(turn * dx);
	dx = turn * tmp;
	turn = -turn;
	x += dx;
	y += dy;
	wline(wp, x, y);
	wflush(wp);
	if (order > 0) {
		recurs(wp);
	}
	tmp = dy;
	dy = -(turn * dx);
	dx = turn * tmp;
	turn = -turn;
	order++;

	return;
}

exit(estat)
int	estat;
{
	_exit(estat);
}
