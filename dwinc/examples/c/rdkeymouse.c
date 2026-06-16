/* rdkeymouse.c */

/*
 * This program shows how to simultaneously read the keyboard and the mouse
 * using a function in the DWINC library.
 * To compile this program, enter the command:
 *
 *	cc rdkeymouse.c -ldwinc -o rdkeymouse
 */

/* 1988-01-12, Diab Data AB */

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<dwinc/vg100io.h>

#define		WSTREAM		0

main()
{
	int			x;
	int			y;
	int			b;
	WINDOW			*wp;
	char			buf[256];
	WINDOW			*wastream();
	struct		termio	tsav;
	static	struct	termio	t;

	/*
	 * Set the window to raw mode so we does not have to press CR
	 * all the time.
	 */
	ioctl(WSTREAM, TCGETA, &tsav);
	t.c_cflag = tsav.c_cflag;	
	ioctl(WSTREAM, TCSETA, &t);
	wp = wastream(WSTREAM,&buf[0], 256);
	b = 0;
	while (b != '\177') {
		switch (wrdkmous(wp, 2, &x, &y, &b)) {
		case WEOF:
			b = '\177';
			break;
		case 0:
			wputstr(wp, "Mouse: x = ");
			witoa(wp, x);
			wputstr(wp, ", y = ");
			witoa(wp, y);
			wputstr(wp, ", b = ");
			witoa(wp, b);
			wputstr(wp, "\r\n");
			break;
		case 1:
			if (b == '\177') {
				continue;
			}
			wputstr(wp, "Key: ");
			if (b >= ' ' && b <= '~') {
				wputc(wp, '\'');
				wputc(wp, b);
				wputc(wp, '\'');
			}
			else {
				witoa(wp, b);
			}
			wputstr(wp, "\r\n");
			break;
		}
	}
	ioctl(WSTREAM, TCSETA, &tsav);

	exit(0);
}
