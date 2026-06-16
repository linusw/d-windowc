/* panda.c */

/*
 * This is the PANDA demo program.
 * This program supposes the window to be a VG100 window of width 272 and
 * height 248.
 */

/* 1986-08-25, Peter Andersson, Dataindustrier DIAB AB */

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
#define		CIRCLE		5
#define		SETMOD		6
#define		RSETMOD		7
#define		SETCOL		8
#define		CLEAR		9

#define		COL0		0
#define		COL1		1
#define		COL2		2
#define		COL3		3


/*
 * This array contains the layout of the Panda Bear.
 */
short	grtab[] = {
	SETMOD, 5,
	SETCOL, COL0, COL0,
	CLEAR,
	SETCOL, COL1, COL1,
	MOVE, 134, 114,
	ARC, 124, 142, 143, 165, COL1,
	ARC, 78, 134, 130, 184, COL1,
	ARC, 106, 159, 91, 190, COL1,
	ARC, 116, 120, 70, 177, COL1,
	ARC, 79, 149, 74, 120, COL1,
	ARC, 115, 229, 134, 114, COL1,
	PAINT, 90, 149, COL1, COL1,
	SETCOL, COL2, COL2,
	MOVE, 85, 186,
	ARC, 81, 199, 75, 210, COL2,
	ARC, 98, 177, 60, 189, COL2,
	ARC, 70, 189, 75, 181, COL2,
	LINE, 69, 175, COL2,
	ARC, 72, 170, 69, 164, COL2,
	ARC, 73, 158, 73, 151, COL2,
	ARC, 77, 158, 80, 163, COL2,
	ARC, 81, 178, 95, 173, COL2,
	ARC, 88, 178, 85, 186, COL2,
	MOVE, 84, 174,
	CIRCLE, 5, COL2,
	MOVE, 85, 173,
	CIRCLE, 3, COL2,
	PAINT, 85, 173, COL2, COL2,
	MOVE, 72, 159,
	CIRCLE, 2, COL2,
	PAINT, 80, 204, COL2, COL2,
	MOVE, 110, 184,
	ARC, 113, 167, 110, 151, COL2,
	ARC, 113, 167, 129, 157, COL2,
	ARC, 103, 160, 110, 184, COL2,
	MOVE, 108, 170,
	CIRCLE, 5, COL2,
	MOVE, 107, 169,
	CIRCLE, 3, COL2,
	PAINT, 107, 169, COL2, COL2,
	PAINT, 110, 179, COL2, COL2,
	MOVE, 130, 184,
	ARC, 170, 199, 144, 165, COL2,
	ARC, 155, 175, 169, 178, COL2,
	ARC, 117, 164, 161, 197, COL2,
	ARC, 147, 188, 130, 184, COL2,
	PAINT, 150, 189, COL2, COL2,
	MOVE, 58, 138,
	LINE, 60, 140, COL2,
	ARC, 68, 139, 74, 134, COL2,
	ARC, 90, 144, 105, 134, COL2,
	LINE, 108, 133, COL2,
	MOVE, 134, 102,
	ARC, 131, 98, 126, 99, COL2,
	ARC, 188, 70, 120, 69, COL2,
	ARC, 113, 66, 109, 72, COL2,
	ARC, 96, 67, 86, 77, COL2,
	ARC, 72, 72, 57, 77, COL2,
	ARC, 96, 55, 52, 57, COL2,
	ARC, 72, 55, 85, 39, COL2,
	ARC, 98, 48, 105, 35, COL2,
	ARC, 113, 54, 130, 44, COL2,
	ARC, 139, 52, 141, 63, COL2,
	ARC, 132, 71, 143, 73, COL2,
	ARC, 75, 67, 127, 103, COL2,
	PAINT, 130, 89, COL2, COL2,
	MOVE, 65, 116,
	ARC, 82, 134, 82, 110, COL2,
	ARC, 107, 84, 71, 92, COL2,
	MOVE, 65, 116,
	ARC, 58, 118, 59, 126, COL2,
	ARC, 53, 126, 47, 124, COL2,
	ARC, 45, 119, 48, 114, COL2,
	ARC, 49, 108, 54, 106, COL2,
	LINE, 73, 92, COL2,
	PAINT, 53, 129, COL2, COL2,
	SETCOL, COL1, COL1,
	MOVE, 91, 114,
	ARC, 108, 83, 72, 86, COL1,
	MOVE, 134, 103,
	ARC, 75, 68, 125, 115, COL1,
	SETMOD, 6,
	PAINT, 110, 109, COL1, COL0,
	RSETMOD, 6,
	MOVE, 131, 42,
	ARC, 120, 64, 140, 62, COL1,
	MOVE, 131, 42,
	ARC, 139, 50, 143, 63, COL1,
	PAINT, 145, 54, COL1, COL1,
	SETCOL, COL3, COL3,
	MOVE, 122, 64,
	ARC, 133, 71, 142, 64, COL3,
	MOVE, 138, 61,
	LINE, 135, 65, COL3,
	MOVE, 130, 59,
	LINE, 130, 65, COL3,
	MOVE, 90, 79,
	LINE, 92, 69, COL3,
	MOVE, 101, 80,
	LINE, 102, 73, COL3,
	MOVE, 75, 87,
	LINE, 74, 77, COL3,
	MOVE, 60, 82,
	LINE, 62, 74, COL3,
	SETCOL, COL2, COL2,
	MOVE, 90, 115,
	ARC, 115, 229, 109, 113, COL2,
	ENDLIST
};

/*
 * Colour map array.
 */
int	coltab[] = {
	1,
	0,
	0,
	1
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
	Register int	 i;
	Register int	 j;
	Register int	 k;
	Register int	 code;
	char		 c;
	struct	 flgdata flagmod;
	struct	 icondat ic;
	WINDOW		 *wastream();

	if (argc != 1) {
		errexit("usage: panda\n");
	}
	if (wintest(STDIN) != 0) {
		errexit("panda: not a window\n");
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
	 * Set the colour menu icons.
	 */
	wp = wastream(STDOUT, &buf[0], 4096);
	ic.id_xorg = 211;
	ic.id_xsz = 22;
	ic.id_ysz = 22;
	ic.id_seq[1] = '\0';
	ic.id_imsk = 0;
	ic.id_flags = I_BEGIN | I_RQST;
	j = 217;
	code = 2;
	for (k = 0 ; k < 2 ; k++) {
		for (i = 0 ; i < 7 ; i++) {
			ic.id_yorg = j;
			ic.id_seq[0] = code + 'A';
			if (winicon(STDIN, &ic) != 0) {
				errexit("panda: failed to set up icons\n\r");
			}
			wmove(wp, ic.id_xorg, j);
			wcolor(wp, code);
			wfill(wp, ic.id_xorg + 21, j + 21);
			wmove(wp, ic.id_xorg - 2, j - 2);
			wcolor(wp, 0);
			wline(wp, ic.id_xorg + 23, j - 2);
			wline(wp, ic.id_xorg + 23, j + 23);
			wline(wp, ic.id_xorg - 2, j + 23);
			wline(wp, ic.id_xorg - 2, j - 2);
			j -= 34;
			code++;
		}
		ic.id_xorg = 241;
		j = 217;
	}
	wputstr(wp, "\033:;;199;247L");
	coltab[1] = 7;
	coltab[2] = 4;
	code = 1;
	j = 2;

	for ( ; ; ) {
		grwrite(wp, &grtab[0]);
		wflush(wp);
		for ( ; ; ) {
			if (read(STDIN, &c, 1) == 1) {
				if ((i = c - 'A') >= 2 && i < 16) {
					if (coltab[code] != i) {
						coltab[j] = i;
						code = j;
						if (j == 2) {
							j = 1;
						}
						else {
							j = 2;
						}
						break;
					}
				}
			}
		}
	}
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
			wcolor(wp, coltab[*(gp + 4)]);
			warc(wp, *gp, *(gp + 1), *(gp + 2), *(gp + 3));
			gp += 5;
			break;

		case PAINT:
			wcolor(wp, coltab[*(gp + 2)]);
			wepaint(wp, *gp, *(gp + 1), coltab[*(gp + 3)]);
			gp += 4;
			break;

		case LINE:
			wcolor(wp, coltab[*(gp + 2)]);
			wline(wp, *gp, *(gp + 1));
			gp += 3;
			break;

		case CIRCLE:
			wcolor(wp, coltab[*(gp + 1)]);
			wcircle(wp, *gp);
			gp += 2;
			break;

		case SETMOD:
			wpsm(wp, *gp++);
			break;

		case RSETMOD:
			wprm(wp, *gp++);
			break;

		case SETCOL:
			wssbgfg(wp, coltab[*gp], coltab[*(gp + 1)]);
			gp += 2;
			break;

		case CLEAR:
			wclrall(wp);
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
 * Avoid loading code from the C library.
 */

exit(stat)
int	stat;
{
	_exit(stat);
}	/* end of exit() */
