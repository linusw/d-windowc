#include	<signal.h>
#include	<sys/types.h>
#include	<sys/stat.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dnix/fcodes.h>
#include	"../../include/dwinc.h"
#include	"../../include/dwincmac.h"

#define		NULL	0

struct	windat	Smallwin = {
	174, 588,
	160, 120,
	0, 0,
	160, 120,
	0, 1,
	0, 1,
	0,
	SSDSBORD,
	1,
	BX_MOVE | BX_CLOS,
	W_SBMAP | W_IKYBRD,
	T_T4105, 0,
	SIGTERM, 0, 0, 0
};

struct	icondat	Smallicon = {
	0, 0,
	160, 120,
	"A",
	0,
	I_BEGIN,
	0
};

struct	termio	Tty;

char	Cbuf[256];

int	Signal;

char	*Ttyname;

int	Fd1;
int	Fd2;
int	Fd3;
int	Fd4;

main()
{
	char	*ttyname();

	if ((Ttyname = ttyname(1)) == NULL) {
		exit(1);
	}

	if ((Fd1 = openwin(174, SIGINT)) < 0 ||
	    (Fd2 = openwin(346, SIGQUIT)) < 0 ||
	    (Fd3 = openwin(518, SIGUSR1)) < 0 ||
	    (Fd4 = openwin(690, SIGUSR2)) < 0) {
		exit(1);
	}

	if (dumpfile(Fd1, "drawings/short.v") != 0 ||
	    dumpfile(Fd2, "drawings/davall.v") != 0 ||
	    dumpfile(Fd3, "drawings/ballhsg.v") != 0 ||
	    dumpfile(Fd4, "drawings/templ.v") != 0) {
		exit(1);
	}
	ioctl(1, TCSETA, &Tty);

	for ( ; ; ) {
		pause();
		switch (Signal) {

		case SIGINT:
			dumpfile(1, "drawings/short.v");
			break;

		case SIGQUIT:
			dumpfile(1, "drawings/davall.v");
			break;

		case SIGUSR1:
			dumpfile(1, "drawings/ballhsg.v");
			break;

		case SIGUSR2:
			dumpfile(1, "drawings/templ.v");
			break;
		}
	}
}

openwin(x, sig)
int	x;
int	sig;
{
	int	fd;
	int	sigtrap();

	signal(sig, sigtrap);
	Smallwin.wd_vxorg = x;
	if ((fd = open(Ttyname, 2)) < 0 ||
	    WINCREAT(fd, &Smallwin) != 0 ||
	    WINICON(fd, &Smallicon) != 0 ||
	    ioctl(fd, TCSETA, &Tty) < 0 ||
	    dnix(F_IOCR, fd, &sig, sizeof(int), WIOKSIG, 0, 0, 0) != 0) {
		return(-1);
	}

	return(fd);
}

int
dumpfile(fd, fp)
int	fd;
char	*fp;
{
	int		size;
	int		tmp;
	int		ffd;
	char		*p;
	struct	stat	tmpstat;
	char		*sbrk();

	if (stat(fp, &tmpstat) < 0 || (ffd = open(fp, 0)) < 0) {
		return(1);
	}
	size = tmpstat.st_size;
	if ((int)(p = sbrk(size + 2)) == -1) {
		return(1);
	}
	tmp = read(ffd, p, size + 2);
	close(ffd);
	if (tmp == size) {
		write(fd, p, tmp);
	}
	sbrk(-(size + 2));
	if (tmp != size) {
		return(1);
	}

	return(0);
}

sigtrap(sig)
int	sig;
{
	Signal = sig;

	switch (sig) {

	case SIGINT:
		if (ioctl(Fd1, FIORDCHK, 0) > 0) {
			read(Fd1, &Cbuf[0], 256);
		}
		signal(SIGINT, sigtrap);
		dnix(F_IOCR, Fd1, &sig, sizeof(int), WIOKSIG, 0, 0, 0);
		break;

	case SIGQUIT:
		if (ioctl(Fd2, FIORDCHK, 0) > 0) {
			read(Fd2, &Cbuf[0], 256);
		}
		signal(SIGQUIT, sigtrap);
		dnix(F_IOCR, Fd2, &sig, sizeof(int), WIOKSIG, 0, 0, 0);
		break;

	case SIGUSR1:
		if (ioctl(Fd3, FIORDCHK, 0) > 0) {
			read(Fd3, &Cbuf[0], 256);
		}
		signal(SIGUSR1, sigtrap);
		dnix(F_IOCR, Fd3, &sig, sizeof(int), WIOKSIG, 0, 0, 0);
		break;

	case SIGUSR2:
		if (ioctl(Fd4, FIORDCHK, 0) > 0) {
			read(Fd4, &Cbuf[0], 256);
		}
		signal(SIGUSR2, sigtrap);
		dnix(F_IOCR, Fd4, &sig, sizeof(int), WIOKSIG, 0, 0, 0);
		break;
	}

	return;
}
