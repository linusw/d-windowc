/* fonted.c */

/*
 * This file contains the source code for the D-WindowC font editor program.
 */

/* 1986-10-28, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	main()
 *	errout()
 *	dsperr()
 *	exit()
 *	terminate()
 *	hangup()
 *	u_sbrk()
 *	mousep()
 *	fixicons()
 *	drawmenu()
 *	drawrast()
 *	ignored()
 *	memerr()
 *	dspmsg()
 *	dspparam()
 *	cleanup()
 *	cpmem()
 *	diablogo()
 */

#define MAIN /* */

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<signal.h>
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
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	Register	int	c;		/* read character */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	int	(*funcp)();	/* function to be repeated */
	Register	int	*pidp;		/* used when killing display processes */
	long			ma;		/* size of allocated memory */
	long			mf;		/* size of free memory list */
	struct		windat	wd;
	char			*ttyname();
	WINDOW			*wastream();
	int			symzoom();
	int			cwrotate();
	int			ccwrotate();
	int			symleft();
	int			symright();
	int			symdown();
	int			symup();
	int			leftdown();
	int			leftup();
	int			rightdown();
	int			rightup();

	glblp = &Glbl;
	if ((glblp->fedname = *argv) == NULL) {
		glblp->fedname = FEDNAME;
	}

	if (wintest(STDIN) < 0 || (glblp->mntname = ttyname(STDIN)) == NULL ||
	    winstat(STDIN, &wd) < 0) {
		errout("not a window\n");
	}

	/*
	 * Initialize the MMR.
	 */
	if (m_init(MR_COUNT) != 0) {
		errout("memory allocation error\n");
	}

	/*
	 * Catch the terminate signal.
	 */
	terminate();
	glblp->termsig = NO;

	/*
	 * Catch the hang up signal.
	 */
	hangup();
	glblp->hupsig = NO;

	/*
	 * Set up the window to "very raw" mode.
	 */
	ioctl(STDIN, TCGETA, &glblp->ttysav);
	glblp->ttyflg = YES;
	ioctl(STDIN, TCSETA, &glblp->ttyset);

	/*
	 * Assign window streams to the standard input and output.
	 */
	glblp->winstream = wastream(STDIN, (char *)NULL, 0);
	glblp->woutstream = wastream(STDOUT, &Outbuf[0], OUTBSZ);

	/*
	 * Save the size of the virtual screen and the window colours.
	 */
	glblp->wwidth = wd.wd_vxsz;
	glblp->wheight = wd.wd_vysz;
	glblp->wbcol = wd.wd_wbcol;
	glblp->wfcol = wd.wd_wfcol;

	/*
	 * Get the font size.
	 */
	if (wrd2fsz(glblp->winstream, glblp->woutstream, &glblp->xfontsz, &glblp->yfontsz) != 0) {
		errout("failed to read font size\n");
	}

	/*
	 * Compute the maximal size in units of pixels of the font edit raster
	 * area and the menu areas.
	 */
	glblp->lowmenu = wd.wd_vysz - FREEROWS * glblp->yfontsz;
	glblp->mwidth = wd.wd_vxsz - MARG - 1 - MARG - MENUWIDTH;
	glblp->mwidth -= glblp->mwidth / RASTWIDTH + 4;
	glblp->mheight = glblp->lowmenu - MARG - 1 - MARG;
	glblp->leftmenu = wd.wd_vxsz - MENUWIDTH;

	/*
	 * Check that the size of the virtual screen is big enough.
	 */
	if (glblp->mwidth < RASTWIDTH || glblp->lowmenu < MENUHEIGHT) {
		errout("window too small\n");
	}

	/*
	 * Compute the maximal size of the font edit raster.
	 */
	glblp->xredsz = glblp->mxsz = glblp->mwidth / RASTWIDTH;
	glblp->yredsz = glblp->mysz = glblp->mheight / RASTWIDTH;

	glblp->xzoom = glblp->yzoom = 1;
	glblp->baseline = 0;
	glblp->mincode = ' ';
	glblp->maxcode = '~';
	glblp->editcode = ' ';
	glblp->nxtedit = ' ' + 1;
	glblp->nxtins = ' ';
	glblp->nxtrtow = EDITSYM;

	/*
	 * Set up a private mouse pointer.
	 */
	mousep();

	/*
	 * Draw the menu area.
	 */
	wputstr(glblp->woutstream, "\033[?25l");
	wscbgfg(glblp->woutstream, glblp->wbcol, glblp->wfcol);
	drawmenu();

	/*
	 * Draw the font edit raster.
	 */
	drawrast();

	/*
	 * Set up all the icons.
	 */
	fixicons();

	/*
	 * The main loop.
	 */
	wputstr(glblp->woutstream, "\033:8M");
	wflush(glblp->woutstream);
	do {
		if (glblp->hupsig != NO) {
			if (glblp->wamod != NO) {
				savfont();
			}
			break;
		}
		m_stat(&ma, &mf);
		if (2 * mf > ma) {
			m_compress();
		}
		if (glblp->termsig != NO) {
			c = QUIT;
			glblp->termsig = NO;
		}
		else if ((c = wgetc(glblp->winstream)) == WEOF) {
			if (glblp->termsig != NO) {
				c = QUIT;
				glblp->termsig = NO;
			}
			else {
				glblp->hupsig = YES;
				continue;
			}
		}
		if (VALIDCMD(c)) {
			if (c != QUIT) {
				glblp->getquit = NO;
			}
			if (glblp->qflag != NO || glblp->mflag != NO) {
				cleanup();
			}
		}

		/*
		 * Check if repeat is chosen and if so check if it is a
		 * command that can be repeated.
		 */
		funcp = NULL;
		if (glblp->lastcmd == REPEAT && glblp->repflag != NO) {

			switch (c) {

			case ZOOM:
				if (glblp->xzoom > 1 || glblp->yzoom > 1) {
					funcp = symzoom;
				}
				break;

			case CWROT:
				funcp = cwrotate;
				break;

			case CCWROT:
				funcp = ccwrotate;
				break;

			case MVLEFT:
				funcp = symleft;
				break;

			case MVRIGHT:
				funcp = symright;
				break;

			case MVDOWN:
				funcp = symdown;
				break;

			case MVUP:
				funcp = symup;
				break;

			case MVLD:
				funcp = leftdown;
				break;

			case MVLU:
				funcp = leftup;
				break;

			case MVRD:
				funcp = rightdown;
				break;

			case MVRU:
				funcp = rightup;
				break;
			}
		}

		if (funcp != NULL) {

			/*
			 * Repeat the command for all symbols in the currently
			 * chosen range.
			 */
			reprange(funcp);
			repeat();		/* turn off repeat */
		}
		else {
			if (VALIDCMD(c) && c != REPEAT && glblp->repflag != NO) {
				repeat();	/* turn off repeat */
			}

			switch (c) {

			case ESC:	/* it may be a mouse report */
				eschand();
				break;

			case LOADREF:	/* load font file into reference area */
				loadref();
				break;

			case SAVFONT:	/* save font to file */
				savfont();
				break;

			case REFTOWRK:	/* copy reference area to work area */
				if (glblp->wamod != NO && glblp->lastcmd != REFTOWRK) {
					dspmsg(NO, "Press once again to overwrite work area",
					       (char *)NULL);
				}
				else {
					reftowrk();
				}
				break;

			case RCTOWRK:	/* copy 1 symbol from reference to work area */
				rctowrk();
				break;

			case WRKTOED:	/* move from work area to edit area */
				if (glblp->eamod != NO && glblp->lastcmd != WRKTOED) {
					dspmsg(NO, "Press once again to overwrite edit area",
					       (char *)NULL);
				}
				else {
					editnxt();
				}
				break;

			case EDTOWRK:	/* move from edit area to work area */
				insedit();
				break;

			case ZOOM:	/* zoom (enlarge) character */
				symzoom();
				break;

			case CWROT:	/* rotate 90 degrees clockwise */
				cwrotate();
				break;

			case CCWROT:	/* rotate 90 degrees counter-clockwise */
				ccwrotate();
				break;

			case MVLEFT:	/* move symbol to the left */
				symleft();
				break;

			case MVRIGHT:	/* move symbol to the right */
				symright();
				break;

			case MVDOWN:	/* move symbol down */
				symdown();
				break;

			case MVUP:	/* move symbol up */
				symup();
				break;

			case MVLD:	/* move symbol left/down */
				leftdown();
				break;

			case MVLU:	/* move symbol left/up */
				leftup();
				break;

			case MVRD:	/* move symbol right/down */
				rightdown();
				break;

			case MVRU:	/* move symbol right/up */
				rightup();
				break;

			case SETZOOM:	/* set zoom factors */
				setzoom();
				break;

			case CRANGE:	/* get symbol font code range */
				crange();
				break;

			case MATRIXSZ:	/* get matrix size */
				matrixsz();
				break;

			case BASELINE:	/* get baseline */
				baseline();
				break;

			case ETOWCOD:	/* set next edit-to-work area code */
				etowcod();
				break;

			case WTOECOD:	/* set next work-to-edit area code */
				wtoecod();
				break;

			case RTOWCOD:	/* set next reference-to-work area code */
				rtowcod();
				break;

			case DISPLAY:	/* display all symbols in the work area */
				display();
				break;

			case REPEAT:	/* repeat the next command for all symbols in range */
				repeat();
				break;

			case QUIT:	/* quit */
				if (glblp->getquit == NO && (glblp->wamod != NO || glblp->eamod != NO)) {
					dspmsg(NO, "Press once again to quit", (char *)NULL);
					glblp->getquit = YES;
					c = NOTCMD;
				}
				break;
			}
		}
		if (VALIDCMD(c)) {
			glblp->lastcmd = c;	/* save last command */
		}
	} while (c != QUIT);

	/*
	 * Try to kill all the running display processes.
	 */
	c = MAXPIDS;
	pidp = &Pid[0];
	do {
		if (*pidp > 0) {
			kill(*pidp, SIGTERM);
		}
		pidp++;
	} while (--c != 0);
	winrmic(STDIN);
	wputstr(glblp->woutstream, "\033:M\033:J\033[?25h");
	wflush(glblp->woutstream);
	wempty(glblp->winstream);
	ioctl(STDIN, TCSETA, &glblp->ttysav);

	exit(0);
}	/* end of main() */



/*
 * Display the name of the font editor followed by an error message and then
 * exit with false status.
 */

errout(s)
char	*s;	/* error message */
{
	winrmic(STDIN);
	if (Glbl.ttyflg != NO) {
		ioctl(STDIN, TCSETA, &Glbl.ttysav);
	}
	write(STDOUT, "\n\033[?25h", 7);
	dsperr(Glbl.fedname);
	dsperr(": ");
	dsperr(s);

	exit(1);
}	/* end of errout() */



/*
 * Write an error message to the standard error output.
 */

dsperr(s)
char	*s;	/* error message to write */
{
	write(STDERR, s, strlen(s));

	return;
}	/* end of dsperr() */



/*
 * Avoid a lot of unnecessary code being loaded from the C library.
 */

exit(stat)
int	stat;		/* exit status */
{
	_exit(stat);
}	/* end of exit() */



/*
 * This function is used to catch the terminate signal and set a flag when it
 * happens.
 */

terminate()
{
	signal(SIGTERM, terminate);
	Glbl.termsig = YES;

	return;
}	/* end of terminate() */



/*
 * This function is used to catch the hangup signal and set a flag when it
 * happens.
 */

hangup()
{
	signal(SIGHUP, hangup);
	Glbl.hupsig = YES;

	return;
}	/* end of hangup() */



/*
 * This function is used by the MMR to allocate or release memory.
 */

char *
u_sbrk(size)
long	size;	/* number of bytes to allocate */
{
	char	*p;	/* pointer */
	char	*sbrk();

	if ((int)(p = sbrk((int)size)) == -1) {
		return((char *)NULL);
	}

	return(p);
}	/* end of u_sbrk() */



/*
 * This function sets up a private mouse pointer for the font editor window.
 */

mousep()
{
	static	struct	mousdat	mp = {	/* data for the mouse pointer */
		19, 19,
		9, 9,
		{		/* md_bg[] */
			0x00000, 0x20002, 0x10004, 0x08008, 0x04010,
			0x02020, 0x01040, 0x00880, 0x00500, 0x00200,
			0x00500, 0x00880, 0x01040, 0x02020, 0x04010,
			0x08008, 0x10004, 0x20002, 0x00000
		},
		{		/* md_fg[] */
			0x60003, 0x50005, 0x2800a, 0x14014, 0x0a028,
			0x05050, 0x028a0, 0x01540, 0x00a80, 0x00500,
			0x00a80, 0x01540, 0x028a0, 0x05050, 0x0a028,
			0x14014, 0x2800a, 0x50005, 0x60003
		},
		0,		/* md_bcol */
		0		/* md_fcol */
	};

	mp.md_bcol = Glbl.wbcol;
	mp.md_fcol = Glbl.wfcol;
	winmpnt(STDIN, &mp);

	return;
}	/* end of mousep() */



/*
 * This function sets up all the icons used by the font editor.
 */

fixicons()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	iconlst	*ilp;	/* pointer to data for icons */
	struct		icondat	id;	/* used to set up icons */

	glblp = &Glbl;
	ilp = &Icons[0];
	while (ilp->il_code != 0) {

		switch (ilp->il_pflg) {

		case PLDMENU:
			id.id_xorg = glblp->leftmenu + ilp->il_org.p_x;
			id.id_yorg = ilp->il_org.p_y;
			id.id_xsz = ilp->il_size.s_x;
			id.id_ysz = ilp->il_size.s_y;
			break;

		case TRUPARA:
			id.id_xorg = glblp->xparpos + (ilp->il_org.p_x - PARTXTLEN) * glblp->xfontsz;
			id.id_yorg = glblp->lowmenu - (YPARAM + ilp->il_org.p_y) * glblp->yfontsz;
			id.id_xsz = ilp->il_size.s_x * glblp->xfontsz;
			id.id_ysz = ilp->il_size.s_y * glblp->yfontsz;
			break;

		case PLDPICT:
			id.id_xorg = glblp->xpict + ilp->il_org.p_x;
			id.id_yorg = glblp->ypict + ilp->il_org.p_y;
			id.id_xsz = ilp->il_size.s_x;
			id.id_ysz = ilp->il_size.s_y;
			break;

		case DSPPOS:
			id.id_xorg = glblp->xdspicon;
			id.id_yorg = glblp->ydspicon;
			id.id_xsz = glblp->xdspicsz;
			id.id_ysz = glblp->yfontsz + 2;
			break;

		case REPPOS:
			id.id_xorg = glblp->xrepicon;
			id.id_yorg = glblp->yrepicon;
			id.id_xsz = glblp->xrepicsz;
			id.id_ysz = glblp->yfontsz + 2;
			break;
		}

		id.id_seq[0] = ilp->il_code;
		id.id_seq[1] = '\0';
		id.id_imsk = 0;
		id.id_flags = ilp->il_flags;
		if (winicon(STDIN, &id) < 0) {
			errout("failed to set up icon\n");
		}
		ilp++;
	}

	return;
}	/* end of fixicons() */



/*
 * Draw the graphics in the menu area.
 */

drawmenu()
{
	Register	WINDOW	*wp;		/* pointer to window output stream */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	short	*gp;		/* pointer to graphic coordinates */
	Register	int	tmp1;		/* various uses */
	Register	int	tmp2;		/* various uses */
	static		short	pict[] = {	/* graphics for the picture */
		10, 5,
		10, 95,
		45, 95,
		45, 85 + THINARRW,
		70 - ARRWMARG - SARRW, 85 + THINARRW,
		70 - ARRWMARG - SARRW, 85 + SARRW,
		70 - ARRWMARG, 85,
		70 - ARRWMARG - SARRW, 85 - SARRW,
		70 - ARRWMARG - SARRW, 85 - THINARRW,
		45, 85 - THINARRW,
		45, 5,
		10, 5,
		0,
		10, 75,
		45, 75,
		0,

		70, 5,
		70, 15 - THINARRW,
		45 + ARRWMARG + SARRW, 15 - THINARRW,
		45 + ARRWMARG + SARRW, 15 - SARRW,
		45 + ARRWMARG, 15,
		45 + ARRWMARG + SARRW, 15 + SARRW,
		45 + ARRWMARG + SARRW, 15 + THINARRW,
		70, 15 + THINARRW,
		70, 95,
		105, 95,
		105, 86 + THICKARRW,
		190 - ARRWMARG - BARRW, 86 + THICKARRW,
		190 - ARRWMARG - BARRW, 86 + BARRW,
		190 - ARRWMARG, 86,
		190 - ARRWMARG - BARRW, 86 - BARRW,
		190 - ARRWMARG - BARRW, 86 - THICKARRW,
		105, 86 - THICKARRW,
		105, 5,
		70, 5,
		0,
		70, 25,
		105, 25,
		0,

		130, 5,
		130, 15 - THINARRW,
		105 + ARRWMARG + SARRW, 15 - THINARRW,
		105 + ARRWMARG + SARRW, 15 - SARRW,
		105 + ARRWMARG, 15,
		105 + ARRWMARG + SARRW, 15 + SARRW,
		105 + ARRWMARG + SARRW, 15 + THINARRW,
		130, 15 + THINARRW,
		130, 52 - THICKARRW,
		105 + ARRWMARG + BARRW, 52 - THICKARRW,
		105 + ARRWMARG + BARRW, 52 - BARRW,
		105 + ARRWMARG, 52,
		105 + ARRWMARG + BARRW, 52 + BARRW,
		105 + ARRWMARG + BARRW, 52 + THICKARRW,
		130, 52 + THICKARRW,
		130, 75,
		165, 75,
		165, 5,
		130, 5,
		0,
		130, 25,
		165, 25,
		0,

		190, 5,
		190, 52 - THICKARRW,
		165 + ARRWMARG + BARRW, 52 - THICKARRW,
		165 + ARRWMARG + BARRW, 52 - BARRW,
		165 + ARRWMARG, 52,
		165 + ARRWMARG + BARRW, 52 + BARRW,
		165 + ARRWMARG + BARRW, 52 + THICKARRW,
		190, 52 + THICKARRW,
		190, 95,
		210, 95,
		210, 5,
		190, 5,
		0,

		0		/* end of list */
	};
	static		short	cpos[] = {	/* single characters and their position */
		27, 62, 'E',
		27, 47, 'D',
		27, 32, 'I',
		27, 17, 'T',

		87, 82, 'W',
		87, 67, 'O',
		87, 52, 'R',
		87, 37, 'K',

		147, 65, 'R',
		147, 50, 'E',
		147, 35, 'F',

		200, 72, 'D',
		200, 57, 'I',
		200, 42, 'S',
		200, 27, 'K',

		0		/* end of list */
	};
	static		short	mvic[] = {	/* move icon arrows */

		/*
		 * The left/down arrow.
		 */
		MVMARG + 1, MVMARG + 4 + 1,
		MVMARG + 1, MVMARG + 1,
		MVMARG + 4 + 1, MVMARG + 1,
		0,
		MVMARG + 1, MVMARG + 1,
		XMVICSZ + 1 - MVMARG - 1, YMVICSZ + 1 - MVMARG - 1,
		0,

		/*
		 * The down arrow.
		 */
		XMVICSZ + 1 + XMVICSZ / 2 + 1 - 3, MVMARG + 3,
		XMVICSZ + 1 + XMVICSZ / 2 + 1, MVMARG,
		XMVICSZ + 1 + XMVICSZ / 2 + 1 + 3, MVMARG + 3,
		0,
		XMVICSZ + 1 + XMVICSZ / 2 + 1, MVMARG,
		XMVICSZ + 1 + XMVICSZ / 2 + 1, YMVICSZ + 1 - MVMARG,
		0,

		/*
		 * The right/down arrow.
		 */
		3 * (XMVICSZ + 1) - MVMARG - 4 - 1, MVMARG + 1,
		3 * (XMVICSZ + 1) - MVMARG - 1, MVMARG + 1,
		3 * (XMVICSZ + 1) - MVMARG - 1, MVMARG + 4 + 1,
		0,
		3 * (XMVICSZ + 1) - MVMARG - 1, MVMARG + 1,
		2 * (XMVICSZ + 1) + MVMARG + 1, 1 + YMVICSZ - MVMARG - 1,
		0,

		/*
		 * The left arrow.
		 */
		MVMARG + 3, YMVICSZ + 1 + YMVICSZ / 2 + 1 - 3,
		MVMARG, YMVICSZ + 1 + YMVICSZ / 2 + 1,
		MVMARG + 3, YMVICSZ + 1 + YMVICSZ / 2 + 1 + 3,
		0,
		MVMARG, YMVICSZ + 1 + YMVICSZ / 2 + 1,
		XMVICSZ + 1 - MVMARG, YMVICSZ + 1 + YMVICSZ / 2 + 1,
		0,

		/*
		 * The right arrow.
		 */
		3 * (XMVICSZ + 1) - MVMARG - 3, YMVICSZ + 1 + YMVICSZ / 2 + 1 + 3,
		3 * (XMVICSZ + 1) - MVMARG, YMVICSZ + 1 + YMVICSZ / 2 + 1,
		3 * (XMVICSZ + 1) - MVMARG - 3, YMVICSZ + 1 + YMVICSZ / 2 + 1 - 3,
		0,
		3 * (XMVICSZ + 1) - MVMARG, YMVICSZ + 1 + YMVICSZ / 2 + 1,
		2 * (XMVICSZ + 1) + MVMARG, YMVICSZ + 1 + YMVICSZ / 2 + 1,
		0,

		/*
		 * The left/up arrow.
		 */
		MVMARG + 1, 3 * (YMVICSZ + 1) - MVMARG - 4 - 1,
		MVMARG + 1, 3 * (YMVICSZ + 1) - MVMARG - 1,
		MVMARG + 4 + 1, 3 * (YMVICSZ + 1) - MVMARG - 1,
		0,
		MVMARG + 1, 3 * (YMVICSZ + 1) - MVMARG - 1,
		1 + XMVICSZ - MVMARG - 1, 2 * (YMVICSZ + 1) + MVMARG + 1,
		0,

		/*
		 * The up arrow.
		 */
		XMVICSZ + 1 + XMVICSZ / 2 + 1 + 3, 3 * (YMVICSZ + 1) - MVMARG - 3,
		XMVICSZ + 1 + XMVICSZ / 2 + 1, 3 * (YMVICSZ + 1) - MVMARG,
		XMVICSZ + 1 + XMVICSZ / 2 + 1 - 3, 3 * (YMVICSZ + 1) - MVMARG - 3,
		0,
		XMVICSZ + 1 + XMVICSZ / 2 + 1, 3 * (YMVICSZ + 1) - MVMARG,
		XMVICSZ + 1 + XMVICSZ / 2 + 1, 2 * (YMVICSZ + 1) + MVMARG,
		0,

		/*
		 * The right/up arrow.
		 */
		3 * (XMVICSZ + 1) - MVMARG - 4 - 1, 3 * (YMVICSZ + 1) - MVMARG - 1,
		3 * (XMVICSZ + 1) - MVMARG - 1, 3 * (YMVICSZ + 1) - MVMARG - 1,
		3 * (XMVICSZ + 1) - MVMARG - 1, 3 * (YMVICSZ + 1) - MVMARG - 4 - 1,
		0,
		3 * (XMVICSZ + 1) - MVMARG - 1, 3 * (YMVICSZ + 1) - MVMARG - 1,
		2 * (XMVICSZ + 1) + MVMARG + 1, 2 * (YMVICSZ + 1) + MVMARG + 1,
		0,

		0		/* end of list */
	};
	static		short	rzic[] = {	/* lines in the rotate/zoom menu */

		/*
		 * The counter-clockwise arrow.
		 */
		(XRZICSZ + 1) - RZMARG, RZMARG,
		(XRZICSZ + 1) - RZMARG, (YRZICSZ + 1) - RZMARG - 2,
		RZMARG, (YRZICSZ + 1) - RZMARG - 2,
		0,
		RZMARG + 3, (YRZICSZ + 1) - RZMARG - 2 + 3,
		RZMARG, (YRZICSZ + 1) - RZMARG - 2,
		RZMARG + 3, (YRZICSZ + 1) - RZMARG - 2 - 3,
		0,

		/*
		 * The clockwise arrow.
		 */
		(XRZICSZ + 1) + RZMARG, RZMARG,
		(XRZICSZ + 1) + RZMARG, (YRZICSZ + 1) - RZMARG - 2,
		2 * (XRZICSZ + 1) - RZMARG, (YRZICSZ + 1) - RZMARG - 2,
		0,
		2 * (XRZICSZ + 1) - RZMARG - 3, (YRZICSZ + 1) - RZMARG - 2 + 3,
		2 * (XRZICSZ + 1) - RZMARG, (YRZICSZ + 1) - RZMARG - 2,
		2 * (XRZICSZ + 1) - RZMARG - 3, (YRZICSZ + 1) - RZMARG - 2 - 3,
		0,

		/*
		 * The zoom arrows.
		 */
		2 * (XRZICSZ + 1) + RZMARG - 1, RZMARG - 1,
		3 * (XRZICSZ + 1) - RZMARG + 1, (YRZICSZ + 1) - RZMARG + 1,
		0,
		3 * (XRZICSZ + 1) - RZMARG + 1, RZMARG - 1,
		2 * (XRZICSZ + 1) + RZMARG - 1, (YRZICSZ + 1) - RZMARG + 1,
		0,
		2 * (XRZICSZ + 1) + RZMARG - 1, RZMARG - 1 + 3,
		2 * (XRZICSZ + 1) + RZMARG - 1, RZMARG - 1,
		2 * (XRZICSZ + 1) + RZMARG - 1 + 3, RZMARG - 1,
		0,
		3 * (XRZICSZ + 1) - RZMARG + 1 - 3, (YRZICSZ + 1) - RZMARG + 1,
		3 * (XRZICSZ + 1) - RZMARG + 1, (YRZICSZ + 1) - RZMARG + 1,
		3 * (XRZICSZ + 1) - RZMARG + 1, (YRZICSZ + 1) - RZMARG + 1 - 3,
		0,
		3 * (XRZICSZ + 1) - RZMARG + 1 - 3, RZMARG - 1,
		3 * (XRZICSZ + 1) - RZMARG + 1, RZMARG - 1,
		3 * (XRZICSZ + 1) - RZMARG + 1, RZMARG - 1 + 3,
		0,
		2 * (XRZICSZ + 1) + RZMARG - 1, (YRZICSZ + 1) - RZMARG + 1 - 3,
		2 * (XRZICSZ + 1) + RZMARG - 1, (YRZICSZ + 1) - RZMARG + 1,
		2 * (XRZICSZ + 1) + RZMARG - 1 + 3, (YRZICSZ + 1) - RZMARG + 1,
		0,

		0		/* end of list */
	};

	glblp = &Glbl;
	wp = glblp->woutstream;

	/*
	 * First clear the area.
	 */
	wcolor(wp, glblp->wbcol);
	wmove(wp, glblp->leftmenu, glblp->lowmenu - 1);
	wfill(wp, glblp->wwidth - 1, 0);
	wmove(wp, 0, glblp->wheight - 1);
	wfill(wp, glblp->wwidth - 1, glblp->lowmenu);

	/*
	 * Draw the DIAB logotype.
	 */
	diablogo();

	/*
	 * Display the parameter texts.
	 */
	tmp1 = glblp->leftmenu + (MENUWIDTH - glblp->xfontsz * MAXPARLEN) / 2;
	tmp2 = glblp->lowmenu - YPARAM * glblp->yfontsz;
	glblp->xparpos = tmp1 + PARTXTLEN * glblp->xfontsz;
	wstcur(wp, tmp1, tmp2, 1);
	wputstr(wp, "Code Range .... ");
	wstcur(wp, tmp1, tmp2 - glblp->yfontsz, 1);
	wputstr(wp, "Matrix Size ... ");
	wstcur(wp, tmp1, tmp2 - 2 * glblp->yfontsz, 1);
	wputstr(wp, "Base Line ..... ");
	wstcur(wp, tmp1, tmp2 - 3 * glblp->yfontsz, 1);
	wputstr(wp, "Zoom Factor ... ");

	/*
	 * Draw a separating line at the bottom of the input/message
	 * area.
	 */
	wcolor(wp, glblp->wfcol);
	wmove(wp, 0, glblp->lowmenu);
	wline(wp, glblp->wwidth - 1, glblp->lowmenu);

	/*
	 * Draw the EDIT/WORK/REF/DISK menu.
	 */
	glblp->xpict = (glblp->wwidth + glblp->leftmenu - XPICTSZ) / 2;
	glblp->ypict = YPICT;
	wgorg(wp, glblp->xpict, glblp->ypict);
	gp = &pict[0];
	while (*gp != 0) {
		wmove(wp, *gp, *(gp + 1));
		gp += 2;
		while (*gp != 0) {
			wline(wp, *gp, *(gp + 1));
			gp += 2;
		}
		gp++;
	}
	gp = &cpos[0];
	tmp1 = glblp->xfontsz / 2;
	tmp2 = glblp->yfontsz / 2;
	while (*gp != 0) {
		wstcur(wp, *gp - tmp1, *(gp + 1) - tmp2, 1);
		wputc(wp, *(gp + 2));
		gp += 3;
	}
	wgorg(wp, 0, 0);

	/*
	 * Draw the symbol move icons.
	 */
	wgorg(wp, glblp->leftmenu + XMVICON, YMVICON);
	tmp1 = 0;
	tmp2 = 4;
	do {
		wmove(wp, 0, tmp1);
		wline(wp, 3 * (XMVICSZ + 1), tmp1);
		tmp1 += YMVICSZ + 1;
	} while (--tmp2 > 0);
	tmp1 = 0;
	tmp2 = 4;
	do {
		wmove(wp, tmp1, 0);
		wline(wp, tmp1, 3 * (YMVICSZ + 1));
		tmp1 += XMVICSZ + 1;
	} while (--tmp2 > 0);

	gp = &mvic[0];
	while (*gp != 0) {
		wmove(wp, *gp, *(gp + 1));
		gp += 2;
		while (*gp != 0) {
			wline(wp, *gp, *(gp + 1));
			gp += 2;
		}
		gp++;
	}

	/*
	 * Draw the rotate and zoom icons.
	 */
	wgorg(wp, glblp->leftmenu + XRZICON, YRZICON);
	tmp1 = 0;
	tmp2 = 2;
	do {
		wmove(wp, 0, tmp1);
		wline(wp, 3 * (XRZICSZ + 1), tmp1);
		tmp1 += YRZICSZ + 1;
	} while (--tmp2 > 0);
	tmp1 = 0;
	tmp2 = 4;
	do {
		wmove(wp, tmp1, 0);
		wline(wp, tmp1, YRZICSZ + 1);
		tmp1 += XRZICSZ + 1;
	} while (--tmp2 > 0);

	gp = &rzic[0];
	while (*gp != 0) {
		wmove(wp, *gp, *(gp + 1));
		gp += 2;
		while (*gp != 0) {
			wline(wp, *gp, *(gp + 1));
			gp += 2;
		}
		gp++;
	}
	wgorg(wp, 0, 0);

	/*
	 * Compute the position and size of the DISPLAY and REPEAT icons
	 * and then display them.
	 */
	glblp->xdspicon = glblp->leftmenu + XMVICON + 3 * (XMVICSZ + 1) + 1 + XMVICSZ + 1 + 2 - 1;
	glblp->xrepicon = glblp->xdspicon + glblp->xfontsz / 2;
	glblp->ydspicon = (YMVICON + 3 * (YMVICSZ + 1) + 1) / 2 + glblp->yfontsz / 2 - 1;
	glblp->yrepicon = glblp->ydspicon - 2 * glblp->yfontsz - 1;
	glblp->xdspicsz = 7 * glblp->xfontsz + 2;
	glblp->xrepicsz = 6 * glblp->xfontsz + 2;

	wbox1(wp, glblp->xdspicon - 2, glblp->ydspicon - 2, glblp->xdspicon + glblp->xdspicsz + 1,
	      glblp->ydspicon + glblp->yfontsz + 3);
	wbox1(wp, glblp->xrepicon - 2, glblp->yrepicon - 2, glblp->xrepicon + glblp->xrepicsz + 1,
	      glblp->yrepicon + glblp->yfontsz + 3);
	wstcur(wp, glblp->xdspicon + 1, glblp->ydspicon + 1, 1);
	wputstr(wp, "DISPLAY");
	wstcur(wp, glblp->xrepicon + 1, glblp->yrepicon + 1, 1);
	wputstr(wp, "REPEAT");

	/*
	 * Display initial values of parameters.
	 */
	dspparam();

	wflush(wp);

	return;
}	/* end of drawmenu() */



/*
 * Draw the font edit raster and the box used to display the symbol in its
 * real size.
 */

drawrast()
{
	Register	WINDOW	*wp;	/* window output stream pointer */
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	tmp;	/* various uses */
	Register	int	xstart;	/* first line in the x direction */
	Register	int	xend;	/* last line in the x direction */
	Register	int	ystart;	/* first line in the y direction */
	Register	int	yend;	/* last line in the y direction */

	glblp = &Glbl;
	wp = glblp->woutstream;

	/*
	 * Make some computations.
	 */
	tmp = glblp->xredsz * RASTWIDTH;
	xstart = (glblp->mwidth - tmp) / 2 + MARG - 1;
	xend = xstart + tmp;
	tmp = glblp->yredsz * RASTWIDTH;
	ystart = (glblp->mheight - tmp) / 2 + MARG - 1;
	yend = ystart + tmp;
	glblp->prleft = xstart;
	glblp->prright = xend;
	glblp->prdown = ystart;
	glblp->prup = yend;

	glblp->xdspsymb = glblp->prright + 1 + MARG + 2;
	glblp->ydspsymb = (glblp->lowmenu - glblp->yredsz) / 2;

	/*
	 * Draw the raster and the box used to display the symbol in its real
	 * size.
	 */
	wcolor(wp, glblp->wbcol);
	wmove(wp, 0, glblp->lowmenu - 1);
	wfill(wp, glblp->leftmenu - 1, 0);
	tmp = (glblp->lowmenu - glblp->mysz) / 2 - 2;
	wmove(wp, glblp->mwidth - 1, tmp);
	wfill(wp, glblp->mwidth - 1 + MARG + 2 + glblp->mxsz + 2 - 1,
	      tmp + 2 + glblp->mysz + 2 - 1);

	wcolor(wp, glblp->wfcol);
	for (tmp = xstart ; tmp <= xend ; tmp += RASTWIDTH) {
		wmove(wp, tmp, ystart);
		wline(wp, tmp, yend);
	}
	for (tmp = ystart ; tmp <= yend ; tmp += RASTWIDTH) {
		wmove(wp, xstart, tmp);
		wline(wp, xend, tmp);
	}
	wbox1(wp, glblp->xdspsymb - 2, glblp->ydspsymb - 2, glblp->xdspsymb + glblp->xredsz + 1,
	      glblp->ydspsymb + glblp->yredsz + 1);
	wflush(wp);

	return;
}	/* end of drawrast() */



/*
 * This function displays the message "Ignored." in the message area.
 */

ignored()
{
	dspmsg(NO, "Ignored", (char *)NULL);

	return;
}	/* end of ignored() */



/*
 * This function displays the message "Memory error." in the message area.
 */

memerr()
{
	dspmsg(YES, "Memory error", (char *)NULL);

	return;
}	/* end of memerr() */



/*
 * Display a message in the message area of the menu area.
 * The message is displayed using the specified colour or, if FGCOL is
 * specified, the foreground colour of the window.
 */

dspmsg(eflg, cp1, cp2)
int	eflg;		/* display the message 'ERROR: ' flag */
char	*cp1;		/* first character string to display */
char	*cp2;		/* second character string to display or null pointer */
{
	Register	WINDOW	*wp;		/* pointer to window output stream */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	int	fitchrs;	/* number of characters that fit */

	glblp = &Glbl;
	fitchrs = glblp->wwidth / glblp->xfontsz;
	wp = glblp->woutstream;
	wstcur(wp, 0, glblp->wheight - YMSG * glblp->yfontsz, 1);
	wputstr(wp, "\033[K");
	if (eflg != NO) {
		wputstr(wp, "ERROR: ");
		fitchrs -= 7;
	}
	while (fitchrs > 0 && *cp1 != '\0') {
		wputc(wp, *cp1++);
		fitchrs--;
	}
	if (cp2 != NULL) {
		while (fitchrs > 0 && *cp2 != '\0') {
			wputc(wp, *cp2++);
			fitchrs--;
		}
	}
	if (fitchrs > 0) {
		wputc(wp, '.');
	}
	wflush(wp);
	glblp->mflag = YES;

	return;
}	/* end of dspmsg() */



/*
 * This function redisplays all numerical parameters which have changed since
 * the last time this function was called.
 */

dspparam()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	WINDOW	*wp;		/* pointer to window output stream */
	Register	int	x;		/* x coordinate */
	Register	int	y;		/* y coordinate */
	static		int	minc = -1;	/* last min code */
	static		int	maxc = -1;	/* last max code */
	static		int	xmsz = -1;	/* last matrix width */
	static		int	ymsz = -1;	/* last matrix height */
	static		int	basel = -1;	/* last baseline */
	static		int	xzf = -1;	/* last x zoom factor */
	static		int	yzf = -1;	/* last y zoom factor */
	static		int	netow = -1;	/* last edit-to-work code */
	static		int	nwtoe = -1;	/* last work-to-edit code */
	static		int	nrtow = -1;	/* last reference-to-work code */

	glblp = &Glbl;
	wp = glblp->woutstream;
	x = glblp->xparpos;
	y = glblp->lowmenu - YPARAM * glblp->yfontsz;

	if (glblp->mincode != minc || glblp->maxcode != maxc) {
		wstcur(wp, x, y, 1);
		witoa(wp, glblp->mincode);
		wputc(wp, '-');
		witoa(wp, glblp->maxcode);
		wputstr(wp, "\033[K");
		minc = glblp->mincode;
		maxc = glblp->maxcode;
	}
	y -= glblp->yfontsz;

	if (glblp->xredsz != xmsz || glblp->yredsz != ymsz) {
		wstcur(wp, x, y, 1);
		witoa(wp, glblp->xredsz);
		wputc(wp, 'x');
		witoa(wp, glblp->yredsz);
		wputstr(wp, "\033[K");
		xmsz = glblp->xredsz;
		ymsz = glblp->yredsz;
	}
	y -= glblp->yfontsz;

	if (glblp->baseline != basel) {
		wstcur(wp, x, y, 1);
		witoa(wp, glblp->baseline);
		wputstr(wp, "\033[K");
		basel = glblp->baseline;
	}
	y -= glblp->yfontsz;

	if (glblp->xzoom != xzf || glblp->yzoom != yzf) {
		wstcur(wp, x, y, 1);
		witoa(wp, glblp->xzoom);
		wputc(wp, 'x');
		witoa(wp, glblp->yzoom);
		wputstr(wp, "\033[K");
		xzf = glblp->xzoom;
		yzf = glblp->yzoom;
	}

	wcolor(wp, glblp->wbcol);
	y = glblp->yfontsz / 2;
	if (glblp->nxtins != netow) {
		x = 1;
		if (glblp->nxtins >= 100) {
			x = 3;
		}
		else if (glblp->nxtins >= 10) {
			x = 2;
		}
		wmove(wp, glblp->xpict + XETOWPOS, glblp->ypict + YETOWPOS);
		wfill(wp, glblp->xpict + XETOWPOS + XETOWSZ - 1, glblp->ypict + YETOWPOS + YETOWSZ - 1);
		x *= glblp->xfontsz;
		wstcur(wp, glblp->xpict + XETOWCOD - x / 2, glblp->ypict + YETOWCOD - y, 1);
		witoa(wp, glblp->nxtins);
		netow = glblp->nxtins;
	}

	if (glblp->nxtedit != nwtoe) {
		x = 1;
		if (glblp->nxtedit >= 100) {
			x = 3;
		}
		else if (glblp->nxtedit >= 10) {
			x = 2;
		}
		wmove(wp, glblp->xpict + XWTOEPOS, glblp->ypict + YWTOEPOS);
		wfill(wp, glblp->xpict + XWTOEPOS + XWTOESZ - 1, glblp->ypict + YWTOEPOS + YWTOESZ - 1);
		x *= glblp->xfontsz;
		wstcur(wp, glblp->xpict + XWTOECOD - x / 2, glblp->ypict + YWTOECOD - y, 1);
		witoa(wp, glblp->nxtedit);
		nwtoe = glblp->nxtedit;
	}

	if (glblp->nxtrtow != nrtow) {
		x = 1;
		if (glblp->nxtrtow != EDITSYM) {
			if (glblp->nxtrtow >= 100) {
				x = 3;
			}
			else if (glblp->nxtrtow >= 10) {
				x = 2;
			}
		}
		wmove(wp, glblp->xpict + XRTOWPOS, glblp->ypict + YRTOWPOS);
		wfill(wp, glblp->xpict + XRTOWPOS + XRTOWSZ - 1, glblp->ypict + YRTOWPOS + YRTOWSZ - 1);
		x *= glblp->xfontsz;
		wstcur(wp, glblp->xpict + XRTOWCOD - x / 2, glblp->ypict + YRTOWCOD - y, 1);
		if (glblp->nxtrtow == EDITSYM) {
			wputc(wp, '-');
		}
		else {
			witoa(wp, glblp->nxtrtow);
		}
		nrtow = glblp->nxtrtow;
	}

	return;
}	/* end of dspparam() */



/*
 * This function clears the input and message areas if anything has been
 * written in them.
 */

cleanup()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	WINDOW	*wp;	/* pointer to window output stream */

	glblp = &Glbl;
	wp = glblp->woutstream;
	if (glblp->qflag != NO) {
		wstcur(wp, 0, glblp->wheight - YINPUT * glblp->yfontsz - glblp->yfontsz / 2, 1);
		wputstr(wp, "\033[K");
		glblp->qflag = NO;
	}
	if (glblp->mflag != NO) {
		wstcur(wp, 0, glblp->wheight - YMSG * glblp->yfontsz, 1);
		wputstr(wp, "\033[K");
		glblp->mflag = NO;
	}
	wflush(wp);

	return;
}	/* end of cleanup() */



/*
 * This function copies a memory area to the specified position.
 */

cpmem(p1, p2, size)
Register char	*p1;	/* source pointer */
Register char	*p2;	/* destination pointer */
Register int	size;	/* size of area to copy */
{
	while (--size >= 0) {
		*p2++ = *p1++;
	}

	return;
}	/* end of cpmem() */



/*
 * This function displays a DIAB logotype in the lower right corner of the
 * window.
 */

#define		ENDLIST		0
#define		MOVE		1
#define		ARC		2
#define		PAINT		3
#define		LINE		4

#define		BLACK		0
#define		WHITE		1
#define		BLUE66		4
#define		BLUE33		11

#define		LOGOWIDTH	76	/* the width of the logotype */

diablogo()
{
	Register WINDOW	*wp;	/* window output stream pointer */
	Register short	*gp;	/* pointer to graphic codes */
	static	 short	logo[] = {
		MOVE, 0, 0,
		LINE, 14, 0, BLUE66,
		LINE, 56, 71, BLUE66,
		LINE, 41, 71, BLUE66,
		LINE, 0, 0, BLUE66,
		PAINT, 30, 37, BLUE66, WHITE,

		MOVE, 17, 0,
		LINE, 32, 0, BLUE33,
		LINE, 73, 71, BLUE33,
		LINE, 59, 71, BLUE33,
		LINE, 17, 0, BLUE33,
		PAINT, 46, 37, BLUE33, WHITE,

		/*
		 * The "D" in DIAB.
		 */
		MOVE, 4, 14,
		LINE, 17, 14, BLACK,
		ARC, 17, 20, 23, 20, BLACK,
		LINE, 23, 22, BLACK,
		ARC, 17, 22, 17, 28, BLACK,
		LINE, 4, 28, BLACK,
		LINE, 4, 14, BLACK,
		MOVE, 8, 17,
		LINE, 16, 17, BLACK,
		ARC, 16, 20, 19, 20, BLACK,
		LINE, 19, 22, BLACK,
		ARC, 16, 22, 16, 24, BLACK,
		LINE, 8, 24, BLACK,
		LINE, 8, 17, BLACK,
		PAINT, 15, 16, WHITE, BLUE66,

		/*
		 * The "I" in DIAB.
		 */
		MOVE, 25, 14,
		LINE, 29, 14, BLACK,
		LINE, 29, 28, BLACK,
		LINE, 25, 28, BLACK,
		LINE, 25, 14, BLACK,
		PAINT, 26, 26, WHITE, BLUE66,
		PAINT, 28, 15, WHITE, BLUE33,

		/*
		 * The "A" in DIAB.
		 */
		MOVE, 31, 14,
		LINE, 36, 14, BLACK,
		LINE, 37, 16, BLACK,
		LINE, 46, 16, BLACK,
		LINE, 47, 14, BLACK,
		LINE, 52, 14, BLACK,
		LINE, 45, 28, BLACK,
		LINE, 38, 28, BLACK,
		LINE, 31, 14, BLACK,
		MOVE, 38, 19,
		LINE, 45, 19, BLACK,
		LINE, 41, 26, BLACK,
		LINE, 38, 19, BLACK,
		PAINT, 35, 16, WHITE, BLUE33,

		/*
		 * The "B" in DIAB.
		 */
		MOVE, 53, 14,
		LINE, 67, 14, BLACK,
		ARC, 67, 19, 72, 19, BLACK,
		ARC, 70, 19, 70, 21, BLACK,
		ARC, 70, 23, 72, 23, BLACK,
		ARC, 67, 23, 67, 28, BLACK,
		LINE, 53, 28, BLACK,
		LINE, 53, 14, BLACK,
		MOVE, 57, 17,
		LINE, 66, 17, BLACK,
		ARC, 66, 19, 66, 20, BLACK,
		LINE, 57, 20, BLACK,
		LINE, 57, 17, BLACK,
		MOVE, 57, 22,
		LINE, 66, 22, BLACK,
		ARC, 66, 24, 66, 25, BLACK,
		LINE, 57, 25, BLACK,
		LINE, 57, 22, BLACK,

		ENDLIST
	};

	wp = Glbl.woutstream;
	gp = &logo[0];
	wgorg(wp, Glbl.wwidth - LOGOWIDTH, 2);

	while (*gp != ENDLIST) {

		switch (*gp++) {

		case MOVE:
			wmove(wp, *gp, *(gp + 1));
			gp += 2;
			break;

		case ARC:
			wcolor(wp, *(gp + 4));
			warc(wp, *gp, *(gp + 1), *(gp + 2), *(gp + 3));
			gp += 5;
			break;

		case PAINT:
			wcolor(wp, *(gp + 2));
			wssbgfg(wp, *(gp + 3), *(gp + 2));
			wpaint(wp, *gp, *(gp + 1));
			gp += 4;
			break;

		case LINE:
			wcolor(wp, *(gp + 2));
			wline(wp, *gp, *(gp + 1));
			gp += 3;
			break;
		}
	}
	wssbgfg(wp, Glbl.wbcol, Glbl.wfcol);
	wgorg(wp, 0, 0);
	
	return;
}	/* end of diablogo() */
