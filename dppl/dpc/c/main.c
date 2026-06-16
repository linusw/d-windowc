/* main.c */

/*
 * This file contains the main function and functions used to display error
 * messages for the DPPL compiler.
 */

/* 1985-12-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	main()
 *	errout()
 *	errline()
 *	errnmline()
 *	dpcerr()
 *	warning()
 *	fwarning()
 *	fileline()
 *	inttoasc()
 *	initcompile()
 *	fpetrap()
 */


#define		MAIN	/* */

#include	<signal.h>
#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"
#include	"parser.h"
#include	"../h/rword.h"

#ifdef NOREGS
#define Register
#else
#define Register register
#endif NOREGS



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	Register int	estatus;	/* exit status */
	Register char	*cp;
	Register char	*cpstart;

	estatus = 0;
	Progname = *argv;

	while ((Filename = cpstart = cp = *++argv) != NULL) {
		while (*cp != '\0') {
			if (*cp == '/') {
				cpstart = cp + 1;
			}
			cp++;
		}
		if (cp - cpstart < 4 || *(cp - 1) != 'p' || *(cp - 2) != 'd' || *(cp - 3) != '.') {
			fwarning("illegal file name");
			estatus++;
		}
		else if (openifile() != OK) {
			fwarning("cannot open");
			estatus++;
		}
		else {
			initcompile();		/* init for compilation */
			if (yyparse() == 0 && Errflag == 0) {
				if (Etmpstack > Estack) {
					Estack = Etmpstack;
				}
				if (Letmpstack > Lestack) {
					Lestack = Letmpstack;
				}
				makeobj();
			}
			closifile();
			estatus += Errflag;
		}
	}

	exit(estatus);
}	/* end of main() */



/*
 * Display the name of the compiler followed by the given string and the
 * terminate with error status.
 */

errout(s)
char	*s;
{
	errdisplay(Progname);
	errdisplay(": ");
	errdisplay(s);
	errdisplay("\n");
	terminate(ERROR);
}	/* end of errout() */



/*
 * Display the filename of the input file followed by the line number and
 * the string pointed to by the argument.
 * Also set the global error flag.
 */

errline(s)
char	*s;
{
	fileline();
	errdisplay(s);
	errdisplay("\n");
	Errflag = YES;

	return;
}	/* end of errline() */



/*
 * Display the name of the input file and the line number followed by an
 * identifier name and a message.
 * Also set the global error flag.
 */

errnmline(s, idname)
char	*s;		/* the message */
char	*idname;	/* the identifier name */
{
	fileline();
	errdisplay("'");
	errdisplay(idname);
	errdisplay("' ");
	errdisplay(s);
	errdisplay("\n");
	Errflag = YES;

	return;
}	/* end of errnmline() */



/*
 * Display the name of the file currently being processed followed by the
 * string pointed to by the first argument and then the second argument inside
 * apostrophes.
 * Also set the global error flag.
 */

dpcerr(s1, s2)
char	*s1;
char	*s2;
{
	warning(s1, s2);
	Errflag = YES;

	return;
}	/* end of dpcerr() */



/*
 * As dcperr() but the global error flag is not set.
 */

warning(s1,s2)
char	*s1;
char	*s2;
{
	errdisplay(Filename);
	errdisplay(": ");
	errdisplay(s1);
	errdisplay(" '");
	errdisplay(s2);
	errdisplay("'\n");

	return;
}	/* end of warning() */



/*
 * As warning() but only the filename and a string is displayed.
 */

fwarning(s)
char	*s;
{
	errdisplay(Filename);
	errdisplay(": ");
	errdisplay(s);
	errdisplay("\n");

	return;
}	/* end of fwarning() */



/*
 * Display the name of the input file followed by the line number.
 */

fileline()
{
	char	*inttoasc();

	errdisplay(Filename);
	errdisplay(", line ");
	errdisplay(inttoasc(Lineno));
	errdisplay(": ");

	return;
}	/* end of fileline() */



/*
 * Convert an integer to ASCII.
 */

char *
inttoasc(val)
Register int	val;		/* integer to convert */
{
	static	 char	tmpbuf[16];	/* conversion buffer */
	Register char	*tmpcp;		/* pointer into tmpbuf[] */

	tmpcp = &tmpbuf[15];
	do {
		*--tmpcp = val % 10 + '0';
	} while ((val /= 10) > 0);

	return(tmpcp);
}	/* end of inttoasc() */



/*
 * Initialize everything before compile a new source file.
 */

initcompile()
{
	Register struct	symbst	**sympp;
	Register struct	rwordst	*rwp;
	Register	int	cnt;

	sympp = &Hashvect[0];
	cnt = HASHTABSIZE;
	do {
		*sympp++ = NULL;
	} while (--cnt > 0);

	Errflag = NO;
	Symbsavp = NULL;
	Loclstp = NULL;
	Ipcleft = 0;
	Ipclastp = NULL;
	Ipcindex = 0;
	Opcodep = NULL;
	Constcnt = 0;
	Cblkp = NULL;
	Cblkleft = 0;
	Strindex = 0;
	Sblkp = NULL;
	Sblkleft = 0;
	Inindex = 0;
	Outindex = 0;
	Loopdepth = 0;
	Estack = 0;
	Etmpstack = 0;
	Lestack = 0;
	Letmpstack = 0;
	Svalargs = 0;
	Lineno = 1;

	/*
	 * Initialize the memory allocation routines.
	 */
	resetmem();

	/*
	 * Install all the reserved words into the symbol table.
	 */
	rwp = &Rwords[0];
	while (rwp->rw_name != NULL) {
		insrword(rwp->rw_name, rwp->rw_code);
		rwp++;
	}

	return;
}	/* end of initcompile() */



/*
 * Signal trap function used to catch floating point exceptions when doing
 * float calculations.
 */

fpetrap()
{
	Fperrflg = ERROR;
	signal(SIGFPE, fpetrap);

	return;
}	/* end of fpetrap() */
