/* abcconv.c */

/*
 * This program converts an ABC1600 font file to a header file which together
 * with the 'fontgen' program can be used to create a font file for the
 * D-WindowC window handler.
 * NOTE: It must be run on a M68000 CPU.
 */

/* 1986-02-27, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>



/*
 * The header of the ABC1600 font files.
 */
typedef	struct {
	unsigned short	cg_magic;
	unsigned short	cg_stat;
	unsigned short	cg_fnumb;
	unsigned short	cg_fxsiz;
	unsigned short	cg_fysiz;
	unsigned char	cg_firstc;
	unsigned char	cg_lastc;
	unsigned short	cg_bwidth;
	unsigned short	cg_dumpl;
	unsigned char	cg_baslin;
	unsigned char	cg_pad[22];
} cgenblk;



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	unsigned char	*bdump;
	int		fd;
	int		i;
	cgenblk		head;
	char		*malloc();

	if (argc != 2) {
		fprintf(stderr, "usage: abcconv filename\n");
		exit(1);
	}
	if ((fd = open(*(argv + 1), 0)) < 0) {
		fprintf(stderr, "abcconv: cannot open input file\n");
		exit(1);
	}
	if (read(fd, (char *)&head, sizeof(cgenblk)) != sizeof(cgenblk) ||
	    head.cg_magic != (unsigned short)0xffff) {
		goto illformat;
	}
	if (head.cg_stat & 1) {
		fprintf(stderr, "abcconv: must be a Portrait mode file\n");
		exit(1);
	}
	if ((bdump = (unsigned char *)malloc(head.cg_dumpl + 2)) == NULL) {
		fprintf(stderr, "abcconv: failed to allocate memory\n");
		exit(1);
	}
	if (read(fd, (char *)bdump, head.cg_dumpl + 2) != head.cg_dumpl) {
illformat:
		fprintf(stderr, "abcconv: illegal format of input file\n");
		exit(1);
	}
	close(fd);

	/*
	 * Generate the header file.
	 */
	printf("/*\n");
	printf(" * The font header.\n");
	printf(" */\n");
	printf("struct\tchargen\thead = {\n");
	printf("\tCG_MAGIC,\t/* cg_magic */\n");
	printf("\t%d,\t\t/* cg_xfbs */\n", head.cg_fxsiz);
	printf("\t%d,\t\t/* cg_yfbs */\n", head.cg_fysiz);
	printf("\t%d,\t\t/* cg_bas */\n", head.cg_baslin);
	if (head.cg_firstc >= ' ' && head.cg_firstc <= '~') {
		printf("\t'%c',\t\t/* cg_min */\n", head.cg_firstc);
	}
	else {
		printf("\t0x%02x,\t\t/* cg_min */\n", head.cg_firstc);
	}
	if (head.cg_lastc >= ' ' && head.cg_lastc <= '~') {
		printf("\t'%c',\t\t/* cg_max */\n", head.cg_lastc);
	}
	else {
		printf("\t0x%02x,\t\t/* cg_max */\n", head.cg_lastc);
	}
	printf("\t\"\"\n};\n");
	printf("\n");
	printf("/*\n");
	printf(" * The bitmap for the fonts.\n");
	printf(" */\n");
	printf("word\tbitmap[] = {\n");

	/*
	 * Generate the bitmaps for all the symbols.
	 */
	for (i = head.cg_firstc ; i <= head.cg_lastc ; i++) {
		if (i >= ' ' && i <= '~') {
			printf("\t/* %c */\n", i);
		}
		else {
			printf("\t/* 0x%02x */\n", i);
		}
		chrbmap(i, &head, bdump);
	}
	printf("};\n");

	exit(0);
}	/* end of main() */



/*
 * Output the bitmap for one symbol.
 */

#define	TSTBIT(x, y)	((*(bp + y * hp->cg_bwidth + (x >> 3)) >> (7 - (x & 7))) & 1)

chrbmap(c, hp, bp)
int		c;
cgenblk		*hp;
unsigned char	*bp;
{
	int		cpl;
	int		left;
	int		down;
	int		size;
	int		count;
	int		tdown;
	int		xsiz;
	int		ysiz;
	int		txsiz;
	int		tleft;
	unsigned short	mask;
	unsigned short	wrd;

	c -= hp->cg_firstc;
	cpl = 8 * hp->cg_bwidth;
	cpl /= hp->cg_fxsiz;
	left = c % cpl;
	left *= hp->cg_fxsiz;
	down = c / cpl;
	down *= hp->cg_fysiz;
	down += hp->cg_fysiz - 1;
	size = hp->cg_fxsiz;
	count = 0;
	while (size > 0) {
		tdown = down;
		ysiz = hp->cg_fysiz;
		xsiz = size;
		if (xsiz > 8 * sizeof(unsigned short)) {
			xsiz = 8 * sizeof(unsigned short);
		}
		while (--ysiz >= 0) {
			txsiz = xsiz;
			tleft = left;
			mask = 1;
			wrd = 0;
			while (--txsiz >= 0) {
				if (TSTBIT(tleft, tdown)) {
					wrd |= mask;
				}
				mask <<= 1;
				tleft++;
			}
			if (count == 0) {
				putchar('\t');
			}
			else {
				putchar(' ');
			}
			printf("0x%04x,", wrd);
			if (++count == 8) {
				putchar('\n');
				count = 0;
			}
			tdown--;
		}
		size -= 8 * sizeof(unsigned short);
		left += 8 * sizeof(unsigned short);
	}
	if (count > 0) {
		putchar('\n');
	}

	return;
}	/* end of chrbmap() */
