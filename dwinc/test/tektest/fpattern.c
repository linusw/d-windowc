/* fpattern.c */

#include	<stdio.h>

main(argc, argv)
int	argc;
char	**argv;
{
	int	x1;
	int	y1;
	int	x2;
	int	y2;
	int	x3;
	int	y3;
	int	x4;
	int	y4;
	int	fno;
	int	tmp;

	if (argc != 2) {
		fprintf(stderr, "usage: fpattern fill-pattern-number\n");
		exit(1);
	}
	fno = atoi(*(argv + 1));
	x1 = 0;
	y1 = 0;
	x2 = 4095;
	y2 = 0;
	x3 = 4095;
	y3 = 4095;
	x4 = 0;
	y4 = 4095;

	putchar('\033');
	putchar('M');
	putchar('P');
	tmp = 0;
	if (fno < 0) {
		fno = -fno;
		tmp = 1;
	}
	putchar(((fno >> 10) & 0x3f) | 0x40);
	putchar(((fno >> 4) & 0x3f) | 0x40);
	if (tmp != 0) {
		tmp = (fno & 0x0f) | 0x20;
	}
	else {
		tmp = (fno & 0x0f) | 0x30;
	}
	putchar(tmp);

	putchar('\033');
	putchar('L');
	putchar('P');
	putchar(((y1 >> 7) & 0x1f) + ' ');
	putchar(((y1 & 3) << 2) | (x1 & 3) + '`');
	putchar(((y1 >> 2) & 0x1f) + '`');
	putchar(((x1 >> 7) & 0x1f) + ' ');
	putchar(((x1 >> 2) & 0x1f) + '@');
	putchar('0');

	putchar('\033');
	putchar('L');
	putchar('G');
	putchar(((y2 >> 7) & 0x1f) + ' ');
	putchar(((y2 & 3) << 2) | (x2 & 3) + '`');
	putchar(((y2 >> 2) & 0x1f) + '`');
	putchar(((x2 >> 7) & 0x1f) + ' ');
	putchar(((x2 >> 2) & 0x1f) + '@');

	putchar('\033');
	putchar('L');
	putchar('G');
	putchar(((y3 >> 7) & 0x1f) + ' ');
	putchar(((y3 & 3) << 2) | (x3 & 3) + '`');
	putchar(((y3 >> 2) & 0x1f) + '`');
	putchar(((x3 >> 7) & 0x1f) + ' ');
	putchar(((x3 >> 2) & 0x1f) + '@');

	putchar('\033');
	putchar('L');
	putchar('G');
	putchar(((y4 >> 7) & 0x1f) + ' ');
	putchar(((y4 & 3) << 2) | (x4 & 3) + '`');
	putchar(((y4 >> 2) & 0x1f) + '`');
	putchar(((x4 >> 7) & 0x1f) + ' ');
	putchar(((x4 >> 2) & 0x1f) + '@');

	putchar('\033');
	putchar('L');
	putchar('E');

	exit(0);
}
