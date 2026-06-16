/* openwindow.c */

/*
 * This program shows how a window is opened, written to, read from, and
 * closed. It should be executed from a window.
 * To compile this program, enter the command:
 *
 *	cc openwindow.c -ldwinc -o openwindow
 */

/* 1987-10-30, Diab Data AB */

#include	<stdio.h>
#include	<dwinc/dwinc.h>

#define		BLACK		0
#define		WHITE		1
#define		GREY		15

main()
{
	FILE		*fp;
	char		*cp;
	int		c;
	struct	windat	wd;
	extern	int	errno;
	extern	char	*ttyname();

	/*
	 * Find the window handler mount file.
	 */
	cp = ttyname(fileno(stdin));
	if (cp == NULL) {
		fprintf(stderr, "ex_window: ttyname failure\n");
		exit(1);
	}

	/*
	 * Window data.
	 */
	wd.wd_vxorg = 100;
	wd.wd_vyorg = 50;
	wd.wd_vxsz = 80;
	wd.wd_vysz = 30;
	wd.wd_wxorg = 0;
	wd.wd_wyorg = 0;
	wd.wd_wxsz = 80;
	wd.wd_wysz = 24;
	wd.wd_bbcol = WHITE;
	wd.wd_bfcol = BLACK;
	wd.wd_wbcol = GREY;
	wd.wd_wfcol = BLACK;
	wd.wd_imsk = 0;
	wd.wd_bord = DLBORDER;
	wd.wd_symb = 0;
	wd.wd_box = BX_HSCR | BX_VSCR | BX_SIZE | BX_MOVE;
	wd.wd_flags = W_STEXT | W_TXTSZ | W_IEXBF | W_CURON;
	wd.wd_ttyp = T_VG100;
	wd.wd_tflgs = 0;
	wd.wd_clsig = 0;
	wd.wd_chsig = 0;
	wd.wd_tsig = 0;
	wd.wd_ntsig = 0;

	/*
	 * Open a channel to the window handler.
	 */
	fp = fopen(cp, "r+");
	if (fp == NULL) {
		fprintf(stderr, "ex_window: open failure, errno = %d\n", errno);
		exit(1);
	}

	/*
	 * Create the window.
	 */
	if (fwincreat(fp, &wd) < 0) {
		fprintf(stderr, "ex_window: wincreat failure, errno = %d\n", errno);
		exit(1);
	}

	fprintf(fp, "Press Carriage Return to close the window\n");
	c = getc(fp);
	fprintf(fp, "Sleeping for five seconds ...\n");
	sleep(5);

	/*
	 * Close (remove) the window.
	 */
	fclose(fp);
	printf("Sleeping for five more seconds ...\n");
	sleep(5);
	exit(0);
}
