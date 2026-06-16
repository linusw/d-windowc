/* dump_f4512.c */

/*
 * dump_f4512:	read from graphics, convert to
 * facit 4512 graphic format and ship to stdout
 */

#include	<ctype.h>
#include	<stdio.h>
#include	<sys/ioctl.h>
#include	<sys/termio.h>
#include	<sys/types.h>

/*
 * definitions dump-program
 */

#define	ME		"dump_f4512"
#define	V_MESSAGE	"dump_f4512 - version 1.01 of June 1987"
#define	SWITCHES	"x:y:w:h:t:z:s:i:r:I:W:H:lgV"
#define	USAGE		SWITCHES

#define	S_HRES		'M'		/* default horizontal resolution 72 dots/inch	*/

#define	FALSE		(1==0)
#define	TRUE		(1==1)

#define	T_INDEX		int
#define	T_BITMAP	unsigned char

#define	H_FACIT		7		/* facit seven lines pro word	*/
#define	N_FBUF		(132*12)	/* paper width * resolution	*/
#define	E_BUF		512		/* error strcat buffer size	*/
#define	C_BUF		512		/* temporary char buffer size	*/

#define	ASC_LF	0x0a
#define	ASC_FF	0x0c
#define	ASC_CR	0x0d
#define	ASC_SYN	0x16
#define	ASC_ETB	0x17
#define	ASC_ESC	0x1b
#define	ASC_DEL	0x7f

#define	PUT(c)		putchar((unsigned char)(c))

enum	e_colour {
	blank,				/* do not print			*/
	half,				/* half intensity		*/
	full				/* full intensity		*/
};

/*
 * globals
 */

static char	copyright[] = 	" Copyright (c) 1987 Diab Data AB.\n";	 
static char	V_message[] =	V_MESSAGE;

int		g_w, g_h;		/* width and height		*/
int		g_bpp;			/* bits pro pixels		*/
int		g_sizeof;		/* no of bytes pro pixels	*/

T_BITMAP	*bitmap_p;		/* pointer of graphic bitmap	*/
enum e_colour	*colour_p;		/* conversion of colours->facit	*/

int		n_colour;		/* size of graphic colours	*/
int		n_bitmap;		/* size of bitmap table		*/

int		s_tab;			/* tabulation			*/
int		s_gswitch;		/* g-switch flag		*/
char		s_hres;			/* horizontal resolution	*/
int		s_xenlarge;		/* x-enlarge factor		*/
int		s_yenlarge;		/* y-enlarge factor		*/

struct termio	tt_save;



main(argc, argv)
int	argc;
char	*argv[];
{

	void	hnd_read(), switches(), hnd_stat(), hnd_size();
	void	f_init(), f_print(), f_restore();

	hnd_stat();			/* get status, malloc colour	*/
	switches(argc, argv);		/* get switches			*/
	hnd_size();			/* malloc bitmap		*/
	hnd_read();			/* read from handler		*/
	f_init();			/* initiate facit		*/
	f_print();			/* dump to facit		*/
	f_restore();			/* restore facit		*/
	return(0);
}



void
error(	e_p)
register char	*e_p;
{
	register char	*c_p;
	char		buf[E_BUF];

	c_p = buf;
	*c_p = '\0';

	strcat(c_p, ME);
	strcat(c_p, " - ");
	strcat(c_p, e_p);
	perror(c_p);
	exit(1);
}



int
stoi(c_p)
register char	*c_p;
{
	register int	n;

	n = 0;
	while (isdigit(*c_p))
		n = 10*n + (*c_p++) - (int)'0';

	return(n);
}



char
*itos(n)
register int	n;
{
	static char	buf[30];
	register char	*c_p;
	register int	sign;

	c_p = &buf[29];
	*c_p = '\0';

	if (n == 0) {
		*--c_p = '0';
		return(c_p);
	}

	sign = (n < 0 ? -1 : 1);

	while (n != 0) {
		*--c_p = (char)((n % 10) + (int)'0');
		n /= 10;
	}
	if (sign < 0) {
		*--c_p = '-';
	}

	return(c_p);
}



/*
 * get facit intensity
 */

void
f_colour(c_p, intensity)
register char		*c_p;
register enum e_colour	intensity;
{

	static int	flag = FALSE;	/* TRUE: colour table cleared	*/
	register int	i;

	if (flag != TRUE) {
		for (i = 0; i < n_colour; i++) {
			colour_p[i] = blank;
		}
		flag = TRUE;
	}

	while (isspace(*c_p))
		c_p++;

	while (isdigit(*c_p)) {
		colour_p[ stoi(c_p)] = intensity;

		while (isdigit(*c_p))
			c_p++;

		while (isspace(*c_p))
			c_p++;
	}
}



void
switches(n, c_p)
int	n;
char	*c_p[];
{
	extern int	optind;
	extern char	*optarg;
	register int	i, c;

	s_tab = 0;			/* tabulation			*/
	s_hres = (char)S_HRES;		/* default horizontal resolution*/
	s_gswitch = FALSE;		/* do not TCSET stdout		*/
	s_xenlarge = s_yenlarge = 1;	/* default enlarge factors	*/

	while ((c = getopt(n, c_p, SWITCHES)) != -1) {
		switch (c) {
		case 'V':
			fprintf(stderr, "%s.\n", V_message);
			exit(0);

		case 'g':
			s_gswitch = TRUE;
			break;

		case 't':
			s_tab = stoi(optarg);
			break;

		case 'W':
			s_xenlarge = stoi(optarg);
			break;

		case 'H':
			s_yenlarge = stoi(optarg);
			break;

		case 'i':
			f_colour(optarg, half);
			break;

		case 'I':
			f_colour(optarg, full);
			break;

		case 'r':
			i = stoi(optarg);
			s_hres = (char)(i ==  60 ? 'N' :
			(i ==  72 ? 'M' :
			(i == 100 ? 'H' : s_hres)));
			break;

		case '?':
			fprintf(stderr, "%s.\n", USAGE);
			exit(1);

		default:
			fprintf(stderr, "not yet implemented.\n");
			break;

		}
	}
}



/*
 * get graphic status
 * initiate colour array
 * NOTE: once
 */

void
hnd_stat()
{
	register int	i;
	static	 int	stat_done = FALSE;		/* flag			*/

	if (stat_done == FALSE) {
		i = getchar();
		g_w = i + 256 * getchar();
		i = getchar();
		g_h = i + 256 * getchar();
		i = getchar();
		g_bpp = i + 256 * getchar();

		g_sizeof = ((g_bpp -1)/(sizeof(unsigned char)*8)) + 1;	/* no of bytes	*/
		n_colour = (1 << g_bpp);				/* size of colour table	*/

		if ((colour_p = (enum e_colour *)malloc(n_colour*sizeof(enum e_colour))) == NULL) {
			perror("can not malloc colour array");
		}

		colour_p[0] = blank;		/* do not print this		*/
		colour_p[n_colour-1] = full;	/* full intensity		*/

		for (i = 1; i < n_colour - 1; i++) {
			colour_p[i] = half;	/* half intensity		*/
		}

		stat_done = TRUE;
	}
}



/*
 * malloc bitmap array
 */

void
hnd_size()
{

	n_bitmap = g_w*g_h*g_sizeof;			/* size of bitmap	*/

	if ((bitmap_p = (T_BITMAP *)malloc((unsigned)n_bitmap)) == NULL) {
		error("can not malloc bitmap");
	}
	return;
}



void
hnd_read()
{
	register unsigned char	*p;
	register	  int	cnt;

	p = bitmap_p;
	cnt = n_bitmap;
	while (--cnt >= 0) {
		*p++ = getchar();
	}
	return;
}



void
f_init()
{
	register int	i;
	struct termio	tt;

	if (s_gswitch == TRUE) {		
		i = ioctl(fileno(stdout), TCGETA, &tt_save);
		if (i < 0) {
			error("can not TCGETA stdout");
		}

		i = ioctl(fileno(stdout), TCGETA, &tt);
		if (i < 0) {
			error("can not TCGETA stdout");
		}

		tt.c_iflag = tt.c_iflag |  IXON;
		tt.c_iflag = tt.c_iflag |  IXANY;
		tt.c_iflag = tt.c_iflag |  ISTRIP;
		tt.c_iflag = tt.c_iflag & ~ICRNL;
		tt.c_iflag = tt.c_iflag & ~IUCLC;
		tt.c_oflag = tt.c_oflag & ~ONLCR;            
		tt.c_oflag = tt.c_oflag & ~OPOST;            
		tt.c_cflag = tt.c_cflag |  PARENB;	
		tt.c_lflag = tt.c_lflag & ~ICANON;

		i = ioctl(fileno(stdout), TCSETAW, &tt);
		if (i < 0) {
			error("can not TCSETAW stdout");
		}
	}

	PUT(ASC_ESC); 
	PUT('.'); 
	PUT('7');	/* seven pin graphics	*/
	PUT(ASC_ESC); 
	PUT('.'); 
	PUT(s_hres);	/* horizontal resolution*/
	PUT(ASC_SYN);	/* enter graphics mode	*/
}



void
f_restore()
{
	register int	i;

	PUT(ASC_SYN); 
	PUT(ASC_ESC); 
	PUT('6');	/* normal text	*/

	if (s_gswitch == TRUE) {	
		PUT(ASC_FF);
		PUT(ASC_CR);
		i = ioctl(fileno(stdout), TCSETAW, &tt_save);
		if (i < 0) {
			error("can not TCSETAW stdout");
		}
	}
}



/*
 * cr lf, linefeed my half dots
 */

void
f_micro(my)
register int	my;
{
	PUT(ASC_SYN); 
	PUT(ASC_ESC); 
	PUT('!'); 
	PUT((char)(0x20+my)); 
	PUT(ASC_DEL);
	PUT(ASC_SYN); 
	PUT(ASC_CR);
	PUT(ASC_SYN); 
	PUT(ASC_ETB);
}



void
f_posit(dot)
register int	dot;
{
	register char	*c_p;

	PUT(ASC_SYN); 
	PUT(ASC_CR);
	if (dot <= 0)
		return;


	c_p = itos(dot);
	PUT(ASC_SYN); 
	PUT(ASC_ESC); 
	PUT(',');

	while (*c_p != '\0') {
		PUT(*c_p);
		c_p++;
	}
	PUT(ASC_DEL);
}



void
f_pin(f_p, n)
register char	*f_p;
register int	n;
{
	if (n <= 0) {
		return;
	}

	while (n != 0) {
		if (*f_p == ASC_SYN) {
			PUT(*f_p);		/* double		*/
		}

		PUT(*f_p);
		f_p++;
		n--;
	}
}



void
f_print()
{
	register int	x, y, m_facit, i;
	register char	*lo_p, *hi_p;
	register int	flag;			/* TRUE: print lower half dot line	*/
	char		lo_buf[N_FBUF];
	char		hi_buf[N_FBUF];
	void		f_line();

	y = g_h*s_yenlarge - 1;
	while (0 <= y) {
		lo_p = lo_buf;
		hi_p = hi_buf;
		for (i = 0; i < g_w*s_xenlarge; i++) {
			*lo_p = *hi_p = '\0';
			lo_p++;
			hi_p++;
		}
		flag = FALSE;

		for (i = (y % H_FACIT); (0 <= i) && (0 <= y); i--, y--) {
			m_facit = (0x40 >> (y % H_FACIT));
			lo_p = lo_buf;
			hi_p = hi_buf;

			for (x = 0; x < g_w*s_xenlarge; x++) {
				switch (colour_p[ pixel(x/s_xenlarge, y/s_yenlarge)]) {
				case full:
					*lo_p |= m_facit;
					flag = TRUE;
					/* NOTE: fall through	*/
				case half:
					*hi_p |= m_facit;
					break;

				case blank:
					break;
				}

				lo_p++;
				hi_p++;
			}
		}

		f_line(hi_buf, g_w*s_xenlarge);	/* upper half dot	*/
		if (flag) {
			f_micro(1);			/* step half line	*/
			f_line(lo_buf, g_w*s_xenlarge);
			f_micro(2*H_FACIT - 1);
		} 
		else {
			f_micro(2*H_FACIT);
		}
	}
}



void
f_line(f_p, n)
register char	*f_p;
register int	n;
{

	f_posit(s_tab);
	f_pin(f_p, n);
}



int
pixel(x, y)
register int	x,y;
{
	register int		p, i;
	register T_BITMAP	*c_p;

	static int		old_x = -1;
	static int		old_y = -1;
	static int		old_p =  0;


	p = 0;
	if ((0 <= x) && (0 <= y) && (x < g_w) && (y < g_h)) {
		if ((x == old_x) && (y == old_y)) {
			return(old_p);
		}

		c_p = &bitmap_p[(y*g_w+x)*g_sizeof];

		for (i = g_sizeof; i != 0; i--) {
			p <<= sizeof(T_BITMAP)*8;
			p |= (unsigned int)(*c_p);
			c_p++;
		}
	}

	old_x = x;
	old_y = y;
	old_p = p;	

	return(p);
}
