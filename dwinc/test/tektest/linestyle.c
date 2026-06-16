/* linestyle.c */

/*
 * This command is used to change the line style for a Tektronix 4100 series
 * terminal.
 */

#include	<stdio.h>

main(argc, argv)
int	argc;
char	**argv;
{
	int	linestyle;
	int	tmp;

	if (argc != 2) {
		fprintf(stderr, "usage: linestyle linestyle\n");
		exit(1);
	}
	linestyle = atoi(*(argv + 1));
	putchar('\033');
	putchar('M');
	putchar('V');
	tmp = 0;
	if (linestyle < 0) {
		linestyle = -linestyle;
		tmp = 1;
	}
	putchar(((linestyle >> 10) & 0x3f) | 0x40);
	putchar(((linestyle >> 4) & 0x3f) | 0x40);
	if (tmp != 0) {
		tmp = (linestyle & 0x0f) | 0x20;
	}
	else {
		tmp = (linestyle & 0x0f) | 0x30;
	}
	putchar(tmp);

	exit(0);
}
