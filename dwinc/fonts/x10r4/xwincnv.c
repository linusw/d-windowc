/* xwincnv.c */

/*
 * This program converts the fonts delivered with X Window V10R4 to a C
 * header file which can be used to produce fonts for the D-WindowC window
 * handler.
 */

#include	<stdio.h>

#define		CHARPERFONT	256
#define		WORDBITS	(8 * sizeof(unsigned short))

/*
 * Macro used to compute the number of bytes occupied by a font bitmap.
 */
#define	BITMAPSZ(w, h)	(((((w) + WORDBITS - 1) >> 3) & ~1) * (h))

/*
 * Header for the X Window font files.
 */
struct	fontdata {
	short	f_chars[5];
	short	f_first;
	short	f_last;
	short	f_larray[2];
	short	f_basl;
	short	f_spci;
	short	f_fixw;
};

struct	bitmap {
	short	bm_address[2];
	short	bm_width;
	short	bm_height;
	short	bm_bpp;
};

int	Smallflag = 0;		/* make the output file small */
int	Count = 0;		/* counter */

main(argc, argv)
int	argc;
char	**argv;
{
	int		 fd;
	int		 fontsize;
	int		 maxwidth;
	int		 i;
	int		 j;
	char		 *filename;
	char		 *fontp;
	short		 *leftareap;
	short		 *leftarrayp;
	struct	fontdata font;
	char		 *malloc();

	if (argc > 1) {
		if (strcmp("-s", *(argv + 1)) == 0) {
			Smallflag = 1;
			argv++;
			argc--;
		}
	}
	if (argc != 3) {
		fprintf(stderr, "usage: xwincnv [-s] <in-file> <string>\n");
		exit(1);
	}
	filename = *(argv + 1);

	/*
	 * Open the original font file.
	 */
	if ((fd = open(filename, 0)) < 0) {
		fprintf(stderr, "xwincnv: failed to open %s\n", filename);
		exit(1);
	}

	/*
	 * Read the header.
	 */
	if (read(fd, (char *)&font, sizeof(struct fontdata)) != sizeof(struct fontdata)) {
		fprintf(stderr, "%s: failed to reader font header\n", filename);
		exit(1);
	}

	/*
	 * Swap the bytes of all shorts in the structure.
	 */
	swapshorts((short *)&font, sizeof(struct fontdata) / sizeof(short));

	/*
	 * Read the font box bitmaps.
	 */
	fontsize = BITMAPSZ(((struct bitmap *)&font.f_chars[0])->bm_width,
			    ((struct bitmap *)&font.f_chars[0])->bm_height);
	if ((fontp = malloc(fontsize)) == NULL) {
		fprintf(stderr, "xwincnv: memory allocation failure\n");
		exit(1);
	}
	bzero(fontp, fontsize);
	lseek(fd, (long)font.f_chars[0], 0);
	if (read(fd, fontp, fontsize) != fontsize) {
		fprintf(stderr, "%s: failed to read character bitmaps\n", filename);
		exit(1);
	}
	swapshorts((short *)fontp, fontsize / 2);

	/*
	 * Allocate space for arrays pointing out the character bitmaps.
	 */
	if ((leftareap = (short *)malloc((CHARPERFONT + 1) * sizeof(short))) == NULL ||
	    (leftarrayp = (short *)malloc((CHARPERFONT + 1) * sizeof(short))) == NULL) {
		fprintf(stderr, "xwincnv: memory allocation failure\n");
		exit(1);
	}
	bzero(leftareap, (CHARPERFONT + 1) * sizeof(short));
	if (font.f_fixw != 0) {

		/*
		 * Fixed font width.
		 */
		j = 0;
		for (i = font.f_first ; i <= font.f_last + 1 ; i++) {
			*(leftareap + i) = j;
			j += font.f_fixw;
		}
		fprintf(stderr, "%s: fixed font width\n", filename);
	}
	else {

		/*
		 * Variable font width.
		 */
		i = (font.f_last - font.f_first + 2) * sizeof(short);
		lseek(fd, (long)font.f_larray[0], 0);
		if (read(fd, leftareap + font.f_first, i) != i) {
			fprintf(stderr, "%s: failed to read left array\n", filename);
			exit(1);
		}
		swapshorts((short *)(leftareap + font.f_first), i / sizeof(short));
		fprintf(stderr, "%s: variable font width\n", filename);
	}
	bcopy((char *)leftareap, (char *)leftarrayp, (CHARPERFONT + 1) * sizeof(short));

	/*
	 * Close the font file.
	 */
	close(fd);

	/*
	 * Compute the width array.
	 */
	maxwidth = 0;
	for (i = font.f_first ; i <= font.f_last ; i++) {
		j = *(leftarrayp + i + 1) - *(leftarrayp + i);
		if (j > maxwidth) {
			maxwidth = j;
		}
		if (j < 0) {

			/*
			 * Illegal format of left array.
			 */
			fprintf(stderr, "%s: illegal format of left array\n", filename);
			exit(1);
		}
		*(leftareap + i) = j;
	}

	/*
	 * Output the D-WindowC font header structure.
	 */
	printf("/* %s */\n\n", *(argv + 2));
	printf("/*\n");
	printf(" * The font header.\n");
	printf(" */\n");
	printf("struct\tchargen\thead = {\n");
	printf("\tCG_MAGIC,\t/* cg_magic */\n");
	printf("\t%d,\t\t/* cg_xfbs */\n", maxwidth);
	printf("\t%d,\t\t/* cg_yfbs */\n", ((struct bitmap *)&font.f_chars[0])->bm_height);
	printf("\t%d,\t\t/* cg_bas */\n", font.f_basl);
	if (font.f_first >= ' ' && font.f_first <= '~') {
		printf("\t'%c',\t\t/* cg_min */\n", font.f_first);
	}
	else {
		printf("\t0x%02x,\t\t/* cg_min */\n", font.f_first);
	}
	if (font.f_last >= ' ' && font.f_last <= '~') {
		printf("\t'%c',\t\t/* cg_max */\n", font.f_last);
	}
	else {
		printf("\t0x%02x,\t\t/* cg_max */\n", font.f_last);
	}
	printf("\t\"\"\n};\n");
	printf("\n");
	printf("/*\n");
	printf(" * The bitmaps for the font boxes.\n");
	printf(" */\n");
	printf("word\tbitmap[] = {\n");

	/*
	 * Generate the bitmaps for all the symbols.
	 */
	for (i = font.f_first ; i <= font.f_last ; i++) {
		if (Smallflag == 0) {
			if (i >= ' ' && i <= '~') {
				printf("\t/* %c */\n", i);
			}
			else {
				printf("\t/* 0x%02x */\n", i);
			}
		}
		j = 0;
		if (i == font.f_last) {
			j = 1;
		}
		chrbmap(*(leftarrayp + i), *(leftareap + i), maxwidth,
		        ((struct bitmap *)&font.f_chars[0])->bm_height,
			BITMAPSZ(((struct bitmap *)&font.f_chars[0])->bm_width, 1) / sizeof(short),
			(unsigned short *)fontp, j);
	}
	if (Count > 0) {
		putchar('\n');
	}
	printf("};\n");

	exit(0);
}	/* end of main() */



/*
 * This function outputs the bitmap for one symbol.
 */

#define	TSTBIT(x,y)	((*(sp + (y) * ws + ((x) >> 4)) >> ((x) & (WORDBITS - 1))) & 1)

chrbmap(left, width, nwidth, height, ws, sp, lastcflag)
int		left;		/* left coord. of original symbol */
int		width;		/* width of original symbol */
int		nwidth;		/* width of generated symbol */
int		height;		/* height of symbol */
int		ws;		/* width of all symbols in units of shorts */
unsigned short	*sp;		/* pointer to original symbol bitmaps */
int		lastcflag;	/* != 0 if last character in font */
{
	int		down;
	int		size;
	int		count;
	int		tdown;
	int		ysiz;
	int		xsiz;
	int		txsiz;
	int		tleft;
	int		addleft;
	int		addright;
	unsigned short	mask0;
	unsigned short	mask;
	unsigned short	wrd;

	if (width == 0) {
		size = (nwidth + WORDBITS - 1) / WORDBITS;
		size *= height;
		while (--size >= 0) {
			outhex(0);
			if (lastcflag == 0 || size > 0) {
				putchar(',');
			}
		}
		if (Count > 0 && Smallflag == 0) {
			putchar('\n');
			Count = 0;
		}
		return;
	}
	addleft = (nwidth - width) / 2;
	addright = (nwidth + WORDBITS - 1) / WORDBITS;
	addright -= (addleft + width + WORDBITS - 1) / WORDBITS;
	addright *= height;
	while (addleft >= WORDBITS) {
		size = height;
		while (--size >= 0) {
			outhex(0);
			putchar(',');
		}
		addleft -= WORDBITS;
	}
	mask0 = 1 << addleft;
	down = height - 1;
	size = width;
	while (size > 0) {
		tdown = down;
		ysiz = height;
		xsiz = size;
		if (xsiz > WORDBITS - addleft) {
			xsiz = WORDBITS - addleft;
		}
		while (--ysiz >= 0) {
			txsiz = xsiz;
			tleft = left;
			mask = mask0;
			wrd = 0;
			while (--txsiz >= 0) {
				if (TSTBIT(tleft, tdown)) {
					wrd |= mask;
				}
				mask <<= 1;
				tleft++;
			}
			outhex(wrd);
			if (lastcflag == 0 || ysiz > 0 || size > WORDBITS - addleft || addright > 0) {
				putchar(',');
			}
			tdown--;
		}
		size -= xsiz;
		left += xsiz;
		addleft = 0;
		mask0 = 1;
	}
	while (--addright >= 0) {
		outhex(0);
		if (lastcflag == 0 || addright > 0) {
			putchar(',');
		}
	}
	if (Count > 0 && Smallflag == 0) {
		putchar('\n');
		Count = 0;
	}

	return;
}	/* end of chrbmap() */



/*
 * Output a 4-digit hexadecimal number.
 */

outhex(w)
unsigned short	w;
{
	if (Smallflag == 0) {
		if (Count == 8) {
			putchar('\n');
			Count = 0;
		}
		if (Count == 0) {
			putchar('\t');
		}
		else {
			putchar(' ');
		}
		printf("0x%04x", w);
		Count++;
	}
	else {
		if (Count >= 80 - 6) {
			putchar('\n');
			Count = 0;
		}
		printf("%u", w);
		if (w < 10) {
			Count += 2;
		}
		else if (w < 100) {
			Count += 3;
		}
		else if (w < 1000) {
			Count += 4;
		}
		else if (w < 10000) {
			Count += 5;
		}
		else {
			Count += 6;
		}
	}

	return;
}	/* end of outhex() */



/*
 * This macro swaps the bytes in the indicated array consisting of shorts.
 */

swapshorts(sp, cnt)
short	*sp;
int	cnt;
{
	char	tmp;

	while (--cnt >= 0) {
		tmp = *((char *)sp);
		*((char *)sp) = *((char *)sp + 1);
		*((char *)sp + 1) = tmp;
		sp++;
	}

	return;
}	/* end of swapshorts() */



/*
 * Clear a memory block.
 */

bzero(p, sz)
char	*p;
int	sz;
{
	while (--sz >= 0) {
		*p++ = 0;
	}

	return;
}	/* end of bzero() */



/*
 * Copy a memory block.
 */

bcopy(sp, dp, sz)
char	*sp;
char	*dp;
int	sz;
{
	while (--sz >= 0) {
		*dp++ = *sp++;
	}

	return;
}	/* end of bcopy() */
