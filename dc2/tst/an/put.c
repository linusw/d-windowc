#include	<stdio.h>
#include	<signal.h>
#include	<fcntl.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>

#define	BUFSZ		10

typedef	unsigned char	byte;
int	G_out;
static struct termio	Tsav;

sig()
{
	ioctl(G_out, TCSETA, &Tsav);
	fprintf(stderr, "Interrupted\n");
	exit(0);
}

main(argc, argv)
int	argc;
char	**argv;
{
	int	i;
static	int	tot;
	int	out;
	FILE	*in;
	char	buf[1000];
static struct termio	t;
static	int	bufsize = BUFSZ;

	if (argc != 3) {
		error();
	}
	if ((in = fopen(argv[1], "r")) == NULL) {
		error();
	}
	if ((out = open(argv[2], O_RDWR | O_NDELAY)) < 0) {
		error();
	}
	G_out = out;
	signal(SIGINT, sig);
		
	ioctl(out, TCGETA, &Tsav);
	t.c_lflag = 0;
	t.c_cflag = B9600 | CS8 | CREAD | CLOCAL;
	t.c_oflag = 0;
	t.c_iflag = IXOFF;
	ioctl(out, TCSETA, &t);

	fprintf(stderr, "Press <Return>\n");
	while (fgets(buf, 1000, in) != NULL) {
		while (getchar() != '\n') {
			;
		}
		i = write(out, buf, strlen(buf));
		tot++;
		fprintf(stderr, "Radnummer  %d ", tot);
	}
	ioctl(out, TCSETA, &Tsav);
	fprintf(stderr, "Ready\n");
}

error()
{
	fprintf(stderr, "Usage: Put infile outfile\n"); 
	exit(0);
}
