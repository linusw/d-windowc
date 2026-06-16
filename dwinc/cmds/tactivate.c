/* tactivate.c */

/*
 * This command activates the terminal mode of the D-WindowC window handler.
 * The syntax is:
 *
 *	tactivate [command]
 *
 * where command is the command to be executed (sh is the default).
 */

/* 1986-02-25, Peter Andersson, Dataindustrier DIAB AB */



#include	<stdio.h>
#include	<signal.h>
#include	<fcntl.h>
#ifndef F_SETCT
#define		F_SETCT		97	/* this is a DIAB feature */
#endif  F_SETCT
#include	<dnix/fcodes.h>
#include	<dwincmac.h>

#define		STDIN		0
#define		STDOUT		1
#define		STDERR		2

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * The main function.
 */

main(argc, argv)
int		argc;		/* number of arguments */
Register char	**argv;		/* pointer to the arguments */
{
	Register int	i;		/* loop index */
	Register char	*mntname;	/* name of handler mount file */
	static	 char	*dfltcmd[] = { "sh", NULL };
	char		*getenv();
	extern	int	errno;

	terminate();		/* catch the terminate signal */

	/*
	 * Fork and wait until the child signals that it is ready.
	 */
	if ((i = fork()) != 0) {
		if (i > 0) {
			pause();
		}
		_exit(0);
	}

	if ((mntname = getenv("WINMNT")) == NULL) {
		error("tactivate: no WINMNT environment variable\n");
	}
	if (WINTEST(STDIN) == 0) {
		error("tactivate: handler already in window mode\n");
	}

	/*
	 * Change process group.
	 */
	setpgrp();

	/*
	 * Enable the terminal mode.
	 */
	close(STDIN);
	if (open(mntname, 2) != STDIN) {
		error("tactivate: failed to activate terminal mode\n");
	}

	/*
	 * Close all channels except STDIN and do two dup's to create standard
	 * output and standard error output.
	 */
	for (i = STDIN + 1 ; i < _NFILE ; i++) {
		close(i);
	}
	dup(STDIN);
	dup(STDIN);

	/*
	 * Set up a new controlling terminal.
	 */
	if (fcntl(0, F_SETCT, 0) < 0) {
		error("tactivate: failed to set up a new controlling terminal\n");
	}

	/*
	 * Determine the command to execute.
	 */
	if (argc <= 1) {
		argv = dfltcmd;		/* use default command */
	}
	else {
		argv++;
	}

	/*
	 * Set all signals to default.
	 */
	for (i = 1 ; i < NSIG ; i++) {
		signal(i, SIG_DFL);
	}

	/*
	 * Execute the desired command.
	 */
	ppkill();
	execvp(*argv, argv);

	/*
	 * The execution failed.
	 */
	mntname = "tactivate: cannot execute command\n";
	write(2, mntname, strlen(mntname));
	sleep(3);

	_exit(1);
}	/* end of main() */



/*
 * Display an error message on the standard output and then exit.
 */

error(s)
char	*s;
{
	write(STDERR, s, strlen(s));
	exit(1);
}	/* error() */



/*
 * Avoid a lot of extra code being loaded from the C library.
 */

exit(estat)
int	estat;		/* exit status */
{
	ppkill();
	_exit(estat);
}	/* end of exit() */



/*
 * Come here when the terminate signal is received.
 */

terminate()
{
	signal(SIGTERM, terminate);
	return;
}	/* end of terminate() */



/*
 * Send the terminate signal to the parent process until it dies.
 */

ppkill()
{
	int	ppid;	/* parent process id */

	ppid = getppid();
	while (kill(ppid, 0) == 0) {
		kill(ppid, SIGTERM);
	}

	return;
}	/* end of ppkill() */
