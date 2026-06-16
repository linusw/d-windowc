/* gdemo.c */

/*
 * This program demonstrates how to use the TVDI library.
 * To compile this program, enter the command:
 *
 *	cc gdemo.c -lgcard -ltvdi -lmmr -o gdemo
 */

/* 1986-10-10, Peter Andersson, Dataindustrier DIAB AB */


#include	<stdio.h>
#include	<vmehr1/grphcard.h>
#include	<vmehr1/tvdi.h>
#include	<vmehr1/tvdidraw.h>



/*
 * Constants.
 */
#define		XSCRSZ		1024		/* width of screen */
#define		YSCRSZ		768		/* height of screen */
#define		ROW_ORG		767		/* pixel row for origin */
#define		COL_ORG		0		/* word number for origin */
#define		MEM_WIDTH	512		/* frame buffer width (words) */
#define		BITPPIX		8		/* bits per pixel */
#define		XMSAV		0		/* x coord. of mouse save area */
#define		YMSAV		(-32)		/* y coord. of mouse save area */
#define		XWRKORG		32		/* origin of work area - x */
#define		YWRKORG		(-256)		/* origin of work area - y */
#define		XWRKSZ		(1024 - 32)	/* width of work area */
#define		YWRKSZ		256		/* height of work area */
#define		XSYMBSZ		9		/* width of symbols */
#define		YSYMBSZ		14		/* height of symbols */

/*
 * Colour constants.
 */
#define		BLACK		0
#define		WHITE		1
#define		RED		2
#define		GREEN		3
#define		BLUE		4
#define		CYAN		5
#define		MAGENTA		6
#define		YELLOW		7



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	int			 fd;		/* file descriptor */
	int			 sgn;		/* symbol generator number */
	int			 colors;	/* number of colors supported */
	char			 *name;		/* name of this program */
	char			 *pfile;	/* parameter file name */
	struct		extdata	 pfd;		/* used to read parameter file */
	struct		acrtcp	 gca;		/* used to obtain addresses to the graphic card */
	config			 tvdi;		/* used to initialize the TVDI */
	extern	unsigned char	 Paltbl[];
	extern		 symbghd Shead;
	extern		 word	 Symbols[];

	if (argc < 1) {
		name = "gdemo";
	}
	else {
		name = *argv;
	}
	if (argc > 2) {
		fprintf(stderr, "usage: %s [parameter-file]\n", name);
		exit(1);
	}
	if (argc > 1) {
		pfile = *(argv + 1);
	}
	else {
		pfile = ".gparam";
	}


	/*
	 * Read the parameter file.
	 */
	if ((fd = open(pfile, 0)) < 0) {
		fprintf(stderr, "%s: failed to open parameter file\n", name);
		exit(1);
	}
	if (gc_rdpar(fd, &pfd) != 0) {
		fprintf(stderr, "%s: parameter file is illegal\n", name);
		exit(1);
	}

	/*
	 * Get addresses to the graphic card.
	 */
	if (gc_addr(0, &gca) != 0) {
		fprintf(stderr, "%s: you must be super user to run this program\n", name);
		exit(1);
	}

	/*
	 * Initialize the graphic card.
	 */
	colors = gc_init(&pfd, &Paltbl[0]);

	/*
	 * Initialize the MMR.
	 */
	if (m_init(MR_LISTS) != 0) {
		fprintf(stderr, "%s: failed to initialize the MMR\n", name);
		exit(1);
	}

	/*
	 * Initialize the TVDI.
	 */
	tvdi.cf_scsz.s_x = XSCRSZ;
	tvdi.cf_scsz.s_y = YSCRSZ;
	tvdi.cf_rorg = ROW_ORG;
	tvdi.cf_corg = COL_ORG;
	tvdi.cf_mwidth = MEM_WIDTH;
	tvdi.cf_bppix = BITPPIX;
	tvdi.cf_colrs = colors;
	tvdi.cf_msav.p_x = XMSAV;
	tvdi.cf_msav.p_y = YMSAV;
	tvdi.cf_wrk.r_o.p_x = XWRKORG;
	tvdi.cf_wrk.r_s.s_x = XWRKSZ;
	tvdi.cf_wrk.r_o.p_y = YWRKORG;
	tvdi.cf_wrk.r_s.s_y = YWRKSZ;
	tvdi.cf_mpos.p_x = XSCRSZ / 2;
	tvdi.cf_mpos.p_y = YSCRSZ / 2;
	tvdi.cf_regs.cf_areg = gca.ap_aregp;
	tvdi.cf_regs.cf_sreg = gca.ap_sregp;
	tvdi.cf_regs.cf_creg = gca.ap_cwregp;
	tvdi.cf_regs.cf_crreg = gca.ap_crregp;
	tvdi.cf_regs.cf_drd = gca.ap_drdp;
	tvdi.cf_regs.cf_dstat = gca.ap_dstatp;
	v_init(&tvdi);

	/*
	 * Set up a symbol generator.
	 */
	if ((sgn = v_defsgen(&Shead)) < 0 || v_defsymb(sgn, Shead.sh_min, Shead.sh_max, &Symbols[0]) < 0) {
		fprintf(stderr, "%s: failed to define symbol generator\n", name);
		exit(1);
	}

	/*
	 * Tell the TVDI to use the defined symbol generator.
	 */
	v_pdraw();
	v_sgchange(sgn);
	v_edraw();

	/*
	 * Now we are ready to start the demo.
	 */
	symbdemo();
	linedemo();
	filldemo();
	circledemo();
	polyfilldemo();

	exit(0);
}	/* end of main() */



/*
 * This function writes some text. It also scrolls an area of the screen.
 */

static
symbdemo()
{
	int	len;		/* string length */
	int	color;		/* color */
	int	y;		/* y coordinate */
	int	i;		/* loop index */
	char	*s;		/* pointer to string to display */

	s = "Normal scroll   Normal scroll   Normal scroll   Normal scroll   Normal scroll";
	len = strlen(s);
	color = 1;
	v_pdraw();
	v_scon();
	for (y = YSCRSZ - YSYMBSZ ; y >= YSCRSZ - 16 * YSYMBSZ ; y -= YSYMBSZ) {
		v_mvscur(0, y);
		v_symcol(0, color);
		if (++color > 15) {
			color = 1;
		}
		v_swrit(s, len);
	}
	for (i = 0 ; i < 25 ; i++) {
		v_scroll(YSCRSZ - 16 * YSYMBSZ, YSCRSZ - 1, YSYMBSZ);
		v_mvscur(0, YSCRSZ - 16 * YSYMBSZ);
		v_symcol(0, color);
		if (++color > 15) {
			color = 1;
		}
		v_swrit(s, len);
	}
	v_scroll(YSCRSZ - 16 * YSYMBSZ, YSCRSZ - 1, YSYMBSZ);
	v_mvscur(0, YSCRSZ - 16 * YSYMBSZ);
	v_edraw();
	sleep(3);

	s = "Reverse scroll   Reverse scroll   Reverse scroll   Reverse scroll   Reverse scroll";
	len = strlen(s);
	color = 1;
	v_pdraw();
	v_clear(0, XSCRSZ - 1, YSCRSZ - 16 * YSYMBSZ, YSCRSZ - 1);
	for (y = YSCRSZ - 16 * YSYMBSZ ; y <= YSCRSZ - YSYMBSZ ; y += YSYMBSZ) {
		v_mvscur(0, y);
		v_symcol(0, color);
		if (++color > 15) {
			color = 1;
		}
		v_swrit(s, len);
	}
	for (i = 0 ; i < 25 ; i++) {
		v_scroll(YSCRSZ - 16 * YSYMBSZ, YSCRSZ - 1, -YSYMBSZ);
		v_mvscur(0, YSCRSZ - YSYMBSZ);
		v_symcol(0, color);
		if (++color > 15) {
			color = 1;
		}
		v_swrit(s, len);
	}
	v_scroll(YSCRSZ - 16 * YSYMBSZ, YSCRSZ - 1, -YSYMBSZ);
	v_mvscur(0, YSCRSZ - YSYMBSZ);
	v_edraw();
	sleep(3);

	v_pdraw();
	v_scoff();
	v_edraw();

	return;
}	/* end of symbdemo() */



/*
 * This function draws lines.
 */

static
linedemo()
{
	int	i;		/* loop index */

	v_pdraw();
	v_scolrs(CYAN, BLUE);
	v_clrall();
	v_symcol(CYAN, BLACK);
	v_mvscur(0, YSCRSZ - YSYMBSZ);
	v_swrit("187 lines", 9);
	for (i = YSCRSZ - 2 * YSYMBSZ ; i >= 0 ; i -= 4) {
		v_line(0, i, XSCRSZ - 1, i);
	}
	v_edraw();
	sleep(3);

	v_pdraw();
	v_swrit(" + 256 lines", 12);
	for (i = 0 ; i < 1024 ; i += 4) {
		v_line(i, 0, i, YSCRSZ - 2 * YSYMBSZ);
	}
	v_edraw();
	sleep(3);

	v_pdraw();
	v_scolrs(WHITE, BLUE);
	v_clrall();
	for (i = 0 ; i < XSCRSZ + YSCRSZ ; i += 4) {
		v_line(i, 0, 0, i);
		v_line(XSCRSZ + YSCRSZ - i, 0, 0, i);
	}
	v_edraw();
	sleep(3);

	return;
}	/* end of linedemo() */



/*
 * This function draws filled rectangles.
 */

filldemo()
{
	int	x;
	int	y;
	int	color;

	v_pdraw();
	v_sbcolr(BLACK);
	v_clrall();
	color = 1;
	for (y = 0 ; y < YSCRSZ - XSCRSZ / 15 ; y += XSCRSZ / 15) {
		for (x = 0, color = 1 ; color < 16 ; x += XSCRSZ / 15, color++) {
			v_cfill(x + 4, YSCRSZ - 1 - y - 4, x + XSCRSZ / 15 - 4,
				YSCRSZ - 1 - y - XSCRSZ / 15 + 4, color);
		}
	}
	v_edraw();
	sleep(3);

	v_pdraw();
	x = 0;
	for (color = 1 ; color < 16 ; color++) {
		v_cfill(x, x, XSCRSZ - 1 - x, YSCRSZ - 1 - x, color);
		x += YSCRSZ / (2 * 15);
	}
	v_edraw();
	sleep(3);

	return;
}	/* end of filldemo() */



/*
 * This function draws circles.
 */

static
circledemo()
{
	int	x;
	int	y;
	int	r;
	int	i;
	char	*s;

	v_pdraw();
	v_scolrs(GREEN, RED);
	v_clrall();
	v_symcol(GREEN, RED);
	v_mvscur(0, YSCRSZ - YSYMBSZ);
	s = "Each row contains 194 circles !!!";
	v_swrit(s, strlen(s));
	for (y = 25 ; y < YSCRSZ - YSYMBSZ - 25 ; y += 50) {
		for (x = 25 ; x < XSCRSZ - 25 ; x += 5) {
			v_circ(x, y, 20);
		}
	}
	v_edraw();
	sleep(3);

	v_pdraw();
	v_clrall();
	for (i = 0 ; i < 25 ; i++) {
		v_sfcolr(RED);
		for (r = YSCRSZ / 2 - 5 ; r > 0 ; r -= 5) {
			v_circ(XSCRSZ / 2, YSCRSZ / 2, r);
		}
		v_sfcolr(GREEN);
		for (r = YSCRSZ / 2 - 5 ; r > 0 ; r -= 5) {
			v_circ(XSCRSZ / 2, YSCRSZ / 2, r);
		}
	}
	v_edraw();
	sleep(3);

	return;
}	/* end oif circledemo() */



/*
 * This function draws filled polygons.
 */

static
polyfilldemo()
{
	int			i;
	int			j;
	int			k;
	int			x;
	int			y;
	union		fpolydt	*polyp;
	static	union	fpolydt	poly[1+5*(50+1)];

	v_pdraw();
	v_sbcolr(BLACK);
	v_clrall();
	v_symcol(BLACK, WHITE);
	v_mvscur(0, YSCRSZ - YSYMBSZ);
	v_swrit("Filled polygons...", 18);
	v_edraw();
	for (i = 0 ; i < 25 ; i++) {
		j = rand() % 5 + 1;
		polyp = &poly[0];
		(polyp++)->fp_cnt = j;
		do {
			k = rand() % 45 + 5;
			(polyp++)->fp_cnt = k;
			x = rand() % XSCRSZ;
			y = rand() % (YSCRSZ - YSYMBSZ);
			polyp->fp_pnt.p_x = x;
			(polyp++)->fp_pnt.p_y = y;
			k -= 2;
			do {
				polyp->fp_pnt.p_x = rand() % XSCRSZ;
				(polyp++)->fp_pnt.p_y = rand() % (YSCRSZ - YSYMBSZ);
			} while (--k > 0);
			polyp->fp_pnt.p_x = x;
			(polyp++)->fp_pnt.p_y = y;
		} while (--j > 0);
		v_pdraw();
		v_clear(0, XSCRSZ - 1, 0, YSCRSZ - YSYMBSZ - 1);
		v_sfcolr(rand() % 15 + 1);
		v_polyfill(&poly[0], 0);
		v_edraw();
		sleep(2);
	}

	return;
}	/* end of polyfilldemo() */



/*
 * Function called by the MMR when it has to allocate more (or release)
 * memory.
 */

char *
u_sbrk(size)
long	size;		/* number of bytes to allocate (or release) */
{
	char	*p;
	char	*sbrk();

	if ((int)(p = sbrk((int)size)) == -1) {
		return((char *)NULL);
	}

	return(p);
}	/* end of u_sbrk() */



/*
 * Table used when initializing the palette.
 * Each row below contains the intensity of red, green, and blue, respectively
 * for each palette address.
 */

unsigned char	Paltbl[3*256] = {
	0, 0, 0,		/* palette address 0 */
	255, 255, 255,		/* palette address 1 */
	255, 0, 0,		/* palette address 2 */
	0, 255, 0,		/* palette address 3 */
	0, 0, 255,		/* palette address 4 */
	0, 255, 255,		/* palette address 5 */
	255, 0, 255,		/* palette address 6 */
	255, 255, 0,		/* palette address 7 */
	255, 128, 0,		/* palette address 8 */
	128, 255, 0,		/* palette address 9 */
	0, 255, 128,		/* palette address 10 */
	0, 128, 255,		/* palette address 11 */
	128, 0, 255,		/* palette address 12 */
	255, 0, 128,		/* palette address 13 */
	84, 84, 84,		/* palette address 14 */
	169, 169, 169,		/* palette address 15 */
	0, 0, 0,		/* palette address 16 */
	240, 240, 240,		/* palette address 17 */
	240, 0, 0,		/* palette address 18 */
	0, 240, 0,		/* palette address 19 */
	240, 240, 0,		/* palette address 20 */
	0, 0, 240,		/* palette address 21 */
	240, 0, 240,		/* palette address 22 */
	0, 240, 240,		/* palette address 23 */
	188, 94, 47,		/* palette address 24 */
	120, 60, 0,		/* palette address 25 */
	60, 120, 0,		/* palette address 26 */
	214, 120, 0,		/* palette address 27 */
	0, 240, 120,		/* palette address 28 */
	120, 104, 120,		/* palette address 29 */
	240, 120, 120,		/* palette address 30 */
	47, 94, 120,		/* palette address 31 */
	0, 0, 0,		/* palette address 32 */
	224, 224, 224,		/* palette address 33 */
	224, 0, 0,		/* palette address 34 */
	0, 224, 0,		/* palette address 35 */
	224, 224, 0,		/* palette address 36 */
	0, 0, 224,		/* palette address 37 */
	224, 0, 224,		/* palette address 38 */
	0, 224, 224,		/* palette address 39 */
	176, 88, 44,		/* palette address 40 */
	112, 56, 0,		/* palette address 41 */
	56, 112, 0,		/* palette address 42 */
	200, 112, 0,		/* palette address 43 */
	0, 224, 112,		/* palette address 44 */
	112, 98, 112,		/* palette address 45 */
	224, 112, 112,		/* palette address 46 */
	44, 88, 112,		/* palette address 47 */
	0, 0, 0,		/* palette address 48 */
	208, 208, 208,		/* palette address 49 */
	208, 0, 0,		/* palette address 50 */
	0, 208, 0,		/* palette address 51 */
	208, 208, 0,		/* palette address 52 */
	0, 0, 208,		/* palette address 53 */
	208, 0, 208,		/* palette address 54 */
	0, 208, 208,		/* palette address 55 */
	164, 82, 41,		/* palette address 56 */
	104, 52, 0,		/* palette address 57 */
	52, 104, 0,		/* palette address 58 */
	186, 104, 0,		/* palette address 59 */
	0, 208, 104,		/* palette address 60 */
	104, 91, 104,		/* palette address 61 */
	208, 104, 104,		/* palette address 62 */
	41, 82, 104,		/* palette address 63 */
	0, 0, 0,		/* palette address 64 */
	192, 192, 192,		/* palette address 65 */
	192, 0, 0,		/* palette address 66 */
	0, 192, 0,		/* palette address 67 */
	192, 192, 0,		/* palette address 68 */
	0, 0, 192,		/* palette address 69 */
	192, 0, 192,		/* palette address 70 */
	0, 192, 192,		/* palette address 71 */
	152, 76, 38,		/* palette address 72 */
	96, 48, 0,		/* palette address 73 */
	48, 96, 0,		/* palette address 74 */
	172, 96, 0,		/* palette address 75 */
	0, 192, 96,		/* palette address 76 */
	96, 84, 96,		/* palette address 77 */
	192, 96, 96,		/* palette address 78 */
	38, 76, 96,		/* palette address 79 */
	0, 0, 0,		/* palette address 80 */
	176, 176, 176,		/* palette address 81 */
	176, 0, 0,		/* palette address 82 */
	0, 176, 0,		/* palette address 83 */
	176, 176, 0,		/* palette address 84 */
	0, 0, 176,		/* palette address 85 */
	176, 0, 176,		/* palette address 86 */
	0, 176, 176,		/* palette address 87 */
	140, 70, 35,		/* palette address 88 */
	88, 44, 0,		/* palette address 89 */
	44, 88, 0,		/* palette address 90 */
	158, 88, 0,		/* palette address 91 */
	0, 176, 88,		/* palette address 92 */
	88, 77, 88,		/* palette address 93 */
	176, 88, 88,		/* palette address 94 */
	35, 70, 88,		/* palette address 95 */
	0, 0, 0,		/* palette address 96 */
	160, 160, 160,		/* palette address 97 */
	160, 0, 0,		/* palette address 98 */
	0, 160, 0,		/* palette address 99 */
	160, 160, 0,		/* palette address 100 */
	0, 0, 160,		/* palette address 101 */
	160, 0, 160,		/* palette address 102 */
	0, 160, 160,		/* palette address 103 */
	128, 64, 32,		/* palette address 104 */
	80, 40, 0,		/* palette address 105 */
	40, 80, 0,		/* palette address 106 */
	144, 80, 0,		/* palette address 107 */
	0, 160, 80,		/* palette address 108 */
	80, 70, 80,		/* palette address 109 */
	160, 80, 80,		/* palette address 110 */
	32, 64, 80,		/* palette address 111 */
	0, 0, 0,		/* palette address 112 */
	144, 144, 144,		/* palette address 113 */
	144, 0, 0,		/* palette address 114 */
	0, 144, 0,		/* palette address 115 */
	144, 144, 0,		/* palette address 116 */
	0, 0, 144,		/* palette address 117 */
	144, 0, 144,		/* palette address 118 */
	0, 144, 144,		/* palette address 119 */
	116, 58, 29,		/* palette address 120 */
	72, 36, 0,		/* palette address 121 */
	36, 72, 0,		/* palette address 122 */
	130, 72, 0,		/* palette address 123 */
	0, 144, 72,		/* palette address 124 */
	72, 63, 72,		/* palette address 125 */
	144, 72, 72,		/* palette address 126 */
	29, 58, 72,		/* palette address 127 */
	0, 0, 0,		/* palette address 128 */
	128, 128, 128,		/* palette address 129 */
	128, 0, 0,		/* palette address 130 */
	0, 128, 0,		/* palette address 131 */
	128, 128, 0,		/* palette address 132 */
	0, 0, 128,		/* palette address 133 */
	128, 0, 128,		/* palette address 134 */
	0, 128, 128,		/* palette address 135 */
	104, 52, 26,		/* palette address 136 */
	64, 32, 0,		/* palette address 137 */
	32, 64, 0,		/* palette address 138 */
	116, 64, 0,		/* palette address 139 */
	0, 128, 64,		/* palette address 140 */
	64, 56, 64,		/* palette address 141 */
	128, 64, 64,		/* palette address 142 */
	26, 52, 64,		/* palette address 143 */
	0, 0, 0,		/* palette address 144 */
	112, 112, 112,		/* palette address 145 */
	112, 0, 0,		/* palette address 146 */
	0, 112, 0,		/* palette address 147 */
	112, 112, 0,		/* palette address 148 */
	0, 0, 112,		/* palette address 149 */
	112, 0, 112,		/* palette address 150 */
	0, 112, 112,		/* palette address 151 */
	91, 46, 23,		/* palette address 152 */
	56, 28, 0,		/* palette address 153 */
	28, 56, 0,		/* palette address 154 */
	102, 56, 0,		/* palette address 155 */
	0, 112, 56,		/* palette address 156 */
	56, 49, 56,		/* palette address 157 */
	112, 56, 56,		/* palette address 158 */
	23, 46, 56,		/* palette address 159 */
	0, 0, 0,		/* palette address 160 */
	96, 96, 96,		/* palette address 161 */
	96, 0, 0,		/* palette address 162 */
	0, 96, 0,		/* palette address 163 */
	96, 96, 0,		/* palette address 164 */
	0, 0, 96,		/* palette address 165 */
	96, 0, 96,		/* palette address 166 */
	0, 96, 96,		/* palette address 167 */
	78, 40, 20,		/* palette address 168 */
	48, 24, 0,		/* palette address 169 */
	24, 48, 0,		/* palette address 170 */
	88, 48, 0,		/* palette address 171 */
	0, 96, 48,		/* palette address 172 */
	48, 42, 48,		/* palette address 173 */
	96, 48, 48,		/* palette address 174 */
	20, 40, 48,		/* palette address 175 */
	0, 0, 0,		/* palette address 176 */
	80, 80, 80,		/* palette address 177 */
	80, 0, 0,		/* palette address 178 */
	0, 80, 0,		/* palette address 179 */
	80, 80, 0,		/* palette address 180 */
	0, 0, 80,		/* palette address 181 */
	80, 0, 80,		/* palette address 182 */
	0, 80, 80,		/* palette address 183 */
	65, 34, 17,		/* palette address 184 */
	40, 20, 0,		/* palette address 185 */
	20, 40, 0,		/* palette address 186 */
	74, 40, 0,		/* palette address 187 */
	0, 80, 40,		/* palette address 188 */
	40, 35, 40,		/* palette address 189 */
	80, 40, 40,		/* palette address 190 */
	17, 34, 40,		/* palette address 191 */
	0, 0, 0,		/* palette address 192 */
	64, 64, 64,		/* palette address 193 */
	64, 0, 0,		/* palette address 194 */
	0, 64, 0,		/* palette address 195 */
	64, 64, 0,		/* palette address 196 */
	0, 0, 64,		/* palette address 197 */
	64, 0, 64,		/* palette address 198 */
	0, 64, 64,		/* palette address 199 */
	52, 28, 14,		/* palette address 200 */
	32, 16, 0,		/* palette address 201 */
	16, 32, 0,		/* palette address 202 */
	60, 32, 0,		/* palette address 203 */
	0, 64, 32,		/* palette address 204 */
	32, 28, 32,		/* palette address 205 */
	64, 32, 32,		/* palette address 206 */
	14, 28, 32,		/* palette address 207 */
	0, 0, 0,		/* palette address 208 */
	48, 48, 48,		/* palette address 209 */
	48, 0, 0,		/* palette address 210 */
	0, 48, 0,		/* palette address 211 */
	48, 48, 0,		/* palette address 212 */
	0, 0, 48,		/* palette address 213 */
	48, 0, 48,		/* palette address 214 */
	0, 48, 48,		/* palette address 215 */
	39, 21, 11,		/* palette address 216 */
	24, 12, 0,		/* palette address 217 */
	12, 24, 0,		/* palette address 218 */
	45, 24, 0,		/* palette address 219 */
	0, 48, 24,		/* palette address 220 */
	24, 21, 24,		/* palette address 221 */
	48, 24, 24,		/* palette address 222 */
	11, 21, 24,		/* palette address 223 */
	0, 0, 0,		/* palette address 224 */
	32, 32, 32,		/* palette address 225 */
	32, 0, 0,		/* palette address 226 */
	0, 32, 0,		/* palette address 227 */
	32, 32, 0,		/* palette address 228 */
	0, 0, 32,		/* palette address 229 */
	32, 0, 32,		/* palette address 230 */
	0, 32, 32,		/* palette address 231 */
	26, 14, 8,		/* palette address 232 */
	16, 8, 0,		/* palette address 233 */
	8, 16, 0,		/* palette address 234 */
	30, 16, 0,		/* palette address 235 */
	0, 32, 16,		/* palette address 236 */
	16, 14, 16,		/* palette address 237 */
	32, 16, 16,		/* palette address 238 */
	8, 14, 16,		/* palette address 239 */
	0, 0, 0,		/* palette address 240 */
	16, 16, 16,		/* palette address 241 */
	16, 0, 0,		/* palette address 242 */
	0, 16, 0,		/* palette address 243 */
	16, 16, 0,		/* palette address 244 */
	0, 0, 16,		/* palette address 245 */
	16, 0, 16,		/* palette address 246 */
	0, 16, 16,		/* palette address 247 */
	13, 7, 4,		/* palette address 248 */
	8, 4, 0,		/* palette address 249 */
	4, 8, 0,		/* palette address 250 */
	15, 8, 0,		/* palette address 251 */
	0, 16, 8,		/* palette address 252 */
	8, 7, 8,		/* palette address 253 */
	16, 8, 8,		/* palette address 254 */
	4, 7, 8,		/* palette address 255 */
};



/*
 * A U.S. ASCII bold font of size 9 times 14 pixels.
 */

/*
 * The symbol generator header.
 */
symbghd	Shead = {
	{		/* sh_fbs */
		9,
		14
	},
	' ',		/* sh_min */
	0x7f		/* sh_max */
};

/*
 * The bitmap for the symbol generator.
 */
word	Symbols[(0x7f-' '+1)*14] = {
	/*   */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* ! */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0000, 0x0030, 0x0030,
	0x0030, 0x0030, 0x0030, 0x0030, 0x0030, 0x0000,
	/* " */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x006c, 0x006c, 0x006c, 0x006c, 0x0000, 0x0000,
	/* # */
	0x0000, 0x0000, 0x006c, 0x006c, 0x00fe, 0x00fe, 0x006c, 0x006c,
	0x00fe, 0x00fe, 0x006c, 0x006c, 0x0000, 0x0000,
	/* $ */
	0x0000, 0x0000, 0x0028, 0x0028, 0x00fe, 0x01ab, 0x01a8, 0x00fe,
	0x002b, 0x01ab, 0x00fe, 0x0028, 0x0028, 0x0000,
	/* % */
	0x0000, 0x0000, 0x0000, 0x0086, 0x0146, 0x014c, 0x0098, 0x0030,
	0x0064, 0x00ca, 0x018a, 0x0184, 0x0000, 0x0000,
	/* & */
	0x0000, 0x0000, 0x0000, 0x017c, 0x01c6, 0x00c6, 0x016c, 0x0010,
	0x0078, 0x00cc, 0x00cc, 0x0078, 0x0000, 0x0000,
	/* ' */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0030, 0x0030, 0x0030, 0x0000, 0x0000,
	/* ( */
	0x0000, 0x0000, 0x0060, 0x0030, 0x0018, 0x000c, 0x000c, 0x000c,
	0x000c, 0x000c, 0x0018, 0x0030, 0x0060, 0x0000,
	/* ) */
	0x0000, 0x0000, 0x000c, 0x0018, 0x0030, 0x0060, 0x0060, 0x0060,
	0x0060, 0x0060, 0x0030, 0x0018, 0x000c, 0x0000,
	/* * */
	0x0000, 0x0000, 0x0000, 0x0010, 0x0054, 0x0038, 0x00fe, 0x0038,
	0x0054, 0x0010, 0x0000, 0x0000, 0x0000, 0x0000,
	/* + */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0030, 0x01fe, 0x01fe,
	0x0030, 0x0030, 0x0030, 0x0000, 0x0000, 0x0000,
	/* , */
	0x0000, 0x0000, 0x000c, 0x0018, 0x0018, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* - */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00fe, 0x00fe,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* . */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* / */
	0x0000, 0x0000, 0x0000, 0x0006, 0x0006, 0x000c, 0x0018, 0x0030,
	0x0060, 0x00c0, 0x0180, 0x0180, 0x0000, 0x0000,
	/* 0 */
	0x0000, 0x0000, 0x0000, 0x007d, 0x00c6, 0x00c6, 0x00ce, 0x00d6,
	0x00e6, 0x00c6, 0x00c6, 0x017c, 0x0000, 0x0000,
	/* 1 */
	0x0000, 0x0000, 0x0000, 0x0078, 0x0030, 0x0030, 0x0030, 0x0030,
	0x0030, 0x0034, 0x0038, 0x0030, 0x0000, 0x0000,
	/* 2 */
	0x0000, 0x0000, 0x0000, 0x00fe, 0x0006, 0x000c, 0x0018, 0x0030,
	0x0060, 0x00c0, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* 3 */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c0, 0x00c0, 0x0070,
	0x00c0, 0x00c0, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* 4 */
	0x0000, 0x0000, 0x0000, 0x0060, 0x0060, 0x0060, 0x00fe, 0x0066,
	0x006c, 0x0078, 0x0070, 0x0060, 0x0000, 0x0000,
	/* 5 */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c0, 0x00c0, 0x00c0,
	0x007e, 0x0006, 0x0006, 0x00fe, 0x0000, 0x0000,
	/* 6 */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c6, 0x00c6, 0x007e,
	0x0006, 0x0006, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* 7 */
	0x0000, 0x0000, 0x0000, 0x0018, 0x0018, 0x0018, 0x0030, 0x0060,
	0x00c0, 0x00c0, 0x00c2, 0x00fe, 0x0000, 0x0000,
	/* 8 */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c6, 0x00c6, 0x007c,
	0x00c6, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* 9 */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c0, 0x00c0, 0x00fc,
	0x00c6, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* : */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0000, 0x0030,
	0x0030, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* ; */
	0x0000, 0x0000, 0x0000, 0x0018, 0x0030, 0x0030, 0x0000, 0x0030,
	0x0030, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* < */
	0x0000, 0x0000, 0x0000, 0x0060, 0x0030, 0x0018, 0x000c, 0x0018,
	0x0030, 0x0060, 0x0000, 0x0000, 0x0000, 0x0000,
	/* = */
	0x0000, 0x0000, 0x0000, 0x0000, 0x00fe, 0x00fe, 0x0000, 0x00fe,
	0x00fe, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* > */
	0x0000, 0x0000, 0x0000, 0x0018, 0x0030, 0x0060, 0x00c0, 0x0060,
	0x0030, 0x0018, 0x0000, 0x0000, 0x0000, 0x0000,
	/* ? */
	0x0000, 0x0000, 0x0000, 0x0018, 0x0000, 0x0018, 0x0018, 0x0030,
	0x0060, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* @ */
	0x0000, 0x0000, 0x0000, 0x00fc, 0x0082, 0x001a, 0x006a, 0x00aa,
	0x00aa, 0x00b2, 0x0084, 0x0078, 0x0000, 0x0000,
	/* A */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x00c6, 0x00c6, 0x00fe, 0x00c6,
	0x00c6, 0x00c6, 0x006c, 0x0038, 0x0000, 0x0000,
	/* B */
	0x0000, 0x0000, 0x0000, 0x007e, 0x00c6, 0x00c6, 0x00c6, 0x007e,
	0x00c6, 0x00c6, 0x00c6, 0x007e, 0x0000, 0x0000,
	/* C */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c6, 0x0006, 0x0006,
	0x0006, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* D */
	0x0000, 0x0000, 0x0000, 0x003e, 0x0046, 0x00c6, 0x00c6, 0x00c6,
	0x00c6, 0x00c6, 0x0046, 0x003e, 0x0000, 0x0000,
	/* E */
	0x0000, 0x0000, 0x0000, 0x00fe, 0x0006, 0x0006, 0x0006, 0x003e,
	0x0006, 0x0006, 0x0006, 0x00fe, 0x0000, 0x0000,
	/* F */
	0x0000, 0x0000, 0x0000, 0x0006, 0x0006, 0x0006, 0x0006, 0x003e,
	0x0006, 0x0006, 0x0006, 0x00fe, 0x0000, 0x0000,
	/* G */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c6, 0x00f6, 0x0006,
	0x0006, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* H */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x00c6, 0x00c6, 0x00c6, 0x00fe,
	0x00c6, 0x00c6, 0x00c6, 0x00c6, 0x0000, 0x0000,
	/* I */
	0x0000, 0x0000, 0x0000, 0x0078, 0x0030, 0x0030, 0x0030, 0x0030,
	0x0030, 0x0030, 0x0030, 0x0078, 0x0000, 0x0000,
	/* J */
	0x0000, 0x0000, 0x0000, 0x001c, 0x0036, 0x0030, 0x0030, 0x0030,
	0x0030, 0x0030, 0x0030, 0x0078, 0x0000, 0x0000,
	/* K */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x0066, 0x0036, 0x001e, 0x000e,
	0x001e, 0x0036, 0x0066, 0x00c6, 0x0000, 0x0000,
	/* L */
	0x0000, 0x0000, 0x0000, 0x00fe, 0x0006, 0x0006, 0x0006, 0x0006,
	0x0006, 0x0006, 0x0006, 0x0006, 0x0000, 0x0000,
	/* M */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x00c6, 0x00c6, 0x00c6, 0x00d6,
	0x00d6, 0x00ee, 0x00c6, 0x0082, 0x0000, 0x0000,
	/* N */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x00c6, 0x00e6, 0x00f6, 0x00de,
	0x00ce, 0x00c6, 0x00c6, 0x00c6, 0x0000, 0x0000,
	/* O */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c6, 0x00c6, 0x00c6,
	0x00c6, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* P */
	0x0000, 0x0000, 0x0000, 0x0006, 0x0006, 0x0006, 0x0006, 0x007e,
	0x00c6, 0x00c6, 0x00c6, 0x007e, 0x0000, 0x0000,
	/* Q */
	0x0000, 0x0000, 0x0000, 0x00fc, 0x0066, 0x00f6, 0x00d6, 0x00c6,
	0x00c6, 0x00c6, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* R */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x0066, 0x0036, 0x001e, 0x007e,
	0x00c6, 0x00c6, 0x00c6, 0x007e, 0x0000, 0x0000,
	/* S */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c0, 0x00c0, 0x007c,
	0x0006, 0x0006, 0x00c6, 0x007c, 0x0000, 0x0000,
	/* T */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0030, 0x0030, 0x0030,
	0x0030, 0x0030, 0x0030, 0x01fe, 0x0000, 0x0000,
	/* U */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00c6, 0x00c6, 0x00c6, 0x00c6,
	0x00c6, 0x00c6, 0x00c6, 0x00c6, 0x0000, 0x0000,
	/* V */
	0x0000, 0x0000, 0x0000, 0x0010, 0x0038, 0x006c, 0x00c6, 0x00c6,
	0x00c6, 0x00c6, 0x00c6, 0x00c6, 0x0000, 0x0000,
	/* W */
	0x0000, 0x0000, 0x0000, 0x0044, 0x00ee, 0x00fe, 0x00d6, 0x00d6,
	0x00c6, 0x00c6, 0x00c6, 0x00c6, 0x0000, 0x0000,
	/* X */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x00c6, 0x006c, 0x0038, 0x0010,
	0x0038, 0x006c, 0x00c6, 0x00c6, 0x0000, 0x0000,
	/* Y */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0030, 0x0030, 0x0030,
	0x0078, 0x00cc, 0x0186, 0x0186, 0x0000, 0x0000,
	/* Z */
	0x0000, 0x0000, 0x0000, 0x00fe, 0x0006, 0x0006, 0x000c, 0x0018,
	0x0030, 0x0060, 0x00c0, 0x00fe, 0x0000, 0x0000,
	/* [ */
	0x0000, 0x0000, 0x0078, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018,
	0x0018, 0x0018, 0x0018, 0x0018, 0x0078, 0x0000,
	/* \ */
	0x0000, 0x0000, 0x0080, 0x0080, 0x00c0, 0x0060, 0x0030, 0x0018,
	0x000c, 0x0006, 0x0002, 0x0002, 0x0000, 0x0000,
	/* ] */
	0x0000, 0x0000, 0x003c, 0x0030, 0x0030, 0x0030, 0x0030, 0x0030,
	0x0030, 0x0030, 0x0030, 0x0030, 0x003c, 0x0000,
	/* ^ */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0044, 0x006c, 0x0038, 0x0010, 0x0000,
	/* _ */
	0x0000, 0x0000, 0x00fe, 0x00fe, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* ` */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0020, 0x0030, 0x0018, 0x0008, 0x0000,
	/* a */
	0x0000, 0x0000, 0x0000, 0x00f8, 0x00cc, 0x00cc, 0x00f8, 0x00c0,
	0x0078, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* b */
	0x0000, 0x0000, 0x0000, 0x007c, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x007c, 0x000c, 0x000c, 0x000c, 0x0000, 0x0000,
	/* c */
	0x0000, 0x0000, 0x0000, 0x0078, 0x00cc, 0x000c, 0x000c, 0x00cc,
	0x0078, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* d */
	0x0000, 0x0000, 0x0000, 0x00f8, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x00f8, 0x00c0, 0x00c0, 0x00c0, 0x0000, 0x0000,
	/* e */
	0x0000, 0x0000, 0x0000, 0x0078, 0x00cc, 0x000c, 0x00fc, 0x00cc,
	0x0078, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* f */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0030, 0x0030, 0x0078,
	0x0030, 0x0030, 0x0030, 0x00e0, 0x0000, 0x0000,
	/* g */
	0x0000, 0x0078, 0x00c0, 0x00f8, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x0078, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* h */
	0x0000, 0x0000, 0x0000, 0x00cc, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x007c, 0x000c, 0x000c, 0x000c, 0x0000, 0x0000,
	/* i */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0030, 0x0030, 0x0030,
	0x0030, 0x0000, 0x0030, 0x0030, 0x0000, 0x0000,
	/* j */
	0x0000, 0x0000, 0x0038, 0x0060, 0x0060, 0x0060, 0x0060, 0x0060,
	0x0060, 0x0000, 0x0060, 0x0060, 0x0000, 0x0000,
	/* k */
	0x0000, 0x0000, 0x0000, 0x00cc, 0x006c, 0x003c, 0x003c, 0x006c,
	0x004c, 0x000c, 0x000c, 0x000c, 0x0000, 0x0000,
	/* l */
	0x0000, 0x0000, 0x0000, 0x0070, 0x0018, 0x0018, 0x0018, 0x0018,
	0x0018, 0x0018, 0x0018, 0x0018, 0x0000, 0x0000,
	/* m */
	0x0000, 0x0000, 0x0000, 0x01b6, 0x01b6, 0x01b6, 0x01b6, 0x01fe,
	0x00ee, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* n */
	0x0000, 0x0000, 0x0000, 0x00cc, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x0074, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* o */
	0x0000, 0x0000, 0x0000, 0x0078, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x0078, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* p */
	0x0000, 0x000c, 0x000c, 0x007c, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x007c, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* q */
	0x0000, 0x00c0, 0x00c0, 0x00f8, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x00b8, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* r */
	0x0000, 0x0000, 0x0000, 0x000c, 0x000c, 0x000c, 0x000c, 0x00dc,
	0x0074, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* s */
	0x0000, 0x0000, 0x0000, 0x0078, 0x00cc, 0x00c0, 0x0078, 0x000c,
	0x00f8, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* t */
	0x0000, 0x0000, 0x0000, 0x0060, 0x0030, 0x0030, 0x0030, 0x0030,
	0x00f8, 0x0030, 0x0030, 0x0030, 0x0000, 0x0000,
	/* u */
	0x0000, 0x0000, 0x0000, 0x00b8, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x00cc, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* v */
	0x0000, 0x0000, 0x0000, 0x0010, 0x0038, 0x006c, 0x00c6, 0x00c6,
	0x00c6, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* w */
	0x0000, 0x0000, 0x0000, 0x0044, 0x00ee, 0x00d6, 0x00d6, 0x00c6,
	0x00c6, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* x */
	0x0000, 0x0000, 0x0000, 0x00c6, 0x006c, 0x0038, 0x0038, 0x006c,
	0x00c6, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* y */
	0x0000, 0x0078, 0x00c0, 0x00f8, 0x00cc, 0x00cc, 0x00cc, 0x00cc,
	0x00cc, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* z */
	0x0000, 0x0000, 0x0000, 0x00fc, 0x0018, 0x0030, 0x0060, 0x00c0,
	0x00f8, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* { */
	0x0000, 0x0000, 0x0070, 0x0018, 0x0018, 0x0018, 0x0018, 0x000c,
	0x0018, 0x0018, 0x0018, 0x0018, 0x0070, 0x0000,
	/* | */
	0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0030, 0x0030, 0x0000,
	0x0030, 0x0030, 0x0030, 0x0030, 0x0000, 0x0000,
	/* } */
	0x0000, 0x0000, 0x001c, 0x0030, 0x0030, 0x0030, 0x0030, 0x0060,
	0x0030, 0x0030, 0x0030, 0x0030, 0x001c, 0x0000,
	/* ~ */
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0066, 0x00d6,
	0x00cc, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	/* 0x7f */
	0x0000, 0x01fe, 0x01fe, 0x01fe, 0x01fe, 0x01fe, 0x01fe, 0x01fe,
	0x01fe, 0x01fe, 0x01fe, 0x01fe, 0x01fe, 0x01fe
};
