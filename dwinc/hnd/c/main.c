/* main.c */

/*
 * This file contains the main routine and some other things for the
 * D-WindowC window handler.
 */

/* 1986-02-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	main()
 *	cnvarg()
 *	modmnt()
 *	usage()
 *	missing()
 *	error3()
 *	dsperr()
 *	waitexit()
 *	exit()
 *	sigread()
 *	settty()
 *	ttyinput()
 *	mousinput()
 *	panicerr()
 *	termtrap()
 *	ttysig()
 *	moussig()
 *	alrmtrp()
 *	getmbfifo()
 *	offscreen()
 *	onscreen()
 *	setuppal()
 *	setflash()
 *	onflash()
 *	offflash()
 */



#define		MAIN	/* */

#include	<stdio.h>
#include	<signal.h>
#include	<fcntl.h>
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<adm3a.h>
#include	<grphcard.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#include	<com_mem.h>
#endif PICTINT
#include	"../h/terminal.h"
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<sys/stat.h>
#include	<sys/lock.h>
#include	<dnix/ireq.h>
#include	<dnix/errno.h>
#include	<dnix/fcodes.h>
#include	<dnix/mouse.h>
#include	<flash.h>
#include	"../h/config.h"
#include	"../h/keyboard.h"
#include	"../h/defs.h"
#include	"../h/version.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"
#include	"../h/dnixmacros.h"
#include	"../h/undefs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * The main routine.
 */

#define		CM_NOFORK	BITPOS(0)	/* do not fork option given */
#define		CM_NOLOCK	BITPOS(1)	/* do not lock in core option given */

main(argc, argv)
int	argc;		/* number of arguments */
char	**argv;		/* pointers to arguments */
{
	Register	  int	 tmp;		/* various uses */
	Register	  int	 i;		/* loop index and various uses */
	Register struct	  ireq	 *rqstp;	/* pointer to received request */
	Register	  char	 *cp;		/* various uses */
	Register	  long	 freesz;	/* percentage when memory compression */
	Register unsigned short	 baudrate;	/* keyboard baudrate */
	int			 caval;		/* command argument value */
	int			 options;	/* command option flags */
	long			 ma;		/* size of allocated memory */
	long			 mf;		/* size of free memory list */
	char			 *hndname;	/* name of window handler */
	char			 *fargs[3];	/* file arguments */
	struct		  stat	 tmpstat;	/* used to stat devices */
	struct		  acrtcp gca;		/* used to obtain addresses to graphic card */
	extern		  int	 errno;		/* error code */
	char			 *modmnt();
	char			 *cnvarg();
#ifdef PICTINT
	int			 childead();
	int			 datatrap();
#endif PICTINT

	/*
	 * Decode the arguments.
	 */
	baudrate = B9600;
	G_kbdascii = YES;
	options = 0;
	freesz = 25;
	fargs[0] = fargs[1] = fargs[2] = NULL;
	i = 0;
	if ((hndname = *argv) == NULL) {
		hndname = HNDNAME;
	}
	else {
		while (i <= 3 && (cp = *++argv) != NULL) {
			if (*cp != '-') {
				if (i < 3) {
					fargs[i] = cp;
				}
				i++;
			}
			else {
				while (i <= 3 && *++cp != '\0') {
					switch (*cp) {
					case 'V':
						write(STDOUT, SIGNON, SIGNONLEN);
						exit(0);
						break;
						
					case 'F':	/* do not fork */
						options |= CM_NOFORK;
						break;
					case 'l':	/* do not lock in core */
						options |= CM_NOLOCK;
						break;
					case 'm':	/* memory compression */
						if (*++cp == '\0') {
							cp = *++argv;
						}
						if ((cp = cnvarg(cp, &caval)) == NULL ||
						    caval < 0 || caval > 100) {
							i = 4;	/* make invalid */
						}
						else {
							freesz = caval;
						}
						break;
					case 't':	/* terminal emulator type */
						if (*++cp == '\0') {
							cp = *++argv;
						}
						if ((cp = cnvarg(cp, &caval)) == NULL) {
							i = 4;	/* make invalid */
						}
						else {
							G_termwin.wd_ttyp = caval;
							switch (caval) {
							case T_VG100:	/* VG100 terminal */
								break;
							case T_T4105:	/* Tektronix 4105 terminal */
								break;
							case T_T4010:	/* Tektronix 4010 terminal */
								break;
							case T_ADM3A:	/* ADM-3A terminal */
								G_termwin.wd_tflgs = 
									A3_FDX | A3_CURCTL | A3_AUTONL |
									A3_BEEP | A3_CLRSCR | A3_ADV;
								break;
#ifdef DATACOLOR
							case T_DC2:	/* DataColor 2 terminal */
								break;
#endif DATACOLOR
							default:
								i = 4;	/* make invalid */
								break;
							}
						}
						break;
					case 'k':	/* keyboard nationality */
						if (*++cp == '\0') {
							cp = *++argv;
						}
						if ((cp = cnvarg(cp, &caval)) == NULL) {
							i = 4;	/* make invalid */
						}
						else {
							switch (caval) {
							case 1:		/* US ASCII */
								G_kbd.kt_nat = KT_US;
								G_kbd.kt_minlk = 'a';
								G_kbd.kt_maxlk = 'z';
								break;
							case 46:	/* Swedish ASCII */
								G_kbd.kt_nat = KT_SWE;
								G_kbd.kt_minlk = '`';
								G_kbd.kt_maxlk = '~';
								break;
							default:
								i = 4;	/* make invalid */
								break;
							}
						}
						break;
					case 'b':	/* keyboard baud rate */
						if (*++cp == '\0') {
							cp = *++argv;
						}
						if ((cp = cnvarg(cp, &caval)) == NULL) {
							i = 4;	/* make invalid */
						}
						else {
							switch (caval) {
							case 50:
								baudrate = B50;
								break;
							case 75:
								baudrate = B75;
								break;
							case 110:
								baudrate = B110;
								break;
							case 134:
								baudrate = B134;
								break;
							case 150:
								baudrate = B150;
								break;
							case 200:
								baudrate = B200;
								break;
							case 300:
								baudrate = B300;
								break;
							case 600:
								baudrate = B600;
								break;
							case 1200:
								baudrate = B1200;
								break;
							case 1800:
								baudrate = B1800;
								break;
							case 2400:
								baudrate = B2400;
								break;
							case 4800:
								baudrate = B4800;
								break;
							case 9600:
								baudrate = B9600;
								break;
							case 19200:
								baudrate = B19200;
								break;
							case 38400:
								baudrate = B38400;
								break;
							default:
								i = 4;	/* make invalid */
								break;
							}
						}
						break;
					case 'd':	/* screen dim time */
						if (*++cp == '\0') {
							cp = *++argv;
						}
						if ((cp = cnvarg(cp, &caval)) == NULL || caval < 0) {
							i = 4;	/* make invalid */
						}
						else {
							G_dim.dcs_time = 2 * caval;
						}
						break;
					case 'w':	/* exit wait time */
						if (*++cp == '\0') {
							cp = *++argv;
						}
						if ((cp = cnvarg(cp, &caval)) == NULL || caval < 0) {
							i = 4;	/* make invalid */
						}
						else {
							G_waitexit = caval;
						}
						break;
					default:
						i = 4;		/* make invalid */
						break;
					}
				}
			}
		}
	}
	if (i != 3) {
		usage(hndname);		/* not all files given */
	}

	/*
	 * Get the status of the mount file and check that the file type
	 * is correct.
	 */
	if (stat(fargs[0], &G_mntstat) < 0 || (G_mntstat.st_mode & S_IFMT) != S_IFDIR) {
		missing(hndname, fargs[0]);
	}

	/*
	 * Check the status for the keyboard TTY device.
	 */
	if (stat(fargs[1], &tmpstat) < 0 || (tmpstat.st_mode & S_IFMT) != S_IFCHR) {
		missing(hndname, fargs[1]);
	}

	/*
	 * Modify the mode flags for the mount file so it looks like a
	 * character special file and use the major and minor numbers for
	 * the keyboard TTY device.
	 */
	G_mntstat.st_dev = -getpid();
	G_mntstat.st_mode &= ~S_IFMT;
	G_mntstat.st_mode |= S_IFCHR;
	G_mntstat.st_nlink = 1;
	G_mntstat.st_rdev = tmpstat.st_rdev;

	/*
	 * Check the status for the mouse device and compute the minor number
	 * for it.
	 */
	if (stat(fargs[2], &tmpstat) < 0 || (tmpstat.st_mode & S_IFMT) != S_IFCHR ||
	    (tmp = minor(tmpstat.st_rdev)) < 0 || tmp > 3) {
		missing(hndname, fargs[2]);
	}

	/*
	 * Read the screen parameters.
	 */
	if ((cp = modmnt(fargs[0])) == NULL) {
		error3(hndname, fargs[0], "is too long");
	}
	if ((i = open(cp, 0)) < 0 || gc_rdpar(i, &G_param) != 0) {
		error3(hndname, cp, " has illegal format");
	}

	/*
	 * Set up some of the terminal window parameters.
	 */
	if (G_param.ed_xorg >= 0 && G_param.ed_xorg + G_param.ed_xsiz <= SCXSIZE &&
	    G_param.ed_yorg >= 0 && G_param.ed_yorg + G_param.ed_ysiz <= SCYSIZE) {

		/*
		 * This will create a valid terminal window.
		 */
		G_termwin.wd_vxorg = G_param.ed_xorg;
		G_termwin.wd_vyorg = SCYSIZE - G_param.ed_yorg - G_param.ed_ysiz;
		G_termwin.wd_vxsz = G_termwin.wd_wxsz = G_param.ed_xsiz;
		G_termwin.wd_vysz = G_termwin.wd_wysz = G_param.ed_ysiz;
	}

	/*
	 * Display a sign on message.
	 */
	write(STDOUT, SIGNON, SIGNONLEN);

	/*
	 * Close all channels.
	 */
	for (i = 0 ; i < _NFILE ; i++) {
		close(i);
	}

	/*
	 * Change process group.
	 */
	setpgrp();

	/*
	 * Mount on the given file or directory.
	 */
	if ((i = MOUNT(fargs[0], strlen(fargs[0]))) != MNTDIRLU) {
		panicerr(HE_MOUNT, -i);		/* failed to mount */
	}

	/*
	 * Open the keyboard TTY device.
	 */
	if (open(fargs[1], 2) != TTY_LU || fcntl(TTY_LU, F_SETCT, 0) < 0) {
		panicerr(HE_TTY, errno);
	}

	/*
	 * Open the mouse device.
	 */
	if (open(fargs[2], 2) != MOUS_LU) {
		panicerr(HE_MOUS, errno);
	}

	/*
	 * Get addresses to the graphic card.
	 */
	if (gc_addr(tmp, &gca) != 0) {
		panicerr(HE_MAP, 0);
	}

	/*
	 * Move the addresses to the structure used to initialize the WDI.
	 */
	G_cf.cf_regs.cf_areg = gca.ap_aregp;
	G_cf.cf_regs.cf_sreg = gca.ap_sregp;
	G_cf.cf_regs.cf_creg = gca.ap_cwregp;
	G_cf.cf_regs.cf_crreg = gca.ap_crregp;
	G_cf.cf_regs.cf_drd = gca.ap_drdp;
	G_cf.cf_regs.cf_dstat = gca.ap_dstatp;

	/*
	 * Ignore some signals and make sure the rest are set to the default.
	 */
	for (i = 1 ; i < NSIG ; i++) {
		signal(i, SIG_DFL);
	}

	/*
	 * If the terminal mode is enabled by a login process, we will receive
	 * a hangup signal when the user logs out. Ignore SIGHUP!
	 */
	signal(SIGHUP, SIG_IGN);

#ifndef PICTINT
	signal(SIGINT, SIG_IGN);
#endif  PICTINT
	signal(SIGQUIT, SIG_IGN);
#ifdef PICTINT

	/*
	 * Trap the signal saying that a child process has died and the signal
	 * saying that new Picture Data are present.
	 */
	signal(SIGCLD, childead);
	signal(SIGDATA, datatrap);
#endif PICTINT

	/*
	 * Initialize the graphic card.
	 */
	G_cf.cf_colrs = gc_init(&G_param, &G_paldata[0]);

	/*
	 * Initialize the MMR and WDI routines.
	 */
	if (m_init(MR_LCNT) != 0) {
		panicerr(HE_MMR, 0);
	}
	v_init(&G_cf);

#ifdef PICTINT

	/*
	 * Initialize the Picture Interpreter.
	 */
	i_init(CMAPSZ, GFMAXNO + 1);
#endif PICTINT

	/*
	 * Load the character font 0 (from file).
	 * Note that this font will be loaded as long as the handler is
	 * running.
	 */
	if (loadfont(0) != OK) {
		panicerr(HE_FONT, 0);
	}

	/*
	 * Set up the TTY appropriately.
	 */
	settty(baudrate);

	/*
	 * Make the keyboard look dead.
	 */
	kb_quit();

	/*
	 * If the '-F' option has not been given, make sure we are running in
	 * the background.
	 */
	if ((options & CM_NOFORK) == 0) {
		if (fork() != 0) {
			exit(0);
		}
	}

	/*
	 * If the '-l' option has not been given, lock the code segment in
	 * core.
	 */
	if ((options & CM_NOLOCK) == 0) {
		plock(TXTLOCK);
	}

	/*
	 * Enable the keyboard signal.
	 */
	ttysig();
	G_keyin = NO;

	/*
	 * Enable the mouse signal.
	 */
	moussig();
	G_mousin = NO;

	/*
	 * Start the screen dim feature if necessary.
	 */
	G_dim.dcs_cnt = G_dim.dcs_time + 1;
	if (G_dim.dcs_time > 0) {
		alrmtrp();
	}
	else {

		/*
		 * The DIMCHECK() macro restores 'dcs_cnt' to 'dcs_time'.
		 * Therefore we have to set 'dcs_time' to a non-zero value
		 * to prevent the screen from being "dimmed" all the time.
		 * This will not make the screen "dim" since we have not
		 * enabled the alarm signal.
		 */
		G_dim.dcs_time = 2;
	}

	/*
	 * We start in a sleeping mode.
	 */
	G_state = ST_SLEEP;
	termtrap();
	G_sigterm = NO;

	/*
	 * The main loop: Wait for requests and serve them until a terminate
	 * signal is received.
	 */
	rqstp = &G_rqst;
	while (G_sigterm == NO) {

		/*
		 * Check if it is time to dim the screen.
		 */
		if (G_dim.dcs_cnt <= 0) {
			offscreen();
		}

		/*
		 * Check if a mouse change.
		 */
		else if (G_mousin != NO) {
			mousinput();
		}

		/*
		 * Check if there is something to read from the keyboard.
		 */
		else if (G_keyin != NO) {
			ttyinput();
		}
#ifdef PICTINT

		/*
		 * Check if any child process has died.
		 */
		else if (G_cld != NO) {
			fixdead();
		}

		/*
		 * Check if any new Picture Data is present.
		 */
		else if (G_pictdata != NO) {
			getpdata();
		}
#endif PICTINT
		else {

			/*
			 * Check if the free memory list has become big enough
			 * for it to be worthwile to compress the memory.
			 */
			m_stat(&ma, &mf);
			if (100 * mf > freesz * ma) {

				/*
				 * More than "freesz" % of the allocated
				 * memory is unused.
				 */
				m_compress();
			}

			/*
			 * Wait for a request to come in.
			 */
			else if (read(MNTDIRLU, (char *)rqstp, sizeof(struct ireq)) < 0) {
				if (errno != -(EINTR)) {

					/*
					 * We were not interrupted by a
					 * signal, panic.
					 */
					panicerr(HE_RQUE, errno);
				}
			}
			else {

				/*
				 * Serve the received request.
				 */
				switch (rqstp->ir_fc) {

				case F_CREATE:
				case F_OPEN:		/* open */

					openwin();
					break;

				case F_CLOSE:		/* close */

					closewin();
					break;

				case F_IOCR:		/* i/o control read  */
				case F_IOCW:		/* i/o control write */

					iocntrl();
					break;

				case F_WRITE:		/* write */

					writewin();
					break;

				case F_READ:		/* read */

					readwin();
					break;

				case F_CANCEL:		/* cancel a request */

					cancelreq();
					break;

				case F_LOCATE:		/* locate open */

					i = EMFILE;
					cp = (char *)&G_oid[MAXWINS+1];
					for (tmp = MAXWINS + 1 ; tmp < MAXWINS + MAXLOC + 1 ; tmp++) {
						if (*((int *)cp) == 0) {
							i = newid();	/* get a new id */
							*((int *)cp) = i;
							break;
						}
						cp += sizeof(int);
					}
					TERMREQ(rqstp->ir_rn, i, OP_SDIR);
					break;

				case F_CPROT:		/* change protection */

					G_mntstat.st_mode &= ~(S_IRWXU | S_IRWXG | S_IRWXO);
					G_mntstat.st_mode |= rqstp->ir_upar & (S_IRWXU | S_IRWXG | S_IRWXO);
					TERMREQ(rqstp->ir_rn, 0, 0);
					break;

				case F_CUID:		/* change user id */

					G_mntstat.st_uid = rqstp->ir_upar;
					TERMREQ(rqstp->ir_rn, 0, 0);
					break;

				case F_CGID:		/* change group id */

					G_mntstat.st_gid = rqstp->ir_upar;
					TERMREQ(rqstp->ir_rn, 0, 0);
					break;

				default:		/* illegal function code */

					TERMREQ(rqstp->ir_rn, EBADFC, 0);
					break;
				}
			}
		}
	}

	/*
	 * A terminate signal has been received.
	 */
	terminate();
	gc_cleds();				/* unlight LED's */
	ioctl(TTY_LU, TCSETA, &G_ttysave);

	exit(0);
}	/* end of main() */

#undef	CM_NOFORK
#undef	CM_NOLOCK



/*
 * This function converts a decimal ASCII string to binary and puts the
 * result at the specified location. If no errors, a pointer to the last
 * digit in the number is returned otherwise a null pointer is returned.
 */

static char *
cnvarg(cp, valp)
Register char	*cp;	/* pointer to decimal string */
int		*valp;	/* where to put the result */
{
	Register int	val;	/* binary value */

	if (cp == NULL || *cp == '\0') {
		return(NULL);
	}
	val = 0;
	while (*cp >= '0' && *cp <= '9') {
		val = 10 * val + *cp++ - '0';
	}
	if (*cp != '\0') {
		return(NULL);
	}
	*valp = val;

	return(cp - 1);
}	/* end of cnvarg() */



/*
 * This function adds the string '/param' to the specified mount file.
 * A pointer to the new string is returned. The new string is put in a global
 * data area. A null pointer is returned if the new string does not fit.
 */

static char *
modmnt(cp)
Register char	*cp;	/* pointer to mount file name */
{
	Register char	*cp1;	/* pointer to new string */
	Register char	c;	/* last copied character */

	if (strlen(cp) >= WRBUFSZ - 6) {
		return((char *)NULL);
	}
	cp1 = &G_work.wa_wrbuf[0];
	c = '\0';
	while (*cp != '\0') {
		c = *cp++;
		*cp1++ = c;
	}
	if (c != '/') {
		*cp1++ = '/';
	}
	cp = "param";
	while ((*cp1++ = *cp++) != '\0')
		;

	return(&G_work.wa_wrbuf[0]);
}	/* end of modmnt() */



/*
 * Write the correct syntax on the standard error output and then exit.
 */

static
usage(name)
char	*name;		/* name of the window handler */
{
	dsperr("usage: ");
	dsperr(name);
	dsperr(" [-Fl] [-b<n>] [-d<n>] [-k<n>] [-m<n>] [-t<n>] [-w<n>] <mntfile> <kbddev> <mousedev>\n");
	waitexit(1);
}	/* end of usage() */



/*
 * Write the name of the window handler followed by a file name and a message
 * indicating that the file is missing or of illegal type to the standard
 * error output and then exit.
 */

static
missing(name, file)
char	*name;		/* name of window handler */
char	*file;		/* name of file */
{
	error3(name, file, " is missing or of illegal type");
}	/* end of missing() */



/*
 * Write the name of the window handler followed by a file name and a message
 * to the standard error output and then exit.
 */

static
error3(name, file, msg)
char	*name;		/* name of window handler */
char	*file;		/* filename */
char	*msg;		/* message */
{
	dsperr(name);
	dsperr(": ");
	dsperr(file);
	dsperr(msg);
	dsperr("\n");
	waitexit(1);
}	/* end of error3() */



/*
 * Write a string to the standard error output.
 */

static
dsperr(cp)
char	*cp;		/* string to write */
{
	write(STDERR, cp, strlen(cp));
	return;
}	/* end of dsperr() */



/*
 * Exit, but if specified wait until a terminate signal is received or until
 * the the specified amount of time has elapsed.
 */

static
waitexit(estat)
int	estat;		/* exit status */
{
	Register int	i;		/* loop index */
	int		termtrap();

	if (G_waitexit >= 0) {

		/*
		 * Ignore all signals which are not set to the default.
		 */
		for (i = 1 ; i < NSIG ; i++) {
			if (signal(i, SIG_IGN) == SIG_DFL) {
				signal(i, SIG_DFL);
			}
		}
		termtrap();
		if (G_waitexit > 0) {
			signal(SIGALRM, termtrap);
			alarm(G_waitexit);
		}
		pause();
	}

	exit(estat);
}	/* end of waitexit() */



/*
 * This function avoids a lot of extra code being loaded from the standard
 * C library.
 */

exit(stat)
int	stat;		/* exit status */
{
	_exit(stat);
}	/* end of exit() */



/*
 * This function issues a read system call until no error occures or the error
 * is not an EINTR error.
 */

int
sigread(fd, p, size)
int	fd;		/* file descriptor */
char	*p;		/* buffer pointer */
int	size;		/* size */
{
	int		cnt;		/* read count */
	extern	int	errno;

	while ((cnt = read(fd, p, size)) < 0 && errno == -(EINTR))
		;

	return(cnt);
}	/* end of sigread() */



/*
 * This function finds out if the keyboard is a DIAB keyboard or not and
 * then sets up the TTY device driver appropriately.
 */

static
settty(baudrate)
int	baudrate;	/* baudrate to use if not DIAB keyboard */
{
	Register	int	i;	/* counter */
	char			c[1];	/* 1 character buffer */
	static	struct	termio	t;	/* used to set up keyboard TTY */

	ioctl(TTY_LU, TCGETA, &G_ttysave);
	t.c_cflag = G_ttysave.c_cflag;
	t.c_cflag &= ~(CBAUD | CSIZE | PARENB);
	t.c_cflag |= DFLTBAUD | CS8 | CLOCAL;
	G_ttyflg = YES;
	ioctl(TTY_LU, TCSETA, &t);

	/*
	 * Check 3 times if it is a DIAB keyboard.
	 */
	i = 3;
	do {
		c[0] = (char)0xa4;
		write(TTY_LU, &c[0], 1);
		nap(100);
		if (read(TTY_LU, &c[0], 1) == 1 && c[0] == (char)0xaa) {
			baudrate = DFLTBAUD;	/* it is a DIAB keyboard */
			G_kbdascii = NO;
			break;
		}
	} while (--i > 0);
	t.c_cflag &= ~CBAUD;
	t.c_cflag |= baudrate;
	ioctl(TTY_LU, TCSETA, &t);

	return;
}	/* end of settty() */



/*
 * This routine is called when one or more characters are received from the
 * keyboard TTY device.
 * The characters are put on the input queue for the top window (if there are
 * any windows) and echoed if appropriate.
 * If possible, pending read requests for the top window are served.
 * If the output previously was stopped and now will be started, all pending
 * write requests for the top window are served.
 */

ttyinput()
{
	Register int	cnt;	/* number of read characters */
	Register int	cnt2;	/* characters left when processed by terminal emulator */

	DIMCHECK();
	G_keyin = NO;

	/*
	 * Make sure that there is anything to read from the keyboard TTY
	 * device.
	 */
	while ((cnt = read(TTY_LU, &G_inbuf[0], INBUFSZ)) != 0) {
		if (cnt > 0) {
			cnt2 = cnt;
			if (G_kbdascii != NO || (cnt2 = kb_kmap(&G_inbuf[0], cnt2)) > 0) {

				/*
				 * Now put the string on the input buffer for
				 * the level zero window.
				 */
				v_kbputs(&G_inbuf[0], cnt2);
			}
			if (cnt < INBUFSZ) {
				break;
			}
		}
	}

	return;
}	/* end of ttyinput() */



/*
 * This function is called when a mouse change has occured.
 */

mousinput()
{
	Register int	xoffs;		/* position change - x direction */
	Register int	yoffs;		/* position change - y direction */

	DIMCHECK();
	G_mousem = YES;
	xoffs = G_msmv.mp_x;
	yoffs = G_msmv.mp_y;
	G_msmv.mp_x = 0;
	G_msmv.mp_y = 0;
	G_mousem = NO;
	G_mousin = NO;
	if (xoffs != 0 || yoffs != 0) {

		/*
		 * The mouse has moved.
		 */
		xoffs += G_mspos.mp_x;
		if (xoffs < 0) {
			xoffs = 0;
		}
		else if (xoffs > SCXSIZE - 1) {
			xoffs = SCXSIZE - 1;
		}
		yoffs += G_mspos.mp_y;
		if (yoffs < 0) {
			yoffs = 0;
		}
		else if (yoffs > SCYSIZE - 1) {
			yoffs = SCYSIZE - 1;
		}

		/*
		 * Pan the screen if necessary.
		 */
		gc_pan2(xoffs, (SCYSIZE - 1) - yoffs, &G_param);
		v_mousch(M_MOVE, xoffs, yoffs);

		G_mspos.mp_x = xoffs;
		G_mspos.mp_y = yoffs;
	}

	/*
	 * Get mouse button changes from the mouse button FIFO until we have
	 * processed them all.
	 */
	while ((xoffs = getmbfifo()) >= 0) {
		v_mousch(xoffs, 0, 0);
	}

	return;
}	/* end of mousinput() */



/*
 * Routine to output a panic error code and status to the console and then
 * exit.
 */

panicerr(errcode, status)
Register int	errcode;	/* error code */
int		status;		/* error status */
{
	struct	errlist {
		int		code;		/* error code */
		const	char	*s;		/* error string */
	};
	Register const	struct	errlist	*etp;	/* pointer into error table */

	static	 const	struct	errlist	errtab[] = {
		HE_TTY,    "failed to open keyboard TTY device",
		HE_MOUS,   "failed to open mouse device",
		HE_MMR,    "failed to initialize the MMR",
		HE_MOUNT,  "failed to mount",
		HE_MAP,    "failed to get I/O pages",
		HE_RQUE,   "failed to read request queue",
		HE_RHINFO, "failed to read handler info",
		HE_WHINFO, "failed to write handler info",
		HE_RRRQ,   "failed to reread request queue",
		HE_TERM,   "failed to go to terminal mode",
		HE_FONT,   "font 0 is missing or of illegal format",
		0, NULL
	};

	if (G_ttyflg != NO) {
		ioctl(TTY_LU, TCSETA, &G_ttysave);
	}
	etp = &errtab[0];
	while (etp->s != NULL && etp->code != errcode) {
		etp++;
	}
	if (etp->s == NULL) {
		dnix(F_LOGC, "error code = %d (status = %d)", errcode, status);
	}
	else {
		dnix(F_LOGC, "%s (status = %d)", etp->s, status);
	}

	waitexit(1);
}	/* end of panicerr() */



/*
 * Come here if the catchable terminate signal is sent to the window handler.
 */

static
termtrap()
{
	signal(SIGTERM, termtrap);
	G_sigterm = YES;

	return;
}	/* end of termtrap() */



/*
 * This function sets a flag indicating that something has been entered from
 * the keyboard. Then it enables the keyboard signal again.
 */

static
ttysig()
{
	static	int	sig = SIGKBD;

	G_keyin = YES;
	signal(SIGKBD, ttysig);
	ioctl(TTY_LU, PKEYSIG, &sig);

	return;
}	/* end of ttysig() */



/*
 * Variables used to hold a FIFO for the mouse button changes. These are
 * used by moussig() and getmbfifo().
 */

static	volatile char		   Mbfifo[MBFIFOSZ];	/* the FIFO buffer */
static		 char	*	   Mbfbeg = &Mbfifo[0];	/* pointer to next change in FIFO */
static	volatile char	* volatile Mbfend = &Mbfifo[0];	/* pointer beyond last change in FIFO */



/*
 * This function accumulates mouse movements and sets a flag saying that
 * the mouse has changed when a mouse signal is received.
 */

static
moussig()
{
	Register	int	 diffbutton;	/* button change */
	Register	int	 newbutton;	/* new button status */
	static		int	 lastbutton = 0;/* last mouse button status */
	static		int	 xoffacc = 0;	/* accumulated x movement */
	static		int	 yoffacc = 0;	/* accumulated y movement */
	static	struct	mousepos ms = {		/* driver puts mouse status here */
		0, 0, 0
	};
	static	struct	mouseio  msio = {	/* structure used for mouse ioctl */
		SIGMOUS,
		&ms
	};

	/*
	 * Check if any mouse button changes and if so put them on the
	 * mouse buttons FIFO.
	 */
	diffbutton = lastbutton;
	lastbutton = newbutton = ms.mp_key;
	diffbutton ^= newbutton;
	if (diffbutton & MB_LEFT) {
		if (newbutton & MB_LEFT) {
			*Mbfend = M_CMDBEG;
		}
		else {
			*Mbfend = M_CMDEND;
		}
		if (++Mbfend >= &Mbfifo[MBFIFOSZ]) {
			Mbfend = &Mbfifo[0];
		}
	}
	if (diffbutton & MB_MID) {
		if (newbutton & MB_MID) {
			*Mbfend = M_CPBEG;
		}
		else {
			*Mbfend = M_CPEND;
		}
		if (++Mbfend >= &Mbfifo[MBFIFOSZ]) {
			Mbfend = &Mbfifo[0];
		}
	}
	if (diffbutton & MB_RIGHT) {
		if (newbutton & MB_RIGHT) {
			*Mbfend = M_CMDLEV;
			if (++Mbfend >= &Mbfifo[MBFIFOSZ]) {
				Mbfend = &Mbfifo[0];
			}
		}
	}

	if (G_mousem != NO) {
		xoffacc += ms.mp_xoff;
		yoffacc += ms.mp_yoff;
	}
	else {
		G_msmv.mp_x += xoffacc + ms.mp_xoff;
		G_msmv.mp_y += yoffacc + ms.mp_yoff;
		xoffacc = 0;
		yoffacc = 0;
	}
	G_mousin = YES;

	/*
	 * Set up mouse signal.
	 */
	signal(SIGMOUS, moussig);
	ioctl(MOUS_LU, MIOSIG, &msio);

	return;
}	/* end of moussig() */



/*
 * Alarm signal trap funtion used to handle the automatic screen dim feature.
 */

static
alrmtrp()
{
	if (G_dim.dcs_cnt > 0) {
		G_dim.dcs_cnt--;
	}
	signal(SIGALRM, alrmtrp);
	alarm(30);

	return;
}	/* end of alrmtrp() */



/*
 * This function returns the next mouse button change from the FIFO.
 * If no more changes, a negative value is returned.
 */

int
getmbfifo()
{
	int	mouschng;	/* mouse change */

	if (Mbfbeg == Mbfend) {
		return(-1);		/* no changes */
	}
	else {
		mouschng = *Mbfbeg;
		if (++Mbfbeg >= &Mbfifo[MBFIFOSZ]) {
			Mbfbeg = &Mbfifo[0];
		}
	}

	return(mouschng);
}	/* end of getmbfifo() */



/*
 * This function dims the screen stepwise. Each time it is called, all the
 * intensities in the palette are divided by two.
 */

static
offscreen()
{
	Register unsigned char	*sp;		/* pointer to non-modified palette table */
	Register unsigned char	*dp;		/* pointer to modified palette table */
	Register	  int	cnt;		/* counter */
	Register unsigned int	shft;		/* amount to shift the palette intensities */
	unsigned	  char	buf[3*256];	/* temporary palette table */

	if (G_dim.dcs_dim == NO) {
		G_dim.dcs_dim = YES;
		G_dim.dcs_shft = 0;
	}
	if (G_dim.dcs_shft < 8) {
		G_dim.dcs_shft++;
		if (G_dim.dcs_wn == MAXWINS ||
		    (sp = (unsigned char *)m_find(MR_PALTAB, G_wtowt[G_dim.dcs_wn])) == NULL) {
			sp = &G_paldata[0];
		}
		shft = G_dim.dcs_shft;
		cnt = 3 * 256;
		dp = &buf[0];
		do {
			*dp++ = (*sp++) >> shft;
		} while (--cnt > 0);
		if (G_dim.dcs_wn == MAXWINS) {
			cnt = -1;
		}
		else {
			cnt = G_wtowt[G_dim.dcs_wn];
		}
		offflash();
		gc_tpal(&buf[0]);
		if (cnt >= 0) {
			onflash(cnt);
		}
	}
	G_dim.dcs_cnt = G_dim.dcs_time;

	return;
}	/* end of offscreen() */



/*
 * This function restores a dimmed screen.
 */

onscreen()
{
	unsigned char	*p;	/* pointer to palette table */
	int		tmp;	/* temporary */

	if (G_dim.dcs_wn == MAXWINS ||
	    (p = (unsigned char *)m_find(MR_PALTAB, G_wtowt[G_dim.dcs_wn])) == NULL) {
		p = &G_paldata[0];
	}
	if (G_dim.dcs_wn == MAXWINS) {
		tmp = -1;
	}
	else {
		tmp = G_wtowt[G_dim.dcs_wn];
	}
	offflash();
	gc_tpal(p);
	if (tmp >= 0) {
		onflash(tmp);
	}
	G_dim.dcs_dim = NO;

	return;
}	/* end of onscreen() */



/*
 * This function sets up the palette for the specified window.
 * If the window number is MAXWINS, the global palette is set up.
 */

setuppal(wn)
int	wn;	/* WDI window number */
{
	Register unsigned char	*p;	/* pointer to palette data */

	/*
	 * Compute a pointer to the palette data table.
	 */
	if (wn == MAXWINS || (p = (unsigned char *)m_find(MR_PALTAB, G_wtowt[wn])) == NULL) {
		p = &G_paldata[0];
	}

	/*
	 * Save the window number. Needed by the screen dim feature.
	 */
	G_dim.dcs_wn = wn;

	if (wn == MAXWINS) {
		wn = -1;
	}
	else {
		wn = G_wtowt[wn];
	}
	offflash();
	gc_tpal(p);
	if (wn >= 0) {
		onflash(wn);
	}

	return;
}	/* end of setuppal() */



/*
 * The following three functions (setflash, onflash, and offflash) are
 * used to handle the colour flash feature. Note that colour flash MUST
 * always be turned of before any change to the palette is done.
 */

static	int	Lastid = -1;	/* id. of last flash info set up */



/*
 * This function turn flash on for one colour index.
 */

setflash(id, fip)
int			 id;	/* id. (i.e. LU number) for window to set flash for */
Register struct	flshinfo *fip;	/* flash data */
{
	struct	mouseflash mf;	/* used to call mouse driver */

	Lastid = id;
	mf.index = fip->fi_col;
	mf.colour[0].time = fip->fi_time[0];
	mf.colour[0].red = fip->fi_red[0];
	mf.colour[0].green = fip->fi_grn[0];
	mf.colour[0].blue = fip->fi_blu[0];
	mf.colour[1].time = fip->fi_time[1];
	mf.colour[1].red = fip->fi_red[1];
	mf.colour[1].green = fip->fi_grn[1];
	mf.colour[1].blue = fip->fi_blu[1];
	mf.colour[2].time = 0;
	IOCTLW(MOUS_LU, MIOFLASH, (char *)&mf, sizeof(struct mouseflash));

	return;
}	/* end of setflash() */



/*
 * This function is used to turn colour flash on.
 */

onflash(id)
int	id;	/* id. (i.e. LU number) for the window to turn flash on for */
{
	Register struct	flshinfo   *fip;	/* pointer to flash data */
	Register	int	   i;		/* counter */
	struct		mouseflash mf;		/* used to call mouse driver */

	Lastid = -1;
	if ((fip = (struct flshinfo *)m_find(MR_FLASH, id)) != NULL) {
		Lastid = id;
		i = MAXFLASH;
		do {
			if (fip->fi_time[0] > 0) {
				mf.index = fip->fi_col;
				mf.colour[0].time = fip->fi_time[0];
				mf.colour[0].red = fip->fi_red[0];
				mf.colour[0].green = fip->fi_grn[0];
				mf.colour[0].blue = fip->fi_blu[0];
				mf.colour[1].time = fip->fi_time[1];
				mf.colour[1].red = fip->fi_red[1];
				mf.colour[1].green = fip->fi_grn[1];
				mf.colour[1].blue = fip->fi_blu[1];
				mf.colour[2].time = 0;
				IOCTLW(MOUS_LU, MIOFLASH, (char *)&mf, sizeof(struct mouseflash));
			}
			fip++;
		} while (--i > 0);
	}

	return;
}	/* end of onflash() */



/*
 * This function is used to turn colour flash off.
 */

offflash()
{
	Register struct	flshinfo   *fip;	/* pointer to flash data */
	Register	int	   i;		/* counter */
	struct		mouseflash mf;		/* used when calling mouse driver */

	if (Lastid >= 0) {
		if ((fip = (struct flshinfo *)m_find(MR_FLASH, Lastid)) != NULL) {
			i = MAXFLASH;
			do {
				if (fip->fi_time[0] > 0) {
					mf.index = fip->fi_col;
					mf.colour[0].time = 0;
					IOCTLW(MOUS_LU, MIOFLASH, (char *)&mf, sizeof(struct mouseflash));
				}
				fip++;
			} while (--i > 0);
		}
		Lastid = -1;
	}

	return;
}	/* end of offflash() */
