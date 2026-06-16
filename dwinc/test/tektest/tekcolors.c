/* tekfill.c */

#include	<stdio.h>

main()
{
	int	x1;
	int	y1;
	int	x2;
	int	y2;
	int	cindex;
	int	i;

	cindex = 0;
	x1 = 0;
	x2 = 40 - 1;
	y1 = 0;
	y2 = 40 - 1;
	for (i = 0 ; i < 16 ; i++) {
		putchar('\033');
		putchar('R');
		putchar('R');
		putchar(((y1 >> 7) & 0x1f) + ' ');
		putchar(((y1 & 3) << 2) | (x1 & 3) + '`');
		putchar(((y1 >> 2) & 0x1f) + '`');
		putchar(((x1 >> 7) & 0x1f) + ' ');
		putchar(((x1 >> 2) & 0x1f) + '@');
		putchar(((y2 >> 7) & 0x1f) + ' ');
		putchar(((y2 & 3) << 2) | (x2 & 3) + '`');
		putchar(((y2 >> 2) & 0x1f) + '`');
		putchar(((x2 >> 7) & 0x1f) + ' ');
		putchar(((x2 >> 2) & 0x1f) + '@');
		putchar(cindex + '0');
		cindex++;
		x1 += 40;
		x2 += 40;
	}

	exit(0);
}
