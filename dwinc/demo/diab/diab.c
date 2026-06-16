/* diab.c */

/*
 * This program draws a DIAB logotype.
 * The window must be of width 156 and height 153.
 */

/* 1986-08-27, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<vg100io.h>
#include	<dwinc.h>

#define		STDIN		0
#define		STDOUT		1
#define		STDERR		2


#define		ENDLIST		0
#define		MOVE		1
#define		ARC		2
#define		PAINT		3
#define		LINE		4

#define		BLACK		0
#define		WHITE		1
#define		BLUE66		4
#define		BLUE33		11

/*
 * This array contains the layout of the DIAB logotype.
 */
short	grtab[] = {
	MOVE, 0, 0,
	LINE, 29, 0, BLUE66,
	LINE, 112, 142, BLUE66,
	LINE, 83, 142, BLUE66,
	LINE, 0, 0, BLUE66,
	PAINT, 60, 75, BLUE66, WHITE,

	MOVE, 33, 0,
	LINE, 62, 0, BLUE33,
	LINE, 145, 142, BLUE33,
	LINE, 116, 142, BLUE33,
	LINE, 33, 0, BLUE33,
	PAINT, 90, 75, BLUE33, WHITE,

	/*
	 * The "D" in DIAB.
	 */
	MOVE, 8, 28,
	LINE, 35, 28, BLACK,
	ARC, 35, 40, 47, 40, BLACK,
	LINE, 47, 45, BLACK,
	ARC, 35, 45, 35, 57, BLACK,
	LINE, 8, 57, BLACK,
	LINE, 8, 28, BLACK,
	MOVE, 9, 29,
	LINE, 35, 29, BLACK,
	ARC, 35, 40, 46, 40, BLACK,
	LINE, 46, 45, BLACK,
	ARC, 35, 45, 35, 56, BLACK,
	LINE, 9, 56, BLACK,
	LINE, 9, 29, BLACK,
	MOVE, 17, 35,
	LINE, 33, 35, BLACK,
	ARC, 33, 40, 38, 40, BLACK,
	LINE, 38, 44, BLACK,
	ARC, 33, 44, 33, 49, BLACK,
	LINE, 17, 49, BLACK,
	LINE, 17, 35, BLACK,
	MOVE, 18, 36,
	LINE, 33, 36, BLACK,
	ARC, 33, 40, 37, 40, BLACK,
	LINE, 37, 44, BLACK,
	ARC, 33, 44, 33, 48, BLACK,
	LINE, 18, 48, BLACK,
	LINE, 18, 36, BLACK,
	PAINT, 30, 32, WHITE, BLUE66,

	/*
	 * The "I" in DIAB.
	 */
	MOVE, 50, 28,
	LINE, 59, 28, BLACK,
	LINE, 59, 57, BLACK,
	LINE, 50, 57, BLACK,
	LINE, 50, 28, BLACK,
	MOVE, 51, 29,
	LINE, 58, 29, BLACK,
	LINE, 58, 56, BLACK,
	LINE, 51, 56, BLACK,
	LINE, 51, 29, BLACK,
	PAINT, 53, 53, WHITE, BLUE66,
	PAINT, 56, 31, WHITE, BLUE33,

	/*
	 * The "A" in DIAB.
	 */
	MOVE, 62, 28,
	LINE, 72, 28, BLACK,
	LINE, 75, 33, BLACK,
	LINE, 92, 33, BLACK,
	LINE, 94, 28, BLACK,
	LINE, 105, 28, BLACK,
	LINE, 90, 57, BLACK,
	LINE, 77, 57, BLACK,
	LINE, 62, 28, BLACK,
	MOVE, 76, 38,
	LINE, 91, 38, BLACK,
	LINE, 83, 52, BLACK,
	LINE, 76, 38, BLACK,
	MOVE, 63, 29,
	LINE, 72, 29, BLACK,
	MOVE, 71, 28,
	LINE, 74, 33, BLACK,
	MOVE, 74, 34,
	LINE, 92, 34, BLACK,
	MOVE, 93, 33,
	LINE, 95, 28, BLACK,
	MOVE, 95, 29,
	LINE, 104, 29, BLACK,
	MOVE, 104, 28,
	LINE, 89, 57, BLACK,
	MOVE, 89, 56,
	LINE, 78, 56, BLACK,
	MOVE, 78, 57,
	LINE, 63, 28, BLACK,
	MOVE, 77, 39,
	LINE, 90, 39, BLACK,
	MOVE, 90, 38,
	LINE, 82, 52, BLACK,
	MOVE, 84, 52,
	LINE, 77, 38, BLACK,
	PAINT, 70, 32, WHITE, BLUE33,

	/*
	 * The "B" in DIAB.
	 */
	MOVE, 107, 28,
	LINE, 134, 28, BLACK,
	ARC, 134, 38, 144, 38, BLACK,
	ARC, 140, 38, 140, 42, BLACK,
	MOVE, 140, 43,
	ARC, 140, 47, 144, 47, BLACK,
	ARC, 134, 47, 134, 57, BLACK,
	LINE, 107, 57, BLACK,
	LINE, 107, 28, BLACK,
	MOVE, 108, 29,
	LINE, 134, 29, BLACK,
	ARC, 134, 38, 143, 38, BLACK,
	ARC, 140, 38, 140, 41, BLACK,
	MOVE, 140, 44,
	ARC, 140, 47, 143, 47, BLACK,
	ARC, 134, 47, 134, 56, BLACK,
	LINE, 108, 56, BLACK,
	LINE, 108, 29, BLACK,
	MOVE, 139, 42,
	LINE, 139, 43, BLACK,
	MOVE, 115, 35,
	LINE, 132, 35, BLACK,
	ARC, 132, 38, 132, 41, BLACK,
	LINE, 115, 41, BLACK,
	LINE, 115, 35, BLACK,
	MOVE, 116, 36,
	LINE, 132, 36, BLACK,
	ARC, 132, 38, 132, 40, BLACK,
	LINE, 116, 40, BLACK,
	LINE, 116, 36, BLACK,
	MOVE, 115, 45,
	LINE, 132, 45, BLACK,
	ARC, 132, 48, 132, 51, BLACK,
	LINE, 115, 51, BLACK,
	LINE, 115, 45, BLACK,
	MOVE, 116, 46,
	LINE, 132, 46, BLACK,
	ARC, 132, 48, 132, 50, BLACK,
	LINE, 116, 50, BLACK,
	LINE, 116, 46, BLACK,

	ENDLIST
};

/*
 * Structure used to change the mode of the TTY driver.
 */
struct	termio	tty;

/*
 * Character output buffer.
 */
char	buf[4096];



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	Register WINDOW	 *wp;
	char		 c;
	struct	 flgdata flagmod;
	struct	 icondat ic;
	WINDOW		 *wastream();

	if (argc != 1) {
		errexit("usage: diab\n");
	}
	if (wintest(STDIN) < 0) {
		errexit("diab: not a window\n");
	}

	/*
	 * Change the TTY mode.
	 */
	ioctl(STDIN, TCSETA, &tty);

	/*
	 * Modify the window flags so input from the keyboard will be ignored.
	 */
	flagmod.fl_flags = W_IKYBRD;
	winflgs(STDIN, &flagmod);

	/*
	 * Set up the exit icon.
	 */
	ic.id_xorg = 0;
	ic.id_yorg = 0;
	ic.id_xsz = 156;
	ic.id_ysz = 153;
	ic.id_seq[0] = 'A';
	ic.id_seq[1] = '\0';
	ic.id_imsk = 0;
	ic.id_flags = I_BEGIN;
	if (winicon(STDIN, &ic) < 0) {
		errexit("diab: failed to set up icon\n\r");
	}

	wp = wastream(STDOUT, &buf[0], 4096);
	wputstr(wp, "\033:5;5O");
	grwrite(wp, &grtab[0]);
	wflush(wp);
	while (read(STDIN, &c, 1) != 1)
		;

	exit(0);
}	/* end of main() */



/*
 * Function used to output graphics.
 */

grwrite(wp, gp)
Register WINDOW	*wp;
Register short	*gp;
{
	while (*gp != ENDLIST) {

		switch (*gp++) {

		case MOVE:
			wmove(wp, *gp, *(gp + 1));
			gp += 2;
			break;

		case ARC:
			wcolor(wp, *(gp + 4));
			warc(wp, *gp, *(gp + 1), *(gp + 2), *(gp + 3));
			gp += 5;
			break;

		case PAINT:
			wcolor(wp, *(gp + 2));
			wssbgfg(wp, *(gp + 3), *(gp + 2));
			wpaint(wp, *gp, *(gp + 1));
			gp += 4;
			break;

		case LINE:
			wcolor(wp, *(gp + 2));
			wline(wp, *gp, *(gp + 1));
			gp += 3;
			break;
		}
	}

	return;
}	/* end of grwrite() */



/*
 * Write an error message and exit with error status.
 */

errexit(s)
char	*s;
{
	write(STDERR, s, strlen(s));

	exit(1);
}	/* end of errexit() */



/*
 * Avoid extra code from the C library.
 */

exit(stat)
int	stat;
{
	_exit(stat);
}	/* end of exit() */
