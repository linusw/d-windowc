/* pwopen.c */

/*
 * This command opens and creates a Picture Window.
 * The syntax is:
 *
 *	pwopen -p <picture file> -d <P.D.P.> [-x <n>] [-y <n>] [-w <n>]
 *	       [-h <n>] [-b <n>] [-c <n> <n> <n> <n> [<n>]] [-C]
 *	       [-H <header>]
 *
 * Explanation of the options:
 *   p - Name of the picture file.
 *   d - Name of the picture data program.
 *   x - x coordinate of the lower left corner of the window (default 24).
 *   y - y coordinate of the lower left corner of the window (default 24).
 *   w - Width of window in pixels (default 300).
 *   h - Height of window in pixels (default 300).
 *   b - Border type (default double lines border).
 *   c - Colour of window (default 1 0 1 0).
 *   C - The close box shall not be present in the border.
 *   H - Window header.
 */

/* 1986-03-25, Peter Andersson, Dataindustrier DIAB AB */



#define		PICTINT		/* */

#include	<stdio.h>
#include	<signal.h>
#include	<dnix/fcodes.h>
#include	"../include/dwinc.h"
#include	"../include/dwincmac.h"

#define		NO		0
#define		YES		1
#define		STDERR		2
#define		DFLTMNT		"/dev/dwh0"

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS


/*
 * Structure used to create the Picture Window.
 */
struct	pwindat	wd;

/*
 * Structure used to set up the window header.
 */
struct	headata	hd;

struct	icondat id = {
	180,
	60,
	90,
	120,
	"A",
	0,
	I_BEGIN,
	0
};



/*
 * The main function.
 */

main(argc, argv)
int		argc;		/* number of arguments */
Register char	**argv;		/* pointer to the arguments */
{
	Register	int	x;	/* x position of window and various uses */
	Register	int	y;	/* y position of window */
	Register	int	xsize;	/* x size of window in pixels */
	Register	int	ysize;	/* y size of window in pixels */
	int			tmpcol;	/* temporary colour */
	Register	char	*str;
	Register	char	*str2;
	Register struct pwindat	*wdp;	/* pointer to window data */
	Register	int	tmp;	/* temporary */
	char			chr;
	char			*getenv();

	/*
	 * Set up the default values.
	 */
	wdp = &wd;
/*	wdp->pw_win.w_bcolr = 0; */	/* black */
	wdp->pw_bfcol = 1;	/* white */
/*	wdp->pw_win.w_cbcolr = 0; */	/* black */
	wdp->pw_wfcol = 1;	/* white */
	tmpcol = -1;
	wdp->pw_bord = DLBORDER;
	wdp->pw_box = BX_SIZE | BX_MOVE | BX_HSCR | BX_VSCR | BX_CLOS;
/*	wdp->pw_flags = 0; */
	wdp->pw_clsig = SIGTERM;
	xsize = 300;
	ysize = 300;
	x = 24;
	y = 24;

	/*
	 * Decode all the options.
	 */
	while ((str = *++argv) != NULL) {
		if (*str != '-' || *(++str + 1) != '\0') {
			illsyntax();
		}

		switch (*str) {

		case 'x':	/* x position of window */
			tmp = NO;	/* sign flag */
			str2 = *++argv;
			if (str2 != NULL && *str2 == '-') {
				tmp = YES;
				str2++;
			}
			if ((x = cnvarg(str2)) < 0) {
				illsyntax();
			}
			if (tmp != NO) {
				x = -x;
			}
			break;

		case 'y':	/* y position of window */
			tmp = NO;	/* sign flag */
			str2 = *++argv;
			if (str2 != NULL && *str2 == '-') {
				tmp = YES;
				str2++;
			}
			if ((y = cnvarg(str2)) < 0) {
				illsyntax();
			}
			if (tmp != NO) {
				y = -y;
			}
			break;

		case 'w':	/* window width */
			if ((xsize = cnvarg(*++argv)) <= 0) {
				illsyntax();
			}
			break;

		case 'h':	/* window height */
			if ((ysize = cnvarg(*++argv)) <= 0) {
				illsyntax();
			}
			break;

		case 'b':	/* border type */
			if ((wdp->pw_bord = cnvarg(*++argv)) < 0 ||
			    wdp->pw_bord > SDDDBORD) {
				illsyntax();
			}
			break;

		case 'c':
			if ((wdp->pw_bbcol = cnvarg(*++argv)) < 0 || wdp->pw_bbcol >= CMAPSZ ||
			    (wdp->pw_bfcol = cnvarg(*++argv)) < 0 || wdp->pw_bfcol >= CMAPSZ ||
			    (wdp->pw_wbcol = cnvarg(*++argv)) < 0 || wdp->pw_wbcol >= CMAPSZ ||
			    (wdp->pw_wfcol = cnvarg(*++argv)) < 0 || wdp->pw_wfcol >= CMAPSZ) {
				illsyntax();
			}
			if ((tmpcol = cnvarg(*++argv)) < 0 || tmpcol >= 256) {
				argv--;
			}
			break;

		case 'p':	/* picture file name */
			if ((str = *++argv) == NULL) {
				illsyntax();
			}
			tmp = DIRSIZ;
			str2 = &wdp->pw_pict[0];
			do {
				*str2++ = *str++;
				tmp--;
			} while (tmp > 0 && *(str - 1) != '\0');
			break;

		case 'd':	/* picture data program name */
			if ((str = *++argv) == NULL) {
				illsyntax();
			}
			tmp = DIRSIZ;
			str2 = &wdp->pw_pdp[0];
			do {
				*str2++ = *str++;
				tmp--;
			} while (tmp > 0 && *(str - 1) != '\0');
			break;

		case 'H':	/* window header */
			if ((str = *++argv) == NULL) {
				illsyntax();
			}
			tmp = 0;
			while (*str != '\0' && tmp < HDRSIZE) {
				hd.hd_str[tmp++] = *str++;
			}
			/* hd.hd_sgn = 0; */
			hd.hd_flags = H_INVTOP;
			break;

		case 'C':	/* do not show close box */
			wdp->pw_box &= ~BX_CLOS;
			wdp->pw_clsig = 0;
			break;

		default:
			illsyntax();
		}
	}

	/*
	 * Now fill in the structure used to create the window. The fact that
	 * the structure is initialized to zeros is used.
	 */
	wdp->pw_vxorg = x;
	wdp->pw_vyorg = y;
	wdp->pw_vxsz = xsize;
	wdp->pw_vysz = ysize;
/*	wdp->pw_win.w_wind.r_o.p_x = 0; */
/*	wdp->pw_win.w_wind.r_o.p_y = 0; */
	wdp->pw_wxsz = xsize;
	wdp->pw_wysz = ysize;
	if (tmpcol < 0) {
		tmpcol = 0;
		while (tmpcol == wdp->pw_wbcol || tmpcol == wdp->pw_wfcol) {
			tmpcol++;
		}
	}
	wdp->pw_imsk = tmpcol;

	/*
	 * Let the program fly.
	 */
	if (fork() != 0) {
		exit(0);
	}

	/*
	 * Set all signals to default.
	 */
	for (x = 1 ; x < NSIG ; x++) {
		signal(x, SIG_DFL);
	}

	/*
	 * Close all open files.
	 */
	for (x = 0 ; x < _NFILE ; x++) {
		if (x != 2) {
			close(x);
		}
	}

	if ((str = getenv("WINMNT")) == NULL) {
		str = DFLTMNT;
	}

	/*
	 * Set up a new process group (equal to the process id).
	 */
	if (setpgrp() < 0 ||

	/*
	 * Open a channel for the new window.
	 */
	    open(str, 2) != 0) {
		exit(1);
	}

	/*
	 * Create the window.
	 */
	if ((x = WINPCREAT(0, wdp)) != 0) {
		fprintf(stderr, "Create fail = %d\n", x);
		exit(1);
	}

	/*
	 * Set up a possible header.
	 */
	if (hd.hd_str[0] != '\0') {
		WINHEAD(0, &hd);
	}

	if ((x = WINICON(0, &id)) != 0) {
		fprintf(stderr, "Icon error = %d\n", x);
		exit(1);
	}
	for ( ; ; ) {
		if (read(0, &chr, 1) == 1) {
			system("../cmds/pwopen -p tank1 -d tankserve -x 350 -y 150");
		}
	}

}	/* end of main() */



/*
 * Illegal syntax, display the correct one.
 */

illsyntax()
{
	error ("usage: pwopen -p <picture file> -d <P.D.P.> [-x <n>] [-y <n>] [-w <n>]\n\
              [-h <n>] [-b <n>] [-c <n> <n> <n> <n> [<n>]] [-C]\n              [-H <header>]\n");
}	/* end of illsyntax() */



/*
 * Display an error message on the standard output and the exit.
 */

error(s)
char	*s;
{
	write(STDERR, s, strlen(s));
	exit(1);
}	/* error() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	_exit(estat);
}	/* end of exit() */



/*
 * Convert a positive decimal ASCII string to binary.
 * Returns -1 if error or null pointer, otherwise the binary value.
 */

int
cnvarg(s)
Register char	*s;
{
	Register int	val;		/* returned value */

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
}	/* end of cnvarg() */
