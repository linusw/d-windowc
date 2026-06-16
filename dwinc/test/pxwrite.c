main(argc, argv)
int	argc;
char	**argv;
{
	int	x1;
	int	y1;
	int	x2;
	int	y2;
	int	n;

	x1 = atoi(*(argv + 1));
	y1 = atoi(*(argv + 2));
	x2 = atoi(*(argv + 3));
	y2 = atoi(*(argv + 4));

	if (x1 <= x2) {
		n = x2 - x1 + 1;
	}
	else {
		n = x1 - x2 + 1;
	}
	if (y1 <= y2) {
		n *= y2 - y1 + 1;
	}
	else {
		n *= y1 - y2 + 1;
	}
	srand(getpid());
	printf("\033P:%d;%d;%d;%dw", x1, y1, x2, y2);
	while (--n >= 0) {
		putchar(rand() % ('`' - ' ') + ' ');
	}
	putchar('\033');
	putchar('\\');

	exit(0);
}
