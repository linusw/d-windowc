#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#define	CR		13
#define	LF		10
#define	ESC		27
#define NULL		0
#define	LOCK		1
#define	UNLOCK		0
typedef	unsigned char	byte;

#define	D_GRAHPMODE	4

#include	<stdio.h>
#include	<fcntl.h>
#include	<sys/ioctl.h>
#include	<sys/termio.h>
#include	<signal.h>

int	Fd;		/* same as b3150 */

/*
** Facit B3150 printer driver.
** Command :	Esc r 'colour' Esc * 'mode' n1 n2 <Graphics data>
**		len : lenght of <Grapics data>
**		n1 : len % 256
**		n2 : len / 256
**
**  Read bitmap dump from standard input and
**  use it to control a Facit B3150 printer.
*/
/*
**	argv[1] =	tty port number	/dev/ttyXX
**	argv[2]	=	xsize of bitmap area
**	argv[3]	=	ysize of bitmap area
**	argv[4]	=	flag, "T" if text dump or "B" if bitmap dump
*/
main(argc, argv)
int	argc;
char	**argv;
{
Register int	col;		/* B3150 colour */
Register int	tmp;		/* Used as bitfiddler */
Register int	x;		/* Line lenght counter */
	 int	xsz, ysz;
Register int	i;
Register int	offset;
Register int	outlen;
Register byte	*outbp;
Register byte	*outbuf;
Register byte	*inbuf;
Register byte	*pix;
Register byte	*colp;
	 int	b3150;		/* File descriptor to facit B3150 tty - port */
	 byte	tab[21];	/* DEFMIX & DEFRIBB tables */
static struct termio	ttyinit;

	if (argc != 5) {
		error(0);
	}
	signal(SIGALRM, error);
	alarm(400);
	/*
	**  Read parameters :  sizeof bitmap area.
	*/
	xsz = atoi(argv[2]);				/* Xsize of area */
	ysz = atoi(argv[3]);				/* Ysize of area */

	if ((b3150 = open(argv[1], O_RDWR)) < 0) {
		error();
	}
	Fd = b3150;
	/*
	** Garanty exclusivity to port
	*/
	locking(b3150, LOCK, (long)(xsz * ysz));

	ttyinit.c_iflag = IXON;
	ttyinit.c_oflag = 0;
	ttyinit.c_cflag = CS8 | B9600 | CLOCAL | CREAD;
	ttyinit.c_lflag = 0;
	if (ioctl(b3150, TCSETA, &ttyinit) < 0) {
		error();
	}

	/*
	** The HEADER contains :	Color map table, bit 0  -15,
	**				Defribb table,	 bit 16 -19,
	**				Left margin,	 bit 20.
	*/
	if (read(0, &tab[0], 21) != 21) {	/* Read header */
		error();
	}
	if (*argv[4] == 'T') {
		/*
		** It is text that should be dumped.
		*/
		xsz = 100;	/* buffer size */
		if ((inbuf = (byte *)malloc((unsigned)xsz)) != NULL) {
			while ((i = read(0, inbuf, xsz)) > 0)
				write(b3150, inbuf, i);
		}
		locking(b3150, UNLOCK, (long)(0));
		exit(0);
	}
	/*
	** Allocate Output Buffer.
	*/
	if ((outbuf = (byte *) malloc((unsigned)(xsz + 9 + tab[20]))) == NULL) {
		error();
	}
	/*
	** Input buffer, must contain space for 8 pixel rows.
	*/
	if ((inbuf = (byte *) malloc((unsigned)(xsz * 8))) == NULL) {
		error();
	}
	/*
	** Select left margin
	*/
	*outbuf = ESC;
	*(outbuf + 1) = 'l';
	*(outbuf + 2) = tab[20];
	/*
	** Select Line Spacing
	*/
	*(outbuf + 3) = ESC;
	*(outbuf + 4) = '3';
	*(outbuf + 5) = 24;
	write(b3150, outbuf, 6);
	
	/*
	** Initiate graphic command
	*/
	*outbuf = ESC;
	*(outbuf + 1) = 'r';
	*(outbuf + 3) = ESC;
	*(outbuf + 4) = '*';
	*(outbuf + 5) = D_GRAHPMODE;
	outbp = outbuf + 8;

	ysz &= 0xfffffff8;	/* This is equal to : ysz = (int)(ysz / 8) * 8 */

	for (; ysz > 0; ysz -= 8) {
		/*
		**  Read 8 pixel rows
		*/
		x = xsz * 8;
		if (read(0, inbuf, x) != x) {
			break;
		}
		for (colp = &tab[16]; colp < &tab[20]; colp++) {
			col = 1<<(*colp);
			outbp = outbuf + 8;
			pix = inbuf;
			outlen = 0;		/* Len of output string */
			for (x = 1; x <= xsz; x++) {
				offset = 0;
				tmp = 0;
				/*
				** Take 8 pixels in y - direction
				*/
				for (i = 0x080; i > 0; i >>=1) {
					if (tab[(*(pix + offset)) & 0x0f ] & col) {
						tmp |= i;
						outlen = x;
					}
					offset += xsz;
				}
				pix++;
				*outbp++ = tmp;
			}
			if (outlen) {
				*(outbuf + outlen + 8) = CR;
				*(outbuf + 2) = col >>1;
				*(outbuf + 6) = outlen % 256;	/* n1 */
				*(outbuf + 7) = outlen / 256;	/* n2 */
				write(b3150, outbuf, outlen + 9);
			}
		}
		write(b3150, "\n", 1);
	}
	alarm(0);
	locking(b3150, UNLOCK, (long)(0));
	close(b3150);	
}
error()
{
	close(0);
	locking(Fd, UNLOCK, (long)(0));
	close(Fd);
	exit(1);
}
