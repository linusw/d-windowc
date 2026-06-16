main(argc, argv)
int	argc;
char	**argv;
{
	int	type;
	int	x;
	int	y;

	argc--;
	argv++;
	putchar('\033');
	putchar('\014');
	putchar('\034');
	while (argc >= 3) {
		type = atoi(*argv++);
		x = atoi(*argv++);
		y = atoi(*argv++);
		argc -= 3;
		putchar('\033');
		putchar('M');
		putchar('M');
		putchar(type + '0');
		putchar(((y >> 7) & 0x1f) + ' ');
		putchar(((y & 3) << 2) | (x & 3) + '`');
		putchar(((y >> 2) & 0x1f) + '`');
		putchar(((x >> 7) & 0x1f) + ' ');
		putchar(((x >> 2) & 0x1f) + '@');
	}
	putchar('\037');
	putchar('\035');
	putchar(' ');
	putchar('`');
	putchar('`');
	putchar(' ');
	putchar('@');
	putchar('\037');

	exit(0);
}
