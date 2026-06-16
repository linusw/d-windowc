/* mandelbrot.c */

/*
 * Program to draw Mandelbrot figures.
 */

/* 1986-10-16, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#define		STDIN		0	/* standard input */
#define		STDERR		2	/* standard error output */
#define		N_RE		512	/* pixel width of Mandelbrot area */
#define		N_IM		512	/* pixel height of Mandelbrot area */
#define		CONV		255	/* convergent */
#define		OUTBSZ		1024	/* size of output buffer */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Table used to program the palette.
 */
unsigned char	Coltbl[16][3] = {
	0, 0, 0,
	255, 255, 255,
	255, 0, 0,
	0, 255, 0,
	0, 0, 255,
	0, 255, 255,
	255, 0, 255,
	255, 255, 0,
	255, 128, 0,
	128, 255, 0,
	0, 255, 128,
	0, 128, 255,
	128, 0, 255,
	255, 0, 128,
	84, 84, 84,
	169, 169, 169
};

/*
 * Array used to change the palette table for the window.
 */
unsigned char	Paltbl[3*256];

/*
 * Output buffer.
 */
char	Outbuf[OUTBSZ];



/*
 * The main function.
 */

main()
{
	Register double	a;
	Register double	b;
	Register double	c;
	Register double	d;
	Register double	a2;
	Register double	b2;
	int		re;
	int		im;
	int		n;
	Register WINDOW	*wp;
	WINDOW		*wastream();

	/*
	 * Test if it is a window.
	 */
	if (wintest(STDIN) < 0) {
		errout("mandelbrot: not a window\n");
	}

	/*
	 * Set up the palette for the window.
	 */
	palette();

	wp = wastream(STDIN, &Outbuf[0], OUTBSZ);
	wclrall(wp);

	d = -0.46;				/* Im start */
	for (im = 0 ; im < N_IM ; im++) {
		c = -0.673;			/* Re start */

		for (re = 0 ; re < N_RE ; re++) {
			n = 0;			/* # of iterations */ 
			a2 = b2 = a = b = 0.0;	/* clear working */

			while (a2 + b2 < 4.0 && n < CONV) {
				a2 = a * a;
				b2 = b * b;
				b = 2.0 * a * b + d;
				a = a2 - b2 + c;
				n++;
			}

			wcolor(wp, n);
			wpoint(wp, re, im, 0);

			c += 0.002 / N_RE;	/* Re increment */
		}
		d += 0.002 / N_IM;		/* Im imcrement */
	}
	wflush(wp);

	exit(0);
}	/* end of main() */



/*
 * Set up the palette for the window.
 */

palette()
{
	Register	  int	color;
	Register	  int	n;
	Register	  int	red;
	Register	  int	grn;
	Register	  int	blu;
	Register unsigned char	*p;

	for (color = 0 ; color < 16 ; color++) {
		red = Coltbl[color][0];
		grn = Coltbl[color][1];
		blu = Coltbl[color][2];
		for (n = 0 ; n < 256 ; n += 16) {
			p = &Paltbl[3*(color+n)];
			*p = red;
			*(p + 1) = grn;
			*(p + 2) = blu;
			red -= red / (16 - n / 16);
			grn -= grn / (16 - n / 16);
			blu -= blu / (16 - n / 16);
		}
	}
	winwpal(STDIN, &Paltbl[0]);

	return;
}	/* end of palette() */



/*
 * Display an error message on the standard error output and then exit with
 * false status.
 */

errout(s)
char	*s;
{
	write(STDERR, s, strlen(s));
	exit(1);
}	/* end of errout() */
