/* sierpinski.c */

/*
 * This demo program draws a Sierpinski curve.
 */

/* 1987-07-10, Peter Andersson, Diab Data AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#include	<signal.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<vg100io.h>
#include	<dwinc.h>

#define		FAST		0
#define		SLOW		1
#define		STDIN		0
#define		STDOUT		1

#define		WBUFSIZ		(2 * 256 * 256)	/* output buffer size */

WINDOW		*Wp;		/* window output stream */
int		Height;
int		Px;
int		Py;
int		Speedflag;	/* fast or slow speed flag */
struct	 windat	Wd;
struct	termio	Termset;
struct	termio	Termsav;


main()
{
	Register int	 i;
	Register int	 x0;
	Register int	 y0;
	Register int	 bcol;
	int		 ch;
	int		 wsize;
	int		 passes;
	int		 xfntsz;
	int		 yfntsz;
	Register WINDOW	 *wp;
	char		 *cp;
	struct	 flgdata flagmod;
	struct	 icondat ic1;
	struct	 icondat ic2;
	int		 clostrap();
	char		 *sbrk();
	WINDOW		 *wastream();

	if (winstat(STDIN, &Wd) < 0) {
		wputstr(wstderr, "sierpinski: not a window\n");
		exit(1);
	}

	/*
	 * Modify the window flags.
	 */
	flagmod.fl_flags = Wd.wd_flags | W_IKYBRD;
	winflgs(STDIN, &flagmod);

	/*
	 * Create the window output stream.
	 */
	if ((int)(cp = sbrk(WBUFSIZ)) == -1) {
		cp = "sierpinski: memory allocation error\n";
		goto error;
	}
	Wp = wp = wastream(STDOUT, cp, WBUFSIZ);

	/*
	 * Trap the close box signal and set up the terminal in an appropriate
	 * way.
	 */
	ioctl(STDIN, TCGETA, &Termsav);
	signal(SIGTERM, clostrap);
	ioctl(STDIN, TCSETA, &Termset);

	/*
	 * Get the font size.
	 */
	if (wrdfsz(wp, &xfntsz, &yfntsz) != 0) {
		cp = "sierpinski: failed to get font size report\n";
		goto error;
	}
	wsize = Wd.wd_vysz - 2 * yfntsz;
	if (wsize > Wd.wd_vxsz) {
		wsize = Wd.wd_vxsz;
	}
	if (wsize >= 1024) {
		wsize = 1024;
		passes = 7;
	}
	else if (wsize >= 512) {
		wsize = 512;
		passes = 6;
	}
	else if (wsize >= 256) {
		wsize = 256;
		passes = 5;
	}
	else if (wsize >= 128) {
		wsize = 128;
		passes = 4;
	}
	else if (wsize >= 64) {
		wsize = 64;
		passes = 3;
	}
	else if (wsize >= 32) {
		wsize = 32;
		passes = 2;
	}
	else if (wsize >= 16) {
		wsize = 16;
		passes = 1;
	}
	else {
		cp = "sierpinski: window too small\n";
		goto error;
	}

	/*
	 * Set up the two icons.
	 */
	y0 = Wd.wd_vysz - 2 * yfntsz;
	ic1.id_xorg = 0;
	ic1.id_yorg = y0;
	ic1.id_xsz = Wd.wd_vxsz / 2;
	ic1.id_ysz = 2 * yfntsz;
	ic1.id_seq[0] = 'A';
	ic1.id_seq[1] = '\0';
	ic1.id_imsk = 0;
	ic1.id_flags = I_BEGIN | I_END | I_RQST;
	ic2.id_xorg = ic1.id_xsz;
	ic2.id_yorg = y0;
	ic2.id_xsz = Wd.wd_vxsz - ic1.id_xsz;
	ic2.id_ysz = ic1.id_ysz;
	ic2.id_seq[0] = 'B';
	ic2.id_seq[1] = '\0';
	ic2.id_imsk = 0;
	ic2.id_flags = I_BEGIN | I_END | I_RQST;
	if (winicon(STDIN, &ic1) < 0 || winicon(STDIN, &ic2) < 0) {
		cp = "sierpinski: failed to set up icons\n";
		goto error;
	}

	/*
	 * Draw the graphics in the icon area.
	 */
	wmove(wp, 0, y0);
	wfill(wp, Wd.wd_vxsz - 1, Wd.wd_vysz - 1);
	wputstr(wp, "\033:;1b");
	wstcur(wp, Wd.wd_vxsz / 4 - 2 * xfntsz, y0 + yfntsz / 2, 1);
	wputstr(wp, "SLOW");
	wstcur(wp, Wd.wd_vxsz / 2 + Wd.wd_vxsz / 4 - 2 * xfntsz, y0 + yfntsz / 2, 1);
	wputstr(wp, "FAST");
	wclip(wp, 0, 0, wsize - 1, wsize - 1);
	wflush(wp);

	/*
	 * Randomize the random generator.
	 */
	srand((unsigned int)getpid());

	Speedflag = SLOW;
	for ( ; ; ) {
		bcol = rand() % 16;
		wssbgfg(wp, bcol, 0);
		wputstr(wp, "\033:J\033[?35h");
		i = 0;
		Height = wsize / 4;
		x0 = wsize / 2;
		y0 = wsize / 2 + Height;
		do {
			while ((ch = rand() % 8) == bcol)
				;
			wcolor(wp, ch);
			i++;
			x0 -= Height;
			Height /= 2;
			y0 += Height;
			Px = x0;
			Py = y0;
			wmove(wp, Px, Py);
			a(i);
			line(7, Height);
			b(i);
			line(5, Height);
			c(i);
			line(3, Height);
			d(i);
			line(1, Height);
			if (Speedflag == FAST) {
				wflush(wp);
			}
		} while (i < passes);

		for ( ; ; ) {
			if ((ch = wgetc(wstdin)) == WEOF) {
				exit(1);
			}
			if (ch == 'A') {
				Speedflag = SLOW;
				break;
			}
			else if (ch == 'B') {
				Speedflag = FAST;
				break;
			}
		}
	}

error:
	cleanup(cp);

	exit(1);
}	/* end of main() */

a(k)
Register int	k;
{
	if (--k >= 0) {
		a(k);
		line(7, Height);
		b(k);
		line(0, 2 * Height);
		d(k);
		line(1, Height);
		a(k);
	}

	return;
}	/* end of a() */

b(k)
Register int	k;
{
	if (--k >= 0) {
		b(k);
		line(5, Height);
		c(k);
		line(6, 2 * Height);
		a(k);
		line(7, Height);
		b(k);
	}

	return;
}	/* end of b() */

c(k)
Register int	k;
{
	if (--k >= 0) {
		c(k);
		line(3, Height);
		d(k);
		line(4, 2 * Height);
		b(k);
		line(5, Height);
		c(k);
	}

	return;
}	/* end of c() */

d(k)
Register int	k;
{
	if (--k >= 0) {
		d(k);
		line(1, Height);
		a(k);
		line(2, 2 * Height);
		c(k);
		line(3, Height);
		d(k);
	}

	return;
}	/* end of d() */

line(d, n)
int		d;
Register int	n;
{
	switch (d) {

	case 0:			/* 0 degrees */
		Px += n;
		break;

	case 1:			/* 45 degrees */
		Px += n;
		Py += n;
		break;

	case 2:			/* 90 degrees */
		Py += n;
		break;

	case 3:			/* 135 degrees */
		Px -= n;
		Py += n;
		break;

	case 4:			/* 180 degrees */
		Px -= n;
		break;

	case 5:			/* 225 degrees */
		Px -= n;
		Py -= n;
		break;

	case 6:			/* 270 degrees */
		Py -= n;
		break;

	case 7:			/* 315 degrees */
		Px += n;
		Py -= n;
		break;
	}
	wline(Wp, Px, Py);
	if (Speedflag != FAST) {
		wflush(Wp);
	}

	return;
}

clostrap()
{
	signal(SIGTERM, SIG_IGN);
	cleanup((char *)NULL);
	exit(0);
}

cleanup(cp)
char	*cp;
{
	struct	flgdata	flagmod;

	flagmod.fl_flags = Wd.wd_flags;
	winflgs(STDIN, &flagmod);
	winrmic(STDIN);
	ioctl(STDIN, TCSETA, &Termsav);
	wclip(Wp, 0, 0, 0, 0);
	wssbgfg(Wp, Wd.wd_wbcol, Wd.wd_wfcol);
	wscbgfg(Wp, Wd.wd_wbcol, Wd.wd_wfcol);
	wputstr(Wp, "\033:J\033[?35l");
	if (cp != NULL) {
		wputstr(Wp, cp);
	}
	wflush(Wp);

	return;
}	/* end of cleanup() */
