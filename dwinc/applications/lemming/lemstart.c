/*
 * lemstart.c - check command line, plus some housecleaning
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

startup(argc, argv)
int	argc;
char	**argv;
{
	int	i;
	int	plotmode;

	plotmode = 0;

	/*
	 * Initialize based on probable .rc file.
	 */
	leminit();

	/*
	 * Set up object defaults.
	 */
	lastobj = 1;		/* no objects */
	(void)setattr('0');	/* default attr's (as if '0' typed) */
	gtype = LINE;		/* draw lines by default */
	undo = UNDONONE;	/* no operation to undo */

	/*
	 * Start user code and refresh the display.
	 */
	start();
	redraw();

	/*
	 * Command line prompt.
	 */
	msgpost("lemming ver 1 -- 'ctrl ^' for help");

	/*
	 * Possible file name on cmd line.
	 */
	changes = 0;	/* no changes at present */

	/*
	 * Do all command line parsing.
	 */
	for (i = 1 ; i < argc ; i++) {
		if (argv[i][0] == '-') {
			switch (argv[i][1]) {
			case 'p':
			case 'P':
				plotmode = 1;
				break;
			default:
				err("unknown command line flag", (char *)NULL);
				break;
			}
		}
		else {
			if (!firstfile) {
				firstfile = argv[i]; /* record first input file */
			}
			readfileint(argv[i]);
		}
	}
	if (plotmode) {
		char	outname[80];

		(void)sprintf(outname, "%s.pic", firstfile);
		writepicint(outname);
		stop();
		exit(0);
	}
}
