/* window.c */

/*
 * This file contains functions for the Picture Building program which makes
 * requests directly to the window handler.
 */

/* 1986-04-22, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	mainwin()
 *	getwcols()
 *	mainicons()
 *	docolmw()
 *	iconinp()
 *	winpanic()
 */

#include	<stdio.h>
#include	<signal.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>
#include	"../h/display.h"
#include	"../h/icon.h"
#include	"../h/defs.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#define		DFLTMNT		"/dev/dwh1"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function opens the main window for the Picture Building program.
 */


mainwin()
{
	Register int	i;		/* loop index */
	Register char	*mntname;	/* name of window handler mount file */
	char		*getenv();
	static	struct	windat	mwin = {
		MVIRXORG,			/* wd_vxorg */
		MVIRYORG,			/* wd_vyorg */
		MVIRXSZ,			/* wd_vxsz */
		MVIRYSZ,			/* wd_vysz */
		0,				/* wd_wxorg */
		0,				/* wd_wyorg */
		MVIRXSZ,			/* wd_wxsz */
		MVIRYSZ,			/* wd_wysz */
		1,				/* wd_bbcol */
		0,				/* wd_bfcol */
		1,				/* wd_wbcol */
		0,				/* wd_wfcol */
		0,				/* wd_imsk */
		DLBORDER,			/* wd_bord */
		0,				/* wd_symb */
		BX_CLOS | BX_MOVE | BX_SIZE | BX_HSCR | BX_VSCR,
						/* wd_box */
		W_SBMAP | W_IEXBF,		/* wd_flags */
		T_VG100,			/* wd_ttyp */
		0,				/* wd_tflgs */
		SIGTERM,			/* wd_clsig */
		0,				/* wd_chsig */
		0,				/* wd_tsig */
		0				/* wd_ntsig */
	};
	static	struct	headata	hd = {
		" Picture Builder ",			/* hd_str[] */
		0,					/* hd_sgn */
		H_INVTOP				/* hd_flags */
	};

	if ((mntname = getenv("WINMNT")) == NULL) {
		mntname = DFLTMNT;
	}

	/*
	 * Close all channels except the standard error output.
	 */
	for (i = STDIN ; i < _NFILE ; i++) {
		if (i != STDERR) {
			close(i);
		}
	}

	/*
	 * Set all signals to the default.
	 */
	for (i = 1 ; i < NSIG ; i++) {
		signal(i, SIG_DFL);
	}

	/*
	 * Change process group.
	 */
	setpgrp();

	/*
	 * Open a channel for the window.
	 */
	if (open(mntname, 2) != STDIN) {
		fnerrex(Progname, "failed to open the main window channel\n");
	}
	dup(STDIN);

	/*
	 * Create the main window.
	 */
	if (WINCREAT(STDIN, &mwin) != 0) {
		fnerrex(Progname, "failed to create the main window\n");
	}
	WINHEAD(STDIN, &hd);

	if ((i = fork()) < 0) {
		fnerrex(Progname, "failed to fork\n");
	}
	if (i != 0) {
		exit(0);
	}
	close(STDERR);
	dup(STDIN);

	return;
}	/* end of mainwin() */



/*
 * This function fetches the background and foreground colours for the main
 * window.
 */

getwcols()
{
	struct	windat	wd;	/* used to get window status */

	if (WINSTAT(STDIN, &wd) != 0) {

		/*
		 * We are not running in a window.
		 */
		fnerrex(Progname, "not a window\n");
	}
	Bcol = wd.wd_wbcol;
	Fcol = wd.wd_wfcol;

	return;
}	/* end of getwcols() */



/*
 * Set up all the icons in the main window.
 */

mainicons()
{
	Register	int	i;		/* counter */
	Register	int	x;		/* x origin of icon */
	Register	int	y;		/* y origin of icon */
	Register	int	code;		/* code to be sent by icon */
	struct		icondat id;		/* used to set up icon */
	static	struct	icondat	sllid = {	/* scroll long left icon data */
		XOPMSB + XOSLLB,
		YOPMSB + YOSLLB,
		40,
		16,
		{
			PMSBCOD + SLLCOFFS,
			'\0'
		},
		0,
		I_BEGIN | I_RQST | I_LZERO,
		VOID
	};
	static	struct	icondat	sslid = {	/* scroll short left icon data */
		XOPMSB + XOSSLB,
		YOPMSB + YOSSLB,
		24,
		16,
		{
			PMSBCOD + SSLCOFFS,
			'\0'
		},
		0,
		I_BEGIN | I_RQST | I_LZERO,
		VOID
	};
	static	struct	icondat	slrid = {	/* scroll long right icon data */
		XOPMSB + XOSLRB,
		YOPMSB + YOSLRB,
		40,
		16,
		{
			PMSBCOD + SLRCOFFS,
			'\0'
		},
		0,
		I_BEGIN | I_RQST | I_LZERO,
		VOID
	};
	static	struct	icondat	ssrid = {	/* scroll long left icon data */
		XOPMSB + XOSSRB,
		YOPMSB + YOSSRB,
		24,
		16,
		{
			PMSBCOD + SSRCOFFS,
			'\0'
		},
		0,
		I_BEGIN | I_RQST | I_LZERO,
		VOID
	};

	/*
	 * Set up all the Picture Menu icons.
	 */
	code = SPICTCOD;
	x = XCPICT;
	y = YCPICT;
	i = SPICTCNT;
	do {
		id.id_xorg = x;
		id.id_yorg = y;
		id.id_xsz = XSUBPSZ;
		id.id_ysz = YSUBPSZ;
		id.id_seq[0] = code;
		id.id_seq[1] = '\0';
		id.id_imsk = 0;
		id.id_flags = I_BEGIN | I_RQST | I_LZERO;
		if (WINICON(STDIN, &id) != 0) {
			goto error;
		}
		x += XDPICT;
		y += YDPICT;
		code++;
	} while (--i > 0);

	/*
	 * Set up all the Primitive Menu icons.
	 */
	code = PRIMCOD;
	x = XCPRIM;
	y = YCPRIM;
	i = PRIMCNT;
	do {
		id.id_xorg = x;
		id.id_yorg = y;
		id.id_xsz = XPRIMSZ;
		id.id_ysz = YPRIMSZ;
		id.id_seq[0] = code;
		id.id_seq[1] = '\0';
		id.id_imsk = 0;
		id.id_flags = I_BEGIN | I_RQST | I_LZERO;
		if (WINICON(STDIN, &id) != 0) {
			goto error;
		}
		x += XDPRIM;
		y += YDPRIM;
		code++;
	} while (--i > 0);

	/*
	 * Set up the four Picture Menu Scroll Bar icons.
	 */
	if (WINICON(STDIN, &sllid) != 0 || WINICON(STDIN, &sslid) != 0 ||
	    WINICON(STDIN, &slrid) != 0 || WINICON(STDIN, &ssrid) != 0) {
		goto error;
	}

	return;

error:			/* come here if error */
	winpanic("failed to set up icon\n\r");
}	/* end of mainicons() */



/*
 * This function opens the Colour Menu window, draws all the colours in it,
 * sets up appropriate icons, and then returns the file descriptor for the
 * Colour Menu window. A negative value is returned if we fail.
 */

int
docolmw()
{
	Register	int	fd;		/* file descriptor for Colour Menu window */
	Register	char	*mntname;	/* file where window handler is mounted */
	Register	int	i;		/* counter */
	struct		termio	td;		/* used to set up tty mode */
	char			*getenv();
	static	struct	icondat	id = {		/* used to set up icons */
		0,
		0,
		CVIRXSZ,
		CVIRYSZ,
		"A",
		0,
		0,
		VOID
	};
	static	struct	windat	cwin = {	/* used to open window */
		CVIRXORG,
		CVIRYORG,
		CVIRXSZ,
		CVIRYSZ,
		0,
		0,
		CVIRXSZ,
		CVIRYSZ,
		NOTDEF,
		NOTDEF,
		NOTDEF,
		NOTDEF,
		0,
		SLBORDER,
		0,
		0,
		W_SBMAP,
		T_VG100,
		0,
		0,
		0,
		0,
		0
	};

	/*
	 * Find the file where the window handler is mounted.
	 */
	if ((mntname = getenv("WINMNT")) == NULL) {
		mntname = DFLTMNT;
	}

	/*
	 * Open the Colour Menu window.
	 */
	if ((fd = open(mntname, 2)) >= 0) {

		/*
		 * Set up the tty driver in an appropriate way.
		 */
		td.c_iflag = IGNBRK;
		td.c_oflag = 0;
		td.c_lflag = 0;
		td.c_cflag = HUPCL | CS8;
		td.c_line = 0;
		for (i = 0 ; i < NCC ; i++) {
			td.c_cc[i] = '\0';
		}
		ioctl(fd, TCSETA, &td);

		/*
		 * Create the window.
		 */
		cwin.wd_bbcol = Bcol;
		cwin.wd_bfcol = Fcol;
		cwin.wd_wbcol = Bcol;
		cwin.wd_wfcol = Fcol;
		if (WINCREAT(fd, &cwin) != 0) {
			goto error;	/* failed to create window */
		}

		/*
		 * Display graphics in the window.
		 */
		cwingrph(fd);

		/*
		 * Set up the whole window as an icon.
		 */
		id.id_seq[0] = CWINCOD;
		id.id_flags = I_BEGIN | I_RQST | I_LZERO;
		if (WINICON(fd, &id) != 0) {
			goto error;	/* failed to set up icon */
		}

		/*
		 * Set up so we can remove the window if we does not point to
		 * it any longer.
		 */
		id.id_seq[0] = CWLVCOD;
		id.id_flags = I_LEAVE | I_SETCK;
		if (WINICON(fd, &id) != 0) {
			goto error;	/* failed to set up icon */
		}
	}

	return(fd);

error:			/* come here if error */
	close(fd);
	return(-1);
}	/* end of docolmw() */



/*
 * Take care of input from an icon.
 */

iconinp(c)
Register int	c;	/* input from the icon */
{
	if (c == PRCOLCOD) {

		/*
		 * Change colour for primitives.
		 */
		if ((c = docolmw()) >= 0) {
			waitcol(c);
		}
	}
	else if (c >= SPICTCOD && c < SPICTCOD + SPICTCNT) {
		if (c - SPICTCOD < Pictcnt) {

			/*
			 * It is a Picture Menu icon and the subpicture exist.
			 */
			Pictprim = c;
			c -= SPICTCOD;
			if ((Pictcho = c + Pictpos) >= Pictcnt) {
				Pictcho -= Pictcnt;
			}
			markicon(XCPICT + c * XDPICT, YCPICT, XSUBPSZ, YSUBPSZ);
		}
	}
	else if (c >= PRIMCOD && c < PRIMCOD + PRIMCNT) {

		/*
		 * It is a Primitive Menu icon.
		 */
		Pictprim = c;
		markicon(XCPRIM, YCPRIM + (c - PRIMCOD) * YDPRIM, XPRIMSZ, YPRIMSZ);
	}
	else if (c >= PMSBCOD && c < PMSBCOD + PMSBCNT) {

		/*
		 * Scroll the Picture Menu.
		 */
		scrpict(c);
	}

	return;
}	/* end of iconinp() */



/*
 * A fatal error occured when a request to the window handler was made.
 * Display an error message, sleep for a while, and then exit.
 */

winpanic(s)
char	*s;
{
	errdisp("\033:J");
	fnerror(Progname, s);
	sleep(5);

	exit(1);
}	/* end of winpanic() */
