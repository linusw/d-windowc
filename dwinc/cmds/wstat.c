/* wstat.c */

/*
 * This program displays the status for a window. The status is requested
 * through the standard input.
 * The syntax is:
 *
 *	wstat
 */

/* 1986-05-14, Peter Andersson, Dataindustrier DIAB AB */



#include	<stdio.h>
#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#define		STDIN		0	/* standard input */
#define		STDERR		2	/* standard error output */

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* pointer to arguments */
{
	int		estat;		/* exit status */
	struct	windat	wd;		/* to obtain window data */

	if (argc > 1) {
		fprintf(stderr, "usage: wstat\n");
		estat = 1;
	}
	else if (WINSTAT(STDIN, &wd) != 0) {
		fprintf(stderr, "wstat: failed to stat window\n");
		estat = 1;
	}
	else {
		estat = 0;
		printf("Virtual                   : x=%d y=%d w=%d h=%d\n",
		       wd.wd_vxorg, wd.wd_vyorg, wd.wd_vxsz, wd.wd_vysz);
		printf("Window                    : x=%d y=%d w=%d h=%d\n",
		       wd.wd_wxorg, wd.wd_wyorg, wd.wd_wxsz, wd.wd_wysz);
		printf("Border colours            : b=%d f=%d\n", wd.wd_bbcol, wd.wd_bfcol);
		printf("Window colours            : b=%d f=%d\n", wd.wd_wbcol, wd.wd_wfcol);
		printf("Window invert mask        : %d\n", wd.wd_imsk);
		printf("Border type               : %d\n", wd.wd_bord);
		printf("Symbol (font) generator   : %d\n", wd.wd_symb);

		printf("Border boxes              :");
		if (wd.wd_box == 0) {
			printf(" none");
		}
		else {
			if (wd.wd_box & BX_HSCR) {
				printf(" BX_HSCR");
			}
			if (wd.wd_box & BX_VSCR) {
				printf(" BX_VSCR");
			}
			if (wd.wd_box & BX_CLOS) {
				printf(" BX_CLOS");
			}
			if (wd.wd_box & BX_SIZE) {
				printf(" BX_SIZE");
			}
			if (wd.wd_box & BX_MOVE) {
				printf(" BX_MOVE");
			}
		}
		putchar('\n');

		printf("Window flags              :");
		if (wd.wd_flags == 0) {
			printf(" none");
		}
		else {
			if (wd.wd_flags & W_OVRLP) {
				printf(" W_OVRLP");
			}
			if (wd.wd_flags & W_SBMAP) {
				printf(" W_SBMAP");
			}
			if (wd.wd_flags & W_STEXT) {
				printf(" W_STEXT");
			}
			if (wd.wd_flags & W_TXTSZ) {
				printf(" W_TXTSZ");
			}
			if (wd.wd_flags & W_LOCK) {
				printf(" W_LOCK");
			}
			if (wd.wd_flags & W_NOVER) {
				printf(" W_NOVER");
			}
			if (wd.wd_flags & W_NOMOVE) {
				printf(" W_NOMOVE");
			}
			if (wd.wd_flags & W_ALLSCR) {
				printf(" W_ALLSCR");
			}
			if (wd.wd_flags & W_SPEC) {
				printf(" W_SPEC");
			}
			if (wd.wd_flags & W_IKYBRD) {
				printf(" W_IKYBRD");
			}
			if (wd.wd_flags & W_IEXBF) {
				printf(" W_IEXBF");
			}
			if (wd.wd_flags & W_CURON) {
				printf(" W_CURON");
			}
			if (wd.wd_flags & W_BLNKON) {
				printf(" W_BLNKON");
			}
		}
		putchar('\n');
		printf("Terminal type             : %d\n", wd.wd_ttyp);
		printf("Terminal flags            : 0x%x\n", wd.wd_tflgs);
		printf("Close box signal          : %d\n", wd.wd_clsig);
		printf("Window change signal      : %d\n", wd.wd_chsig);
		printf("Move to top level signal  : %d\n", wd.wd_tsig);
		printf("Move from top level signal: %d\n", wd.wd_ntsig);
	}

	exit(estat);
}	/* end of main() */
