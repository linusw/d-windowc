#include	<stdio.h>
#include	<stdio.h>
#include	<signal.h>
#include	<fcntl.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>

#define	BUFSZ		1000
#define	RDBFSZ		10000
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
	int	in, out;
	char	buf[RDBFSZ];
	int	tmp;
	char	s[50];
static struct termio	t;
static	int	bufsize = BUFSZ;

	if (argc < 3) {
		error();
	}
	if ((in = open(argv[1], O_RDONLY)) < 0) {
		error();
	}
	if ((out = open(argv[2], O_RDWR | O_NDELAY)) < 0) {
		error();
	}
	G_out = out;
	if (argc == 4) {
		if ((bufsize = atoi(argv[3])) > RDBFSZ) {
			bufsize = RDBFSZ;
		}
	}
	signal(SIGINT, sig);

	ioctl(out, TCGETA, &Tsav);
	t.c_lflag = 0;
	t.c_cflag = B9600 | CS8 | CREAD | CLOCAL;
	t.c_oflag = 0;
	t.c_iflag = IXON;
	ioctl(out, TCSETA, &t);

	fprintf(stderr, "Press <Return> = Put %d bytes on %s\n", bufsize, argv[2]);
	while ((i = read(in, buf, bufsize)) > 0) {
		i = write(out, buf, i);
		tot += i;
		fprintf(stderr, "Total of %d bytes ", tot);
		if ((i = read(out, buf, 100)) > 0) {
			buf[i] = NULL;
			if (chk(buf) > 0) {
				fprintf(stderr, "\nLINE INPUT:%s", buf);
			}
		}
		while (gets(s) != NULL && s[0] != NULL) {
			if ((tmp = atoi(s)) > 0) {
				if (tmp >RDBFSZ) {
					bufsize = RDBFSZ;
				}
				else {
					bufsize = tmp;
				}
				printf("Buffer size changed to %d\n", bufsize);
			}
		}
	}
	ioctl(out, TCSETA, &Tsav);
	fprintf(stderr, "Ready\n");
}

chk(s)
byte *s;
{
	byte	*p;
	
	p = s;
	while (*p != NULL) {
		if (*p < ' ' && *p != 13) {
			printf("CHK ERR: ");
			while ( *s != NULL) {
				printf("%d ", *s++);
			}
			return(0);
		}
		p++;
	}
	return(1);
}

error()
{
	fprintf(stderr, "Usage: Put infile outfile\n"); 
	exit(0);
}
