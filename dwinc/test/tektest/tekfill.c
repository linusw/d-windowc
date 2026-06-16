/* tekfill.c */

#include	<stdio.h>

main(argc, argv)
int	argc;
char	**argv;
{
	int	x1;
	int	y1;
	int	x2;
	int	y2;
	int	cindex;

	if (argc != 6) {
		fprintf(stderr, "usage: tekfill x1 y1 x2 y2 color-index\n");
		exit(1);
	}
	x1 = atoi(*(argv + 1));
	y1 = atoi(*(argv + 2));
	x2 = atoi(*(argv + 3));
	y2 = atoi(*(argv + 4));
	cindex = atoi(*(argv + 5));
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
	if (cindex > 15) {
		cindex = 15;
	}
	putchar(cindex + '0');

	exit(0);
}
