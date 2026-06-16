/* display.c */

/*
 * This file contains routines used to display the contents of the work area
 * in a separate window.
 */

/* 1986-11-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	display()
 *	openwin()
 *	sizewin()
 *	dsp1symb()
 */

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<stdio.h>
#include	<signal.h>
#include	<errno.h>
#include	<mmr.h>
#include	<dwinc.h>
#include	<vg100io.h>
#include	"fonted_defs.h"
#include	"fonted_type.h"
#include	"fonted_glbl.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Display the contents of the work area in a display window.
 */

display()
{
	Register	int	i;	/* loop index and counter */
	Register	int	fd;	/* file descriptor */
	Register	int	x;	/* x coordinate */
	Register	int	y;	/* y coordinate */
	int			xsz;	/* width of display window */
	int			ysz;	/* height of display window */
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	*pidp;	/* pointer into PID table */
	extern		int	errno;
	WINDOW			*wastream();

	glblp = &Glbl;

	/*
	 * Wait for all dead display processes.
	 */
	i = MAXPIDS;
	pidp = &Pid[0];
	do {
		if (*pidp > 0) {
			if (kill(*pidp, 0) < 0) {
				while (wait((int *)NULL) < 0 && errno == EINTR)
					;
				*pidp = 0;
			}
		}
		pidp++;
	} while (--i > 0);

	/*
	 * Find a free entry in the PID table.
	 */
	i = MAXPIDS;
	pidp = &Pid[0];
	while (*pidp > 0 && i > 0) {
		pidp++;
		i--;
	}
	if (i <= 0) {
		return;
	}
	if ((*pidp = fork()) != 0) {
		return;
	}

	/*
	 * Make sure that we will die if we receive the terminate signal.
	 */
	signal(SIGTERM, SIG_DFL);

	/*
	 * Open the display window.
	 */
	setpgrp();
	if ((fd = openwin(&xsz, &ysz)) < 0) {
		exit(1);	/* we failed */
	}

	/*
	 * Close all the other channels.
	 */
	for (i = 0 ; i < _NFILE ; i++) {
		if (i != fd) {
			close(i);
		}
	}

	/*
	 * Assign a window stream.
	 */
	glblp->woutstream = wastream(fd, &Outbuf[0], OUTBSZ);

	/*
	 * Execute on a lower priority.
	 */
	nice(NICEVAL);

	/*
	 * Display all the symbols in the current code range.
	 */
	x = 0;
	y = ysz - glblp->yredsz;
	wcolor(glblp->woutstream, glblp->wfcol);
	for (i = glblp->mincode ; i <= glblp->maxcode ; i++) {
		dsp1symb((struct syminfo *)m_find(MR_SYMB, i), x, y);
		x += glblp->xredsz;
		if (x >= xsz) {
			x = 0;
			y -= glblp->yredsz;
		}
	}
	wflush(glblp->woutstream);

	/*
	 * Wait until we receive a signal and then exit.
	 */
	pause();
	exit(0);
}	/* end of display() */



/*
 * Open the font display window. The window file descriptor is returned.
 */

int
openwin(xszp, yszp)
int	*xszp;		/* where to put display window width */
int	*yszp;		/* where to put display window height */
{
	Register int	x;	/* lower left corner of display window - x */
	Register int	y;	/* lower left corner of display window - y */
	Register int	xsz;	/* width of display window virtual screen */
	Register int	ysz;	/* height of display window virtual screen */
	Register int	wxsz;	/* width of display window */
	Register int	wysz;	/* height of display window */
	struct	 windat	fwd;	/* data for father window */
	struct	 windat	dwd;	/* data for display window */

	/*
	 * Get the appropriate size of the display window.
	 */
	sizewin(xszp, yszp);
	xsz = *xszp;
	ysz = *yszp;

	/*
	 * Get the status for the father window.
	 */
	if (winstat(STDIN, &fwd) < 0) {
		return(-1);
	}

	/*
	 * Compute data for the display window.
	 */
	x = fwd.wd_vxorg + fwd.wd_wxorg + fwd.wd_wxsz / 2;
	y = fwd.wd_vyorg + fwd.wd_wyorg + fwd.wd_wysz / 2;
	x -= xsz / 2;
	y -= ysz / 2;
	if (x < DLBWIDTH) {
		x = DLBWIDTH;
	}
	if (y < DLBWIDTH) {
		y = DLBWIDTH;
	}
	wxsz = xsz;
	if (x + wxsz + DLBWIDTH > WSCREEN) {
		x = WSCREEN - wxsz - DLBWIDTH;
		if (x < DLBWIDTH) {
			wxsz -= DLBWIDTH - x;
			x = DLBWIDTH;
			if (wxsz + 2 * DLBWIDTH > WSCREEN) {
				wxsz = WSCREEN - 2 * DLBWIDTH;
			}
		}
	}
	wysz = ysz;
	if (y + wysz + DLBWIDTH > HSCREEN) {
		y = HSCREEN - wysz - DLBWIDTH;
		if (y < DLBWIDTH) {
			wysz -= DLBWIDTH - y;
			if (wysz + 2 * DLBWIDTH > HSCREEN) {
				wysz = HSCREEN - 2 * DLBWIDTH;
			}
		}
	}

	/*
	 * Now we are ready to fill the window create structure.
	 */
	dwd.wd_vxorg = x;
	dwd.wd_vyorg = y;
	dwd.wd_vxsz = xsz;
	dwd.wd_vysz = ysz;
	dwd.wd_wxorg = 0;
	dwd.wd_wyorg = 0;
	dwd.wd_wxsz = wxsz;
	dwd.wd_wysz = wysz;
	if (ysz != wysz) {
		dwd.wd_wyorg = ysz - wysz;
		dwd.wd_vyorg -= dwd.wd_wyorg;
	}
	dwd.wd_bbcol = fwd.wd_bbcol;
	dwd.wd_bfcol = fwd.wd_bfcol;
	dwd.wd_wbcol = fwd.wd_wbcol;
	dwd.wd_wfcol = fwd.wd_wfcol;
	dwd.wd_imsk = dwd.wd_wbcol ^ dwd.wd_wfcol;
	dwd.wd_symb = 0;
	dwd.wd_bord = SSDSBORD;
	dwd.wd_box = BX_CLOS | BX_MOVE;
	if (xsz != wxsz || ysz != wysz) {
		dwd.wd_bord = SDDDBORD;
		dwd.wd_box = BX_CLOS | BX_MOVE | BX_SIZE | BX_HSCR | BX_VSCR;
	}
	dwd.wd_flags = W_IKYBRD;
	if (fwd.wd_flags & W_SBMAP) {
		dwd.wd_flags |= W_SBMAP;
	}
	dwd.wd_ttyp = T_VG100;
	dwd.wd_clsig = SIGTERM;
	dwd.wd_chsig = 0;
	dwd.wd_tsig = 0;
	dwd.wd_ntsig = 0;

	/*
	 * Now we are ready to open and create the window.
	 */
	return(wopen(Glbl.mntname, &dwd));
}	/* end of openwin() */



/*
 * This function computes an appropriate size for a font display window.
 */

sizewin(xszp, yszp)
int	*xszp;		/* where to put window width */
int	*yszp;		/* where to put window height */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	cnt;	/* number of symbols to display */
	Register	int	cols;	/* number of symbol columns */
	Register	int	rows;	/* number of symbol rows */
	Register	int	xsz;	/* pixel width */
	Register	int	ysz;	/* pixel height */

	glblp = &Glbl;
	cnt = glblp->maxcode - glblp->mincode + 1;
	xsz = cnt * glblp->xredsz;
	ysz = glblp->yredsz;
	cols = cnt;
	rows = 1;
	do {
		*xszp = xsz;
		*yszp = ysz;
		cols = cnt + rows;
		rows++;
		cols /= rows;
	} while ((xsz = cols * glblp->xredsz) >= (ysz = rows * glblp->yredsz));

	return;
}	/* end of sizewin() */



/*
 * This function displays one symbol from the work area in the display window.
 */

dsp1symb(sip, x, y)
Register struct	syminfo	*sip;	/* pointer to symbol info for symbol to display */
Register	int	x;	/* lower left corner of symbol - x */
Register	int	y;	/* lower left corner of symbol - y */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	WINDOW	*wp;	/* window output stream pointer */
	Register	int	x1;	/* x symbol coordinate */
	Register	int	y1;	/* y symbol coordinate */
	Register	int	y2;	/* y symbol coordinate */

	if (sip != NULL) {
		glblp = &Glbl;
		wp = glblp->woutstream;
		for (x1 = 0 ; x1 < glblp->xredsz ; x1++) {
			for (y1 = 0 ; y1 < glblp->yredsz ; y1++) {
				if (bittst(sip, x1, y1) != 0) {
					for (y2 = y1 + 1 ; y2 < glblp->yredsz ; y2++) {
						if (bittst(sip, x1, y2) == 0) {
							break;
						}
					}
					if (y2 <= y1 + 2) {
						wpoint(wp, x + x1, y + y1, 0);
						if (y2 > y1 + 1) {
							wpoint(wp, x + x1, y + y1 + 1, 0);
						}
					}
					else {
						wmove(wp, x + x1, y + y1);
						wline(wp, x + x1, y + y2 - 1);
					}
					y1 = y2;
				}
			}
		}
	}

	return;
}	/* end of dsp1symb() */
