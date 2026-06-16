/* loghnd.c */

/*
 * This file contains a small handler which main purpose is to serve write
 * (and open) requests and write the data to the standard output.
 * Read requests always returns zero characters and only STAT I/O-control
 * requests are served.
 */

/* 1986-08-11, Peter Andersson, Dataindustrier DIAB AB */


#include	<stdio.h>
#include	<signal.h>
#include	<sys/types.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	<dnix/errno.h>
#include	<dnix/fcodes.h>

#define		FORK		0		/* fork */
#define		NOFORK		1		/* do not fork */
#define		STDIN		0		/* standard input */
#define		STDOUT		1		/* standard output */
#define		STDERR		2		/* standard error output */
#define		MNTLU		0		/* mount LU */
#define		OPEN		1		/* open or create */
#define		LOCATE		2		/* locate open */
#define		MAXLU		64		/* max. # of opens and locates */
#define		CPBUFSZ		1024		/* size of copy buffer */
#define		HNDNAME		"loghnd"	/* default name of handler */

/*
 * D-NIX request macros.
 */
#define	MOUNT(bp, bc)			dnix(F_MOUNT, RDIRLU, bp, bc, 0, 0, 0, 0)
#define	WAITREQ(fd, bp)			dnix(F_READ, fd, bp, sizeof(struct ireq), 0, 0, 0, 0)
#define	TERMREQ(rn, par1, par2)		dnix(F_TERMIN, rn, par1, par2)
#define	RDUBUF1(rn, bp, bc, offs)	dnix(F_UREAD, rn, bp, bc, offs, 0, 0, 0)
#define	RDUBUF2(rn, bp, bc, offs)	dnix(F_T2URD, rn, bp, bc, offs)
#define	WRUBUF1(rn, bp, bc, offs)	dnix(F_UWRITE, rn, bp, bc, offs, 0, 0, 0)
#define	WRUBUF2(rn, bp, bc, offs)	dnix(F_T2UWR, rn, bp, bc, offs)

/*
 * Global variables.
 */
char		*Hndname;	/* name of handler */
struct	stat	Mntstat;	/* save of status of mount file */
struct	stat	Outstat;	/* save of standard output status */
char		Luflg[MAXLU];	/* open flags */
char		Cpbuf[CPBUFSZ];	/* copy buffer */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	Register int	i;	/* loop index and various uses */
	Register int	tmp1;	/* various uses */
	Register int	tmp2;	/* various uses */
	Register int	rn;	/* request number */
	Register char	*p;	/* pointer to various things */
	Register char	*cp;	/* used to decode arguments */
	struct	 ireq	rqst;	/* used to read request queue */
	extern	 int	errno;

	/*
	 * Decode the arguments.
	 */
	tmp2 = FORK;
	p = NULL;
	if ((Hndname = *argv) == NULL) {
		Hndname = HNDNAME;
	}
	else {
		while ((cp = *++argv) != NULL) {
			if (*cp != '-') {
				if (p != NULL) {
					usage();
				}
				p = cp;
			}
			else {
				while (*++cp != '\0') {
					switch (*cp) {
					case 'F':	/* do not fork */
						tmp2 = NOFORK;
						break;
					default:
						usage();
					}
				}
			}
		}
	}
	if (p == NULL) {
		usage();
	}

	/*
	 * Get the status for the standard output and the mount file.
	 */
	if (fstat(STDOUT, &Outstat) < 0) {
		estatout("failed to stat standard output", errno);
	}
	if (stat(p, &Mntstat) < 0) {
		estatout("failed to stat mount file", errno);
	}

	/*
	 * Modify the mode flags for the mount file so it looks like a
	 * character special file.
	 */
	Mntstat.st_dev = -getpid();
	Mntstat.st_mode &= ~S_IFMT;
	Mntstat.st_mode |= S_IFCHR;
	Mntstat.st_nlink = 1;

	/*
	 * Close all channels except the standard output and the standard
	 * error output.
	 */
	close(STDIN);
	for (i = STDERR + 1 ; i < _NFILE ; i++) {
		close(i);
	}

	/*
	 * Ignore some signals.
	 */
	for (i = 1 ; i < NSIG ; i++) {
		signal(i, SIG_DFL);
	}
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);

	/*
	 * Mount and become a handler.
	 */
	if ((tmp1 = MOUNT(p, strlen(p))) != MNTLU) {
		estatout("failed to mount", -tmp1);
	}

	/*
	 * Make sure we are running in the background.
	 */
	if (tmp2 == FORK) {
		if (fork() != 0) {
			exit(0);
		}
	}

	/*
	 * The main loop: Wait for requests and serve them.
	 */
	for ( ; ; ) {
		if ((tmp1 = WAITREQ(MNTLU, &rqst)) != sizeof(struct ireq)) {
			estatout("failed to read request queue", -tmp1);
		}
		rn = rqst.ir_rn;

		switch(rqst.ir_fc) {

		case F_CREATE:			/* create */
		case F_OPEN:			/* open */
			tmp1 = EMFILE;
			p = &Luflg[0];
			for (i = 0 ; i < MAXLU ; i++) {
				if (*p == 0) {
					tmp1 = i;
					*p = OPEN;
					break;
				}
				p++;
			}
			TERMREQ(rn, tmp1, OP_READ | OP_WRIT | OP_STRM | OP_NRAD);
			break;

		case F_LOCATE:			/* locate open */
			tmp1 = EMFILE;
			p = &Luflg[0];
			for (i = 0 ; i < MAXLU ; i++) {
				if (*p == 0) {
					*p = LOCATE;
					tmp1 = i;
					break;
				}
				p++;
			}
			TERMREQ(rn, tmp1, OP_SDIR);
			break;

		case F_CLOSE:			/* close */
			Luflg[rqst.ir_opid] = 0;
			break;

		case F_WRITE:			/* write */
			tmp1 = rqst.ir_bc;
			tmp2 = 0;
			while (tmp1 > 0) {
				i = CPBUFSZ;
				if (i > tmp1) {
					i = tmp1;
				}
				tmp1 -= i;
				if (ureadbuf(rn, &Cpbuf[0], i, tmp2) > 0) {
					write(STDOUT, &Cpbuf[0], i);
				}
				tmp2 += i;
			}
			TERMREQ(rn, tmp2, 0);
			break;

		case F_READ:			/* read */
			TERMREQ(rn, 0, 0);	/* terminate with 0 characters */
			break;

		case F_CANCEL:			/* cancel */

			/*
			 * Since we serve all requests immediately, there are
			 * nothing to cancel.
			 */
			break;

		case F_IOCR:			/* I/O-control read */
		case F_IOCW:			/* I/O-control write */
			tmp1 = EINVAL;
			if (rqst.ir_upar == SF_STAT) {

				/*
				 * Only STAT I/O-control requests are served.
				 */
				if (Luflg[rqst.ir_opid] == LOCATE) {
					p = (char *)&Mntstat;
				}
				else {
					p = (char *)&Outstat;
				}
				tmp1 = uwritbuf(rn, p, sizeof(struct stat), 0);
			}
			TERMREQ(rn, tmp1, 0);
			break;

		default:			/* illegal function code */
			TERMREQ(rn, EBADFC, 0);
			break;
		}
	}
}	/* end of main() */



/*
 * Write the correct syntax to the standard error output and then exit with
 * bad status.
 */

usage()
{
	dsperr("usage: ");
	dsperr(Hndname);
	dsperr(" [-F] <mountfile>\n");
	exit(1);
}	/* end of usage() */



/*
 * Write the handler name followed by a message and a status code to the
 * standard error output and then exit with bad status.
 */

estatout(cp, status)
char	*cp;		/* pointer to message */
int	status;		/* status code */
{
	char	*itoa();

	dsperr(Hndname);
	dsperr(": ");
	dsperr(cp);
	dsperr(", status = ");
	dsperr(itoa(status));
	dsperr("\n");
	exit(1);
}	/* end of estatout() */



/*
 * Convert a binary value to an ASCII decimal string. Return a pointer to the
 * string.
 */

char *
itoa(val)
Register int	val;	/* binary value to convert */
{
	Register char	*cp;		/* pointer into converted string */
	static	 char	buf[16];	/* conversion buffer */

	cp = &buf[16-1];
	*cp = '\0';
	do {
		*--cp = val % 10 + '0';
	} while ((val /= 10) > 0);

	return(cp);
}	/* end of itoa() */



/*
 * Write a message to the standard error output.
 */

dsperr(cp)
char	*cp;		/* pointer to message */
{
	write(STDERR, cp, strlen(cp));
	return;
}	/* end of dsperr() */



/*
 * This function avoids a lot of unnecessary code being loaded from the
 * C library.
 */

exit(status)
int	status;		/* exit status */
{
	_exit(status);
}	/* end of exit() */



/*
 * Read data from another process. Returns EFAULT if it failed, otherwise
 * the size of the data.
 */

int
ureadbuf(rn, bp, bc, offs)
int		rn;		/* request number */
char		*bp;		/* pointer to where to put read data */
Register int	bc;		/* size of data to read */
int		offs;		/* offset into user buffer */
{

	/*
	 * First try with a type 2 request.
	 */
	if (RDUBUF2(rn, bp, bc, offs) != bc) {

		/*
		 * We failed. Try with a type 1 request.
		 */
		if (RDUBUF1(rn, bp, bc, offs) != bc) {
			bc = EFAULT;		/* we failed */
		}
	}

	return(bc);
}	/* end of ureadbuf() */



/*
 * Write data to another process. Returns EFAULT if it failed, otherwise
 * the size of the data.
 */

int
uwritbuf(rn, bp, bc, offs)
int		rn;		/* request number */
char		*bp;		/* pointer to data to write */
Register int	bc;		/* size of data to write */
int		offs;		/* offset into user buffer */
{

	/*
	 * First try with a type 2 request.
	 */
	if (WRUBUF2(rn, bp, bc, offs) != bc) {

		/*
		 * We failed. Try with a type 1 request.
		 */
		if (WRUBUF1(rn, bp, bc, offs) != bc) {
			bc = EFAULT;		/* we failed */
		}
	}

	return(bc);
}	/* end of uwritbuf() */
