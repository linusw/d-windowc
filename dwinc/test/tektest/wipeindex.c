/* wipeindex.c */

/*
 * This command is used to change the wipe index for a Tektronix 4100 series
 * terminal.
 */

#include	<stdio.h>

main(argc, argv)
int	argc;
char	**argv;
{
	int	wipeindex;
	int	tmp;

	if (argc != 2) {
		fprintf(stderr, "usage: wipeindex wipeindex\n");
		exit(1);
	}
	wipeindex = atoi(*(argv + 1));
	putchar('\033');
	putchar('R');
	putchar('A');
	putchar('1');
	tmp = 0;
	if (wipeindex < 0) {
		wipeindex = -wipeindex;
		tmp = 1;
	}
	putchar(((wipeindex >> 10) & 0x3f) | 0x40);
	putchar(((wipeindex >> 4) & 0x3f) | 0x40);
	if (tmp != 0) {
		tmp = (wipeindex & 0x0f) | 0x20;
	}
	else {
		tmp = (wipeindex & 0x0f) | 0x30;
	}
	putchar(tmp);
	putchar('0');

	exit(0);
}
