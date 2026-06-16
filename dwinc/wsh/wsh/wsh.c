/* wsh.c */

/*
 * This file contains the source code for the window shell - wsh.
 */

/*
 * Functions in this file:
 *	main()
 *	redraw()
 *	resig()
 *	winloop()
 *	terminal()
 *	getcmd()
 *	dspstrings()
 *	usage()
 *	errexit()
 *	ewritstr()
 *	winsetup()
 *	altsetup()
 *	flagsetup()
 *	hdsetup()
 *	iconsetup()
 *	mpsetup()
 *	bgsetup()
 *	cmapsetup()
 *	fmapsetup()
 *	palsetup()
 *	execcmd()
 *	envsetup()
 *	insenv()
 *	eqcompar()
 *	rdfdata()
 *	iocmd()
 *	sigread()
 *	exit()
 */

#define	MAIN /* */

#include	<stdio.h>
#include	<fcntl.h>
#include	<signal.h>
#include	<errno.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>
#include	"../h/wsh.h"
#include	"wsh_defs.h"
#include	"wsh_glbl.h"

#ifndef F_SETCT
#define		F_SETCT		97		/* this is a DIAB feature */
#endif  F_SETCT

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * The main function.
 */

main(argc, argv)
int	argc;		/* number of arguments */
char	**argv;		/* pointer to arguments */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	char	*p;		/* pointer to various things */
	Register	char	**pp;		/* pointer to command arguments */
	Register struct	wshhead	*fhp;		/* pointer to file header */
	char			*dtfn;		/* filename of data file */
	Register	int	i;		/* various uses */
	Register	int	fd;		/* file descriptor */
	Register	long	size;		/* size of allocated memory */
	char			*getenv();
	char			*sbrk();
	int			redraw();
	char			*ttyname();

	glblp = &Glbl;
	pp = argv;
	if ((glblp->cmdname = *pp) == NULL) {
		glblp->cmdname = "wsh";
	}
	glblp->erract = -1;		/* no error action specified */

	/*
	 * Determine which language to use.
	 */
	/* glblp->language = ENGLISH; */
	if ((p = getenv("LANGUAGE")) != NULL && strcmp(p, "swedish") == 0) {
		glblp->language = SWEDISH;
	}

	/*
	 * Decode possible arguments.
	 */
	/* glblp->mntname = NULL; */
	/* glblp->n_opt = NO; */
	dtfn = NULL;
	if (argc > 1) {
		while ((p = *++pp) != NULL) {
			if (*p != '-') {
				if (dtfn != NULL) {
					usage();
				}
				dtfn = p;
			}
			else {
				while (*++p != '\0') {
					switch (*p) {
					case 'n':	/* no window mode activation */
						glblp->n_opt = YES;
						break;
					case 'm':	/* use WINMNT environment variable */
						glblp->mntname = getenv("WINMNT");
						break;
					default:
						usage();
					}
				}
			}
		}
	}
	if (glblp->mntname == NULL) {
		fd = STDIN;
		if (glblp->n_opt != NO) {
			fd = SUPERCH;
		}
		glblp->mntname = ttyname(fd);
	}
	i = YES;
	if (dtfn == NULL) {
		dtfn = DFLTFILE;
		i = NO;
	}

	/*
	 * If the standard input is a window, execute a shell instead.
	 */
	if (glblp->mntname == NULL || iocmd(fd, (char *)NULL, 0, WIOHTST) != 0 ||
	    (glblp->n_opt == NO && iocmd(STDIN, (char *)NULL, 0, WIOTEST) == 0)) {
		execl("/bin/sh", "sh");
		_exit(1);
	}

	/*
	 * Change process group to avoid that the window handler sends signals
	 * to the program that started the window shell.
	 */
	setpgrp();

	/*
	 * Open the data file.
	 */
	if ((fd = open(dtfn, 0)) < 0) {
		if (i != NO || (fd = open(GLBLFILE, 0)) < 0) {
			errexit(M_FOIF);	/* failed to open data file */
		}
	}

	/*
	 * Read the file header.
	 */
	fhp = &Filehead;
	if (sigread(fd, (char *)fhp, sizeof(struct wshhead)) != sizeof(struct wshhead)
	    || fhp->wh_magic != MAGIC) {
		errexit(M_ILLFORM);	/* illegal format */
	}

	/*
	 * Allocate memory for the rest of the file.
	 * We must allocate character pointer arrays later on, so make sure
	 * we do not get alignment problems.
	 */
	size = (fhp->wh_size + 2) / sizeof(char **) + 1;
	size *= sizeof(char **);
	if ((int)(p = sbrk((unsigned int)size)) == -1) {
		errexit(M_NOMEM);	/* cannot allocate memory */
	}

	/*
	 * Compute pointers to the different parts in the file.
	 */
	glblp->l_win = (struct winitm *)p;
	glblp->l_alt = (struct altitm *)(p + fhp->wh_win * sizeof(struct winitm));
	glblp->l_flg = (struct flagitm *)((char *)glblp->l_alt + fhp->wh_alt * sizeof(struct altitm));
	glblp->l_hd = (struct headitm *)((char *)glblp->l_flg + fhp->wh_flg * sizeof(struct flagitm));
	glblp->l_icon = (struct iconitm *)((char *)glblp->l_hd + fhp->wh_head * sizeof(struct headitm));
	glblp->l_pnt = (struct pntitm *)((char *)glblp->l_icon + fhp->wh_icon * sizeof(struct iconitm));
	glblp->l_bg = (struct bgnditm *)((char *)glblp->l_pnt + fhp->wh_pnt * sizeof(struct pntitm));
	glblp->l_cmap = (struct cmapitm *)((char *)glblp->l_bg + fhp->wh_bg * sizeof(struct bgnditm));
	glblp->l_fmap = (struct fmapitm *)((char *)glblp->l_cmap + fhp->wh_cmap * sizeof(struct cmapitm));
	glblp->l_pal = (struct palitm *)((char *)glblp->l_fmap + fhp->wh_fmap * sizeof(struct fmapitm));
	glblp->l_ign = (struct signitm *)((char *)glblp->l_pal + fhp->wh_pal * sizeof(struct palitm));
	glblp->l_menu = (struct menuitm *)((char *)glblp->l_ign + fhp->wh_ign * sizeof(struct signitm));
	glblp->l_cho = (struct choitm *)((char *)glblp->l_menu + fhp->wh_menu * sizeof(struct menuitm));
	glblp->l_term = (struct termitm *)((char *)glblp->l_cho + fhp->wh_cho * sizeof(struct choitm));
	glblp->l_act = (struct actlist *)((char *)glblp->l_term + fhp->wh_term * sizeof(struct termitm));
	glblp->l_ind = (int *)((char *)glblp->l_act + fhp->wh_alsz * sizeof(struct actlist));
	glblp->l_str = (char *)glblp->l_ind + fhp->wh_cisz * sizeof(int);

	/*
	 * Read the rest of the data file.
	 */
	if (sigread(fd, p, (int)size) != fhp->wh_size) {
		errexit(M_ILLFORM);	/* illegal format of data file */
	}

	/*
	 * Set all signals to default.
	 */
	for (i = 1 ; i < NSIG ; i++) {
		signal(i, SIG_DFL);
	}

	/*
	 * If init actions are present, start executing the specified actions.
	 */
	if (fhp->wh_init >= 0) {

		/*
		 * Activate the window handler if no '-n' option was given.
		 */
		if (glblp->n_opt == NO) {
			if (iocmd(STDIN, (char *)NULL, 0, WIOON) != 0) {
				errexit(M_CANTINIT);	/* cannot activate window handler */
			}

			/*
			 * Change the file descriptor of the "super channel"
			 * to SUPERCH.
			 */
			close(SUPERCH);
			fcntl(STDIN, F_DUPFD, SUPERCH);
		}

		/*
		 * We only need the standard error output and the super
		 * channels open, so close the rest.
		 */
		for (fd = 0 ; fd < _NFILE ; fd++) {
			if (fd != STDERR && fd != SUPERCH) {
				close(fd);
			}
		}
		Openflg[STDERR] = YES;
		Openflg[SUPERCH] = YES;

		/*
		 * Set up so we can redraw menu windows when necessary.
		 */
		signal(REDRAWSIG, redraw);

		/*
		 * Do the rest.
		 */
		winloop();
	}

	/*
	 * No init data structure was given or another error was found in the
	 * data file.
	 */
	errexit(M_ILLFORM);
}	/* end of main() */



/*
 * Routine to automatically update the contents of the menu windows when they
 * have changed in some way.
 */

redraw()
{
	Register struct	winitm	*wip;		/* pointer to window items */
	Register	int	cnt;		/* counter */
	int			resig();

	signal(REDRAWSIG, resig);
	do {
		Glbl.sigflag = NO;
		cnt = Filehead.wh_win;
		wip = Glbl.l_win;
		while (--cnt >= 0) {
			if (wip->wi_fd >= 0 && (wip->wi_win.wd_flags & (W_SBMAP | W_STEXT)) == 0) {
				dspstrings(wip->wi_fd, (Glbl.l_menu + wip->wi_menu)->mi_list);
			}
			wip++;
		}
	} while (Glbl.sigflag != NO);
	signal(REDRAWSIG, redraw);

	return;
}	/* end of redraw() */



/*
 * Function used to trap signal during the rewriting of windows.
 */

resig()
{
	signal(REDRAWSIG, resig);
	Glbl.sigflag = YES;

	return;
}	/* end of resig() */



/*
 * Open windows, execute programs, etc. as described by the data file.
 */

winloop()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	menuitm	*mip;		/* pointer to menu item */
	Register struct	winitm	*wip;		/* pointer to window item */
	Register struct	actlist	*alp;		/* pointer to a list of actions */
	Register	int	menu;		/* number of the current menu */
	Register	int	fd;		/* file descriptor */
	Register	int	cnt;		/* counter */
	Register	int	wincnt;		/* number of open menu windows */
	struct		opnstat	nwin;		/* to get number of open windows */
	struct		actlist	*getcmd();

	glblp = &Glbl;

	/*
	 * Execute all the actions in the initialization action list.
	 */
	alp = glblp->l_act + Filehead.wh_init;
	while (alp->al_code != AL_END) {
		menu = alp->al_par;

		switch (alp->al_code) {

		case AL_DIR:		/* change directory for wsh */
			chdir(glblp->l_str + menu);
			break;

		case AL_TERM:		/* open a terminal window */
			terminal(menu);
			break;

		case AL_MENU:		/* go to a menu */
			goto endinit;

		case AL_BG:		/* set up background pattern */
			bgsetup(menu);
			break;

		case AL_PNT:		/* set up mouse pointer */
			mpsetup(SUPERCH, menu);
			break;

		case AL_ERROR:		/* error action */
			glblp->erract = menu;
			break;
		}

		/*
		 * The next element in the list.
		 */
		alp++;
	}

	/*
	 * Now the initialization is finished, do the rest.
	 */
endinit:
	wincnt = 0;

	for ( ; ; ) {
cont:
		mip = glblp->l_menu + menu;
		wip = glblp->l_win + mip->mi_win;
		if ((fd = wip->wi_fd) < 0) {

			/*
			 * The window is not present on the screen.
			 */
			if ((fd = open(glblp->mntname, 2)) < 0 || winsetup(fd, mip->mi_win, MENU) != 0) {

				/*
				 * We failed, take the action specified by
				 * the last error action item.
				 */
				if (fd >= 0) {
					close(fd);
					fd = -1;
				}
			}
			else {

				/*
				 * Set the window to "very raw" mode.
				 */
				ioctl(fd, TCSETA, &Menutty);

				/*
				 * Save the file descriptor and set the menu
				 * number to an impossible value.
				 */
				wip->wi_menu = -1;
				wip->wi_fd = fd;

				/*
				 * Mark the channel as open. The test makes
				 * sure that we does not crash if the
				 * operating system supports more than
				 * _NFILE open channels.
				 */
				if (fd < _NFILE) {
					Openflg[fd] = YES;
				}

				/*
				 * One more menu window.
				 */
				wincnt++;
			}
		}
		else if (wip->wi_menu != menu) {

			/*
			 * Remove the old window header and the icons.
			 */
			iocmd(fd, (char *)&Emptyhead, sizeof(struct headata), WIOHEAD);
			iocmd(fd, (char *)NULL, 0, WIORMIC);
		}

		/*
		 * Update the window if it is a new menu.
		 */
		if (fd >= 0 && wip->wi_menu != menu) {
			wip->wi_menu = menu;
			if (mip->mi_hd >= 0) {
				hdsetup(fd, mip->mi_hd);
			}
			if (mip->mi_pnt >= 0) {
				mpsetup(fd, mip->mi_pnt);
			}

			/*
			 * Display all the strings.
			 */
			dspstrings(fd, mip->mi_list);
			if (mip->mi_act < 0) {

				/*
				 * Set up all the icons.
				 */
				alp = glblp->l_act + mip->mi_list;
				cnt = 0;
				while (alp->al_code != AL_END) {
					if (alp->al_code == AL_CHOICE) {
						cnt++;
						if (iconsetup(fd, (glblp->l_cho + alp->al_par)->ci_icon,
						    cnt) != 0) {

							/*
							 * Error.
							 */
							close(fd);
							if (fd < _NFILE) {
								Openflg[fd] = NO;
							}
							wip->wi_fd = fd = -1;
							wincnt--;
							break;
						}
					}
					alp++;
				}
			}
		}

		if (fd < 0) {

			/*
			 * A menu window error has occured.
			 */
			if (glblp->erract < 0) {

				/*
				 * No error action, exit.
				 */
				errexit(M_UNREC);
			}
			alp = glblp->l_act + glblp->erract;
			glblp->erract = -1;
		}
		else if (mip->mi_act >= 0) {

			/*
			 * Execute an action list directly.
			 */
			alp = glblp->l_act + mip->mi_act;
		}
		else {

			/*
			 * Wait until we receive a command through an icon.
			 */
			alp = getcmd(fd, mip->mi_list);
		}

		/*
		 * Execute all the actions in the action list.
		 */
		while (alp->al_code != AL_END) {
			cnt = alp->al_par;

			switch (alp->al_code) {

			case AL_CLOSE:		/* close the menu window */
				if (fd >= 0) {
					close(fd);
					if (fd < _NFILE) {
						Openflg[fd] = NO;
					}
					wip->wi_fd = fd = -1;
					wincnt--;
				}
				break;

			case AL_FLAGS:		/* set up new flags for the menu window */
				if (fd >= 0) {
					flagsetup(fd, cnt);
				}
				break;

			case AL_ALTER:		/* alter menu window */
				if (fd >= 0) {
					altsetup(fd, cnt);
				}
				break;

			case AL_RESTORE:	/* restore the screen */
				iocmd(SUPERCH, (char *)NULL, 0, WIORSTOR);
				break;

			case AL_LOGOUT:		/* log out */
				if (glblp->n_opt != NO) {
					exit(0);	/* '-n' option ==> just exit */
				}
				if (iocmd(SUPERCH, (char *)&nwin, sizeof(struct opnstat), WIOCNT) == 0
				    && nwin.o_creat == wincnt) {

					/*
					 * The window handler will send a hang
					 * up signal, so ignore it.
					 */
					signal(SIGHUP, SIG_IGN);
					iocmd(SUPERCH, (char *)NULL, 0, WIOOFF);
					exit(0);
				}
				break;

			case AL_DIR:		/* change directory for wsh */
				chdir(glblp->l_str + cnt);
				break;

			case AL_TERM:		/* open a terminal */
				terminal(cnt);
				break;

			case AL_MENU:		/* go to another menu */
				menu = cnt;
				goto cont;

			case AL_TOP:		/* move menu window to top */
				if (fd >= 0) {
					iocmd(fd, (char *)NULL, 0, WIOLEVEL);
				}
				break;

			case AL_BG:		/* set up a new background */
				bgsetup(cnt);
				break;

			case AL_PNT:		/* global mouse pointer */
				mpsetup(SUPERCH, cnt);
				break;

			case AL_SLEEP:		/* sleep for a while */
				if (cnt > 0) {
					sleep(cnt);
				}
				break;

			case AL_ERROR:		/* error action */
				glblp->erract = cnt;
				break;
			}

			/*
			 * Next item in action list.
			 */
			alp++;
		}

		/*
		 * Illegal format.
		 */
		break;
	}

	return;
}	/* end of winloop() */



/*
 * Open a terminal window and execute a program in it.
 */

terminal(no)
int	no;		/* number of the terminal */
{
	Register struct	termitm	*tip;	/* pointer to terminal item */
	Register struct	actlist	*alp;	/* pointer to list with strings, environments and icons */
	Register	char	*cp;	/* pointer to mount file or '/dev/null' */
	Register	short	*sp;	/* used when ignore signals */
	Register	int	fd;	/* file descriptor */
	Register	int	i;	/* loop index */
	char			*inttoasc();
	char			**envsetup();

	tip = Glbl.l_term + no;

	/*
	 * Let the program fly.
	 */
	if ((i = fork()) != 0) {
		while ((fd = wait((int *)NULL)) != i && fd >= 0)
			;
		return;
	}

	/*
	 * Do a second fork if we shall not wait for the command to finish.
	 */
	if ((tip->ti_flags & TD_WAIT) == 0) {
		if (fork() != 0) {
			exit(0);
		}
	}

	/*
	 * Change process group.
	 */
	setpgrp();

	/*
	 * Since we have set all signals to default in main() and does not
	 * ignore signals anywhere in the father process, we does not have
	 * to set the to default here.
	 * Ignore the specified signals.
	 */
	if (tip->ti_ign >= 0) {
		i = SIGCNT;
		sp = &(Glbl.l_ign + tip->ti_ign)->si_sigs[0];
		do {
			if (*sp > 0 && *sp < NSIG) {
				signal(*sp, SIG_IGN);
			}
			sp++;
		} while (--i != 0);
	}

	/*
	 * Close all open channels.
	 */
	cp = &Openflg[0];
	for (i = 0 ; i < _NFILE ; i++) {
		if (*cp != NO) {
			if (i != SUPERCH || (tip->ti_flags & TD_SUPER) == 0) {
				close(i);
			}
		}
		cp++;
	}

	/*
	 * Change the file creation mask.
	 */
	if (tip->ti_flags & TD_FMSK) {
		umask(tip->ti_fmsk & 0777);
	}

	/*
	 * Open a channel for the window or /dev/null.
	 */
	i = -1;
	if (tip->ti_win < 0) {
		cp = "/dev/null";
		if (tip->ti_flags & TD_SUPER) {
			i = SUPERCH;
		}
	}
	else {
		cp = Glbl.mntname;
		i = 0;
	}
	if (open(cp, 2) != 0 ||

	/*
	 * Set up a new controlling terminal.
	 */
	    (i >= 0 && fcntl(i, F_SETCT, 0) < 0) ||

	/*
	 * Duplicate the standard output and the standard error output.
	 */
	    dup(0) != 1 || dup(0) != 2 ||

	/*
	 * Create the window if appropriate.
	 */
	    (tip->ti_win >= 0 && winsetup(0, tip->ti_win, TERMINAL) != 0)) {

		/*
		 * We failed.
		 */
		exit(1);
	}

	/*
	 * Enable window as "log window".
	 */
	if (tip->ti_flags & TD_WLOG) {
		iocmd(0, (char *)NULL, 0, WIOELOG);
	}

	/*
	 * Set up the window header.
	 */
	if (tip->ti_hd >= 0) {
		hdsetup(0, tip->ti_hd);
	}

	/*
	 * Set up a new mouse pointer.
	 */
	if (tip->ti_mp >= 0) {
		mpsetup(0, tip->ti_mp);
	}

	/*
	 * Set up a colour map table.
	 */
	if (tip->ti_cmap >= 0) {
		cmapsetup(0, tip->ti_cmap);
	}

	/*
	 * Set up a font map table.
	 */
	if (tip->ti_fmap >= 0) {
		fmapsetup(0, tip->ti_fmap);
	}

	/*
	 * Set up a palette table.
	 */
	if (tip->ti_pal >= 0) {
		palsetup(0, tip->ti_pal);
	}

	/*
	 * Set up the environment.
	 */
	cp = (char *)envsetup(tip->ti_list);

	/*
	 * Write the specified strings in the window.
	 */
	dspstrings(0, tip->ti_list);

	/*
	 * Set up all icons.
	 */
	alp = Glbl.l_act + tip->ti_list;
	while (alp->al_code != AL_END) {
		if (alp->al_code == AL_ICON) {
			iconsetup(0, alp->al_par, 0);
		}
		alp++;
	}

	/*
	 * Change directory.
	 */
	if (tip->ti_dir >= 0) {
		if (chdir(Glbl.l_str + tip->ti_dir) < 0) {
			exit(1);
		}
	}

	/*
	 * Change the priority.
	 */
	if (tip->ti_flags & TD_PTY) {
		nice(tip->ti_pty);
	}

	/*
	 * Execute the command.
	 */
	execcmd(tip->ti_cmd, (char **)cp);

	exit(1);
}	/* end of terminal() */



/*
 * Get a command through an icon.
 * This function returns a pointer to the action list corresponding to the
 * chosen icon.
 */

struct actlist *
getcmd(fd, aind)
int	fd;	/* file descriptor for the window */
int	aind;	/* index to list containing choices (among other things) */
{
	char			c;	/* 1-character string */
	Register	int	cnt;	/* read count */
	Register struct	actlist	*alp1;	/* pointer to action list */
	Register struct	actlist	*alp2;	/* pointer into action list */

	alp1 = Glbl.l_act + aind;

restart:
	for ( ; ; ) {
		if ((cnt = sigread(fd, &c, 1)) != 1) {
			if (cnt < 0) {
				exit(1);	/* the window handler has probably disappeared */
			}
			else {
				continue;	/* this should not happen */
			}
		}
		if (c > 0) {
			alp2 = alp1;
			for ( ; ; ) {
				if (alp2->al_code == AL_END) {
					goto restart;
				}
				if (alp2->al_code == AL_CHOICE) {
					if (--c == 0) {
						break;
					}
				}
				alp2++;
			}

			return(Glbl.l_act + (Glbl.l_cho + alp2->al_par)->ci_act);
		}
	}
}	/* end of getcmd() */



/*
 * Display all strings in an action list.
 */

dspstrings(fd, aind)
Register int	fd;		/* file descriptor for window */
int		aind;		/* index to list of actions containing strings */
{
	Register	char	*cp;	/* pointer to string to display */
	Register struct	actlist	*alp;	/* pointer to action list */

	alp = Glbl.l_act + aind;

	while (alp->al_code != AL_END) {

		switch (alp->al_code) {

		case AL_STRING:
			cp = Glbl.l_str + alp->al_par;
			write(fd, cp, strlen(cp));
			break;
		}
		alp++;
	}

	return;
}	/* end of dspstrings() */



/*
 * Display the correct syntax and then exit.
 */

usage()
{
	ewritstr(Msg[LNGCNT*M_SYNTAX+Glbl.language]);
	ewritstr(Glbl.cmdname);
	ewritstr(" [-nm] [<data-file>]\n");

	exit(1);
}	/* end of usage() */



/*
 * First exit window mode, then display an error on the standard error output,
 * and then exit with false status.
 */

errexit(code)
int	code;		/* code of the error message */
{
	/*
	 * The window handler will send a hangup signal, so ignore it.
	 */
	signal(SIGHUP, SIG_IGN);
	iocmd(SUPERCH, (char *)NULL, 0, WIOOFF);
	ewritstr(Glbl.cmdname);
	ewritstr(": ");
	ewritstr(Msg[LNGCNT*code+Glbl.language]);

	exit(1);
}	/* end of errexit() */



/*
 * Write a message to the standard error output.
 */

ewritstr(s)
char	*s;		/* message to write */
{
	write(STDERR, s, strlen(s));

	return;
}	/* end of ewritstr() */



/*
 * Create the window indicated by the number on the given channel. If an
 * alternative file containing the data has been given, first try to load the
 * data from the file.
 * If 'flag' is MENU, the window structure is modified slightly.
 * Returns a non-zero value if we fail, else zero.
 */

int
winsetup(fd, no, flag)
int	fd;		/* file descriptor for the window */
int	no;		/* the number of the window data structure */
int	flag;		/* how to handle the redraw signal */
{
	Register struct	windat	*wdp;	/* pointer to window data */
	Register struct	winitm	*wip;	/* pointer to window item */
	Register	int	rstat;	/* return status */
	short			chsig;
	short			tsig;
	short			ntsig;
	word			box;
	word			wflags;
	char			*rdfdata();

	wip = Glbl.l_win + no;
	if (wip->wi_file < 0 || ((wdp = (struct windat *)rdfdata(wip->wi_file,
	    sizeof(struct windat))) == NULL && (wip->wi_flags & FD_ONLY) == 0)) {
		wdp = &wip->wi_win;
	}
	if (wdp == NULL) {
		return(1);	/* no window data, error */
	}

	if (flag == MENU) {

		/*
		 * Save the parameters that shall be modified.
		 */
		chsig = wdp->wd_chsig;
		tsig = wdp->wd_tsig;
		ntsig = wdp->wd_ntsig;
		box = wdp->wd_box;
		wflags = wdp->wd_flags;

		wdp->wd_tsig = 0;
		wdp->wd_ntsig = 0;
		wdp->wd_box &= ~BX_CLOS;
		wdp->wd_flags |= W_IKYBRD;
		if (wdp->wd_flags & (W_SBMAP | W_STEXT)) {
			wdp->wd_chsig = 0;
		}
		else {
			wdp->wd_chsig = REDRAWSIG;
		}
	}
	rstat = iocmd(fd, (char *)wdp, sizeof(struct windat), WIOCREAT);

	/*
	 * Restore modified parameters.
	 */
	if (flag == MENU) {
		wdp->wd_chsig = chsig;
		wdp->wd_tsig = tsig;
		wdp->wd_ntsig = ntsig;
		wdp->wd_box = box;
		wdp->wd_flags = wflags;
	}

	return(rstat);
}	/* end of winsetup() */



/*
 * This function alters a window using the data indicated by the number. If
 * an alternative file containing the data has been given, it first tries to
 * load the data from the file.
 */

altsetup(fd, no)
int	fd;	/* file descriptor for window */
int	no;	/* window alter data number (index) */
{
	Register struct	altitm	*aip;	/* pointer to alter data item */
	Register struct	waltdat	*adp;	/* pointer to window alter data */
	char			*rdfdata();

	aip = Glbl.l_alt + no;
	if (aip->ai_file < 0 || ((adp = (struct waltdat *)rdfdata(aip->ai_file,
	    sizeof(struct waltdat))) == NULL && (aip->ai_flags & FD_ONLY) == 0)) {
		adp = &aip->ai_alt;
	}
	if (adp != NULL) {
		iocmd(fd, (char *)adp, sizeof(struct waltdat), WIOALTER);
	}

	return;
}	/* end of altsetup() */



/*
 * Change the window flags to the ones indicated by the number. If an
 * alternative file containing the data has been given, first try to load the
 * data from the file.
 * Before the change, the W_IKYBRD flag is always set.
 */

flagsetup(fd, no)
int	fd;		/* file descriptor for the window */
int	no;		/* number of the flags */
{
	Register struct	flgdata	*fdp;	/* pointer to window flags data */
	Register struct	flagitm	*fip;	/* pointer to window flags item */
	Register	word	flags;	/* used to save flags */
	char			*rdfdata();

	fip = Glbl.l_flg + no;
	if (fip->fi_file < 0 || ((fdp = (struct flgdata *)rdfdata(fip->fi_file,
	    sizeof(struct flgdata))) == NULL && (fip->fi_flags & FD_ONLY) == 0)) {
		fdp = &fip->fi_flg;
	}
	if (fdp != NULL) {
		flags = fdp->fl_flags;
		fdp->fl_flags |= W_IKYBRD;
		iocmd(fd, (char *)fdp, sizeof(struct flgdata), WIOFLGS);
		fdp->fl_flags = flags;
	}

	return;
}	/* end of flagsetup() */



/*
 * This function sets up a the window header indicated by the number. If an
 * alternative file containing the data has been given, it first tries to
 * load the data from the file.
 */

hdsetup(fd, no)
int	fd;	/* file descriptor for window */
int	no;	/* header number (index) */
{
	Register struct	headitm	*hip;	/* pointer to header item */
	Register struct	headata	*hdp;	/* pointer to header data */
	char			*rdfdata();

	hip = Glbl.l_hd + no;
	if (hip->hi_file < 0 || ((hdp = (struct headata *)rdfdata(hip->hi_file,
	    sizeof(struct headata))) == NULL && (hip->hi_flags & FD_ONLY) == 0)) {
		hdp = &hip->hi_hd;
	}
	if (hdp != NULL) {
		iocmd(fd, (char *)hdp, sizeof(struct headata), WIOHEAD);
	}

	return;
}	/* end of hdsetup() */



/*
 * Set up the icon indicated by the number. If an alternative file containing
 * the data has been given, first try to load the data from the file.
 * If code is non-zero it is inserted in the icon string. Otherwise the icon
 * string is left unaffected.
 * Returns a non-zero value if we fail, otherwise zero.
 */

int
iconsetup(fd, no, code)
int	fd;		/* file descriptor for the window */
int	no;		/* number of the icon */
int	code;		/* code to insert in icon string */
{
	Register struct	icondat	*idp;	/* pointer to icon data */
	Register struct	iconitm	*iip;	/* pointer to icon item */
	Register	int	rstat;	/* return status */
	char			seq[2];
	char			*rdfdata();

	iip = Glbl.l_icon + no;
	if (iip->ii_file < 0 || ((idp = (struct icondat *)rdfdata(iip->ii_file,
	    sizeof(struct icondat))) == NULL && (iip->ii_flags & FD_ONLY) == 0)) {
		idp = &iip->ii_ic;
	}
	if (idp == NULL) {
		return(1);	/* no data, error */
	}

	if (code != 0) {

		/*
		 * Save parameters to be modified.
		 */
		seq[0] = idp->id_seq[0];
		seq[1] = idp->id_seq[1];

		idp->id_seq[0] = code;
		idp->id_seq[1] = '\0';
	}
	rstat = iocmd(fd, (char *)idp, sizeof(struct icondat), WIOICON);

	/*
	 * Restore modified parameters.
	 */
	if (code != 0) {
		idp->id_seq[0] = seq[0];
		idp->id_seq[1] = seq[1];
	}

	return(rstat);
}	/* end of iconsetup() */



/*
 * This function sets up a new mouse pointer. If an alternative file
 * containing the data has been given, it first tries to load the data
 * from the file.
 */

mpsetup(fd, no)
int	fd;	/* file descriptor for window or "super channel" */
int	no;	/* mouse pointer number (index) */
{
	Register struct	pntitm	*pip;	/* pointer to mouse pointer item */
	Register struct	mousdat	*pdp;	/* pointer to mouse pointer data */
	char			*rdfdata();

	pip = Glbl.l_pnt + no;
	if (pip->pi_file < 0 || ((pdp = (struct mousdat *)rdfdata(pip->pi_file,
	    sizeof(struct mousdat))) == NULL && (pip->pi_flags & FD_ONLY) == 0)) {
		pdp = &pip->pi_pnt;
	}
	if (pdp != NULL) {
		iocmd(fd, (char *)pdp, sizeof(struct mousdat), WIOMPNT);
	}

	return;
}	/* end of mpsetup() */



/*
 * This function sets up a new background pattern. If an alternative file
 * containing the data has been given, it first tries to load the data
 * from the file.
 */

bgsetup(no)
int	no;	/* background pattern number (index) */
{
	Register struct	bgnditm	*bip;	/* pointer to background pattern item */
	Register struct	bgdata	*bdp;	/* pointer to background pattern data */
	char			*rdfdata();

	bip = Glbl.l_bg + no;
	if (bip->bi_file < 0 || ((bdp = (struct bgdata *)rdfdata(bip->bi_file,
	    sizeof(struct bgdata))) == NULL && (bip->bi_flags & FD_ONLY) == 0)) {
		bdp = &bip->bi_bg;
	}
	if (bdp != NULL) {
		iocmd(SUPERCH, (char *)bdp, sizeof(struct bgdata), WIOCHBG);
	}

	return;
}	/* end of bgsetup() */



/*
 * This function sets up the colour map table indicated by the number. If an
 * alternative file containing the data has been given, it first tries to
 * load the data from the file.
 */

cmapsetup(fd, no)
int	fd;	/* file descriptor for window */
int	no;	/* colour map table number (index) */
{
	Register struct	cmapitm	*cip;	/* pointer to colour map table item */
	Register struct	colmap	*cdp;	/* pointer to colour map table data */
	char			*rdfdata();

	cip = Glbl.l_cmap + no;
	if (cip->ci_file < 0 || ((cdp = (struct colmap *)rdfdata(cip->ci_file,
	    sizeof(struct colmap))) == NULL && (cip->ci_flags & FD_ONLY) == 0)) {
		cdp = &cip->ci_map;
	}
	if (cdp != NULL) {
		iocmd(fd, (char *)cdp, sizeof(struct colmap), WIOCMAP);
	}

	return;
}	/* end of cmapsetup() */



/*
 * This function sets up the font map table indicated by the number. If an
 * alternative file containing the data has been given, it first tries to
 * load the data from the file.
 */

fmapsetup(fd, no)
int	fd;	/* file descriptor for window */
int	no;	/* font map table number (index) */
{
	Register struct	fmapitm	*fip;	/* pointer to font map table item */
	Register struct	fontmap	*fdp;	/* pointer to font map table data */
	char			*rdfdata();

	fip = Glbl.l_fmap + no;
	if (fip->fi_file < 0 || ((fdp = (struct fontmap *)rdfdata(fip->fi_file,
	    sizeof(struct fontmap))) == NULL && (fip->fi_flags & FD_ONLY) == 0)) {
		fdp = &fip->fi_map;
	}
	if (fdp != NULL) {
		iocmd(fd, (char *)fdp, sizeof(struct fontmap), WIOFMAP);
	}

	return;
}	/* end of fmapsetup() */



/*
 * This function sets up the palette table indicated by the number. If an
 * alternative file containing the data has been given, it first tries to
 * load the data from the file.
 */

palsetup(fd, no)
int	fd;	/* file descriptor for window */
int	no;	/* palette table number (index) */
{
	Register struct	  palitm *pip;	/* pointer to palette table item */
	Register unsigned char	 *pdp;	/* pointer to palette table data */
	char			 *rdfdata();

	pip = Glbl.l_pal + no;
	if (pip->pi_file < 0 || ((pdp = (unsigned char *)rdfdata(pip->pi_file,
	    3 * 256 * sizeof(unsigned char))) == NULL && (pip->pi_flags & FD_ONLY) == 0)) {
		pdp = &pip->pi_tbl[0];
	}
	if (pdp != NULL) {
		iocmd(fd, (char *)pdp, 3 * 256 * sizeof(unsigned char), WIOWPAL);
	}

	return;
}	/* end of palsetup() */



/*
 * Execute the command indicated by the index to the argument index array.
 * If we fail, exit with false status.
 */

execcmd(cind, envp)
int	cind;		/* number of the command */
char	**envp;		/* pointer to environment */
{
	Register int	*ip1;	/* pointer to indices */
	Register int	*ip2;	/* pointer to indices */
	Register char	**argp1;/* pointer to computed argument pointers */
	Register char	**argp2;/* pointer to computed argument pointers */
	extern	 char	**environ;
	char		*sbrk();

	ip1 = ip2 = Glbl.l_ind + cind;
	while (*ip2++ >= 0)
		;
	if ((int)(argp1 = argp2 = (char **)sbrk((ip2 - ip1) * sizeof(char *))) != -1) {
		while (*ip1 >= 0) {
			*argp2++ = Glbl.l_str + *ip1++;
		}
		*argp2 = NULL;
		environ = envp;
		execvp(*argp1, argp1 + 1);
	}

	/*
	 * We failed to execute.
	 */
	return;
}	/* end of execcmd() */



/*
 * Set up the environment.
 */

char **
envsetup(aind)
int	aind;	/* index into action list */
{
	Register struct	actlist	*alp;		/* pointer to action list */
	Register	char	**pp1;
	Register	char	**pp2;
	Register	char	**pp3;
	extern		char	**environ;	/* pointer to old environment */
	Register	int	cnt;		/* to keep track of allocated environment */
	char		*sbrk();

	alp = Glbl.l_act + aind;

	/*
	 * First find out the number of variables in the environment.
	 */
	pp1 = pp2 = environ;
	cnt = 0;
	do {
		cnt++;
	} while (*pp1++ != NULL);

	/*
	 * Allocate memory to hold the new environment.
	 */
	if ((int)(pp1 = pp3 = (char **)sbrk((cnt + 20) * sizeof(char *))) == -1) {
		return(pp2);
	}

	/*
	 * Copy the environment pointers to the new area.
	 */
	while ((*pp1++ = *pp2++) != NULL)
		;

	/*
	 * Now replace or add the new variables.
	 */
	cnt = 20;
	while (alp->al_code != AL_END) {

		switch (alp->al_code) {

		case AL_ENV:
			cnt = insenv(alp->al_par, pp3, cnt);
			break;
		}

		if (cnt < 0) {

			/*
			 * Out of memory, use the original environment
			 * instead.
			 */
			return(environ);
		}

		/*
		 * Next element in action list.
		 */
		alp++;
	}

	return(pp3);
}	/* end of envsetup() */



/*
 * Insert all the variables in an array into the new environment.
 */

int
insenv(eind, envp, cnt)
int		eind;	/* index to the environment index array */
char		**envp;	/* pointer to environment to modify */
Register int	cnt;	/* number of elements left in array */
{
	Register char	*cp1;		/* pointer to new environment variable */
	Register char	**cpp2;		/* pointer into new environment */
	Register char	*cp;		/* temporary */
	Register int	*ip;		/* pointer to environment indices */
	char		*sbrk();

	ip = Glbl.l_ind + eind;
	while (*ip >= 0) {
		cp1 = Glbl.l_str + *ip++;
		cpp2 = envp;
		while ((cp = *cpp2) != NULL) {
			if (eqcompar(cp1, cp) == 0) {
				break;		/* hit */
			}
			cpp2++;
		}

		/*
		 * Add or insert the new variable.
		 */
		*cpp2 = cp1;
		if (cp == NULL) {
			if (--cnt <= 0) {

				/*
				 * We must allocate more memory for the array.
				 */
				if ((int)sbrk(20 * sizeof(char *)) == -1) {
					return(-1);
				}
				cnt = 20 - 1;
			}
			*(cpp2 + 1) = NULL;
		}
	}

	return(cnt);
}	/* end of insenv() */



/*
 * Check if two strings are equal up to and including an equal sign.
 */

int
eqcompar(cp1, cp2)
Register char	*cp1;		/* pointer to strings to compare */
Register char	*cp2;
{
	while (*cp1 != '\0' && *cp2 != '\0' && *cp1 == *cp2 && *cp1 != '=') {
		cp1++;
		cp2++;
	}

	return(*cp1 - *cp2);
}	/* end of eqcompar() */



/*
 * This funtion tries to load a data item from file. If it succeed a pointer
 * to the read data is returned, otherwise a NULL pointer.
 */

char *
rdfdata(sind, size)
int	sind;		/* index to filename */
int	size;		/* size of the data to read */
{
	Register	char	*cp;	/* pointer to read data */
	Register	int	fd;	/* file descriptor */
	union	temp {
		struct	 windat	 b1;
		struct	 waltdat b2;
		struct	 flgdata b3;
		struct	 headata b4;
		struct	 icondat b5;
		struct	 mousdat b6;
		struct	 bgdata	 b7;
		struct	 colmap	 b8;
		struct	 fontmap b9;
		unsigned char	 b10[3*256];
	};
	static	char	buf[sizeof(union temp)+2];	/* read buffer */

	cp = NULL;
	if ((fd = open(Glbl.l_str + sind, 0)) >= 0) {
		if (sigread(fd, &buf[0], size + 2) == size) {
			cp = &buf[0];
		}
		close(fd);
	}

	return(cp);
}	/* end of rdfdata() */



/*
 * Execute the specified I/O control command. This function's only purpose is
 * to save space.
 */

int
iocmd(fd, p, size, cmd)
int	fd;		/* file descriptor of window or "super" channel */
char	*p;		/* pointer to structure */
int	size;		/* size of structure */
int	cmd;		/* I/O control command to execute */
{
	return(dnix(F_IOCR, fd, p, size, cmd, 0, 0, 0));
}	/* end of iocmd() */



/*
 * This function is equivalent to the read() UNIX request, except that it
 * retries until it does not get interrupted by a signal.
 */

int
sigread(fd, bp, bc)
int	fd;		/* file descriptor */
char	*bp;		/* pointer to read buffer */
int	bc;		/* number of characters to read */
{
	int		cnt;		/* read count */
	extern	int	errno;

	while ((cnt = read(fd, bp, bc)) < 0 && errno == EINTR)
		;

	return(cnt);
}	/* end of sigread() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	_exit(estat);
}	/* end of exit() */
