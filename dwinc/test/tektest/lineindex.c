/* lineindex.c */

/*
 * This command is used to change the line index for a Tektronix 4100 series
 * terminal.
 */

#include	<stdio.h>

main(argc, argv)
int	argc;
char	**argv;
{
	int	lineindex;
	int	tmp;

	if (argc != 2) {
		fprintf(stderr, "usage: lineindex lineindex\n");
		exit(1);
	}
	lineindex = atoi(*(argv + 1));
	putchar('\033');
	putchar('M');
	putchar('L');
	tmp = 0;
	if (lineindex < 0) {
		lineindex = -lineindex;
		tmp = 1;
	}
	putchar(((lineindex >> 10) & 0x3f) | 0x40);
	putchar(((lineindex >> 4) & 0x3f) | 0x40);
	if (tmp != 0) {
		tmp = (lineindex & 0x0f) | 0x20;
	}
	else {
		tmp = (lineindex & 0x0f) | 0x30;
	}
	putchar(tmp);

	exit(0);
}
