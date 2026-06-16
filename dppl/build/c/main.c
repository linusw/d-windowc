/* main.c */

/*
 * This file contains the main function, functions to load the specified
 * object code files, and some function used to display errors during start
 * up for the Interactive Picture Building program.
 */

/* 1986-04-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	main()
 *	loadfile()
 *	adjindices()
 *	adjtexpr()
 *	adjexpr()
 *	concat()
 *	stblfix()
 *	readchar()
 *	read1char()
 *	memerr()
 *	symberr()
 *	usage()
 *	fnerrex()
 *	fnerror()
 *	errdisp()
 *	termtrap()
 *	exit()
 */

#define		MAIN	/* */

#include	<errno.h>
#include	<signal.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<dwinc.h>
#include	<picture.h>
#include	"../h/display.h"
#include	"../h/draw.h"
#include	"../h/icon.h"
#include	"../h/defs.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


/*
 * Global variables local to this file.
 */
static	struct	termio	Ttysav;		/* used to save tty parameters */
static	int		Tsavflg = NO;	/* tty parameters save flag */



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	Register char	*cp;	/* used to decode the arguments */
	Register char	**ap1;	/* used to decode the arguments */
	Register char	**ap2;	/* used to decode the arguments */
	Register int	i;	/* counter */
	Register int	eflg;	/* error flag */
	Register int	tmp;	/* temporary */
	Register int	wflg;	/* open window flag */
	struct	 termio	td;	/* used to set up tty driver appropriately */
	char		*m_alloc();
	char		*m_find();
	int		termtrap();

	eflg = OK;
	wflg = NO;
	Progname = *argv;

	/*
	 * Decode the arguments.
	 */
	ap1 = argv;
	ap2 = ap1 + 1;
	while ((cp = *++ap1) != NULL) {
		if (*cp == '-') {
			while (*++cp != '\0') {

				switch (*cp) {

				case 'w':	/* open window option */
					wflg = YES;
					break;

				default:
					usage();
				}
			}
		}
		else {
			*ap2++ = cp;
			while (*cp != '\0') {
				cp++;
			}
			if (cp - *ap1 < 4 || *(cp - 1) != 'o' || *(cp - 2) != 'd' || *(cp - 3) != '.') {
				fnerror(*ap1, "illegal file name\n");
				eflg = ERROR;
			}
		}
	}
	if (eflg != OK) {
		exit(1);
	}
	*ap2 = NULL;
	ap2 = argv + 1;
	if (*ap2 == NULL) {
		fnerrex(Progname, "no picture libraries given\n");
	}

	/*
	 * Initialize the MMR.
	 */
	if (m_init(MR_COUNT) != 0) {
		memerr();	/* failed */
	}

	/*
	 * Initialize the Picture Object Code Interpreter.
	 */
	oi_init(CMAPSZ, FMAPSZ);

	/*
	 * Load all the specified files.
	 */
	Pcodsz = 0;
	Stblsz = 0;
	Constsz = 0;
	Strsz = 0;
	Astksz = 0;
	Lstksz = 0;
	Svalsz = 0;
	while (*ap2 != NULL) {
		if ((i = open(*ap2, 0)) < 0) {
			fnerrex(*ap2, "cannot open\n");
		}
		if (loadfile(i) != OK) {
			fnerrex(*ap2, "illegal format\n");
		}
		close(i);
		ap2++;

	}
	Spblksz = sizeof(struct strpr) + Svalsz * sizeof(double);

	/*
	 * Concatenate the loaded parts.
	 */
	concat();

	/*
	 * Check and fix the concatenated symbol table.
	 */
	if (stblfix() != OK) {
		exit(1);		/* error */
	}

	/*
	 * Allocate space for the work areas needed to interprete the
	 * code and for an array holding the primitive count for all
	 * the subpictures.
	 */
	if (m_alloc((long)(Lvarsz * sizeof(double)), MR_LVAR, 0) == NULL ||
	    m_alloc((long)(Astksz * sizeof(double)), MR_ASTK, 0) == NULL ||
	    m_alloc((long)(Lstksz * sizeof(char)), MR_LSTK, 0) == NULL ||
	    m_alloc((long)(Svalsz * sizeof(double)), MR_SVAL, 0) == NULL) {
		memerr();
	}

	/*
	 * Interprete all the sub-pictures so we can display them.
	 */
	cp = m_find(MR_STBL, 0);
	i = Stblsz;
	do {
		if (((struct symbst *)cp)->s_id >= 0) {

			/*
			 * Found a sub-picture.
			 */
			if ((tmp = intpict((struct symbst *)cp, XSUBPSZ, YSUBPSZ,
			     ((struct symbst *)cp)->s_id, 0)) != OK) {
				eflg = ERROR;

				switch (tmp) {

				case MEMERR:	/* failed to allocate memory */
					memerr();
					break;

				case RECURERR:	/* sub-picture is recursive */
					symberr(&((struct symbst *)cp)->s_name[0], "is recursive\n");
					break;

				case FLOATERR:	/* floating point error */
					symberr(&((struct symbst *)cp)->s_name[0], "floating point error\n");
					break;

				case LOOPERR:	/* infinite loop */
					symberr(&((struct symbst *)cp)->s_name[0], "infinite loop\n");
					break;
				}

			}
		}
		cp += sizeof(struct symbst);
	} while (--i > 0);
	if (eflg != OK) {
		exit(1);	/* error */
	}

	/*
	 * If desired, open the main window.
	 */
	if (wflg != NO) {
		mainwin();
	}

	/*
	 * Get the foreground and background colours of the window.
	 */
	getwcols();

	/*
	 * Exit in a controlled manner if the terminate signal is received.
	 */
	signal(SIGTERM, termtrap);

	/*
	 * Set up the terminal driver in an appropriate way.
	 */
	ioctl(STDIN, TCGETA, &Ttysav);
	Tsavflg = YES;
	td.c_iflag = IGNBRK;
	td.c_oflag = 0;
	td.c_lflag = 0;
	td.c_cflag = HUPCL | CS8;
	td.c_line = 0;
	for (i = 0 ; i < NCC ; i++) {
		td.c_cc[i] = '\0';
	}
	ioctl(STDIN, TCSETAF, &td);

	/*
	 * Initialize some things.
	 */
	Primcol = Fcol;
	Drwbcol = Bcol;
	Pictpos = 0;
	Objcnt = 0;
	Pictobjid = -1;
	Strindex = 0;

	/*
	 * Get data about the current font.
	 */
	fontdata(&Primfont);

	/*
	 * Draw the layout of the main window.
	 */
	mlayout();

	/*
	 * Display the subpictures in the Picture Menu.
	 */
	dsppmenu();

	/*
	 * Set up all the icons in the main window.
	 */
	mainicons();

	/*
	 * Request a mouse report.
	 */
	write(STDOUT, WMBUTSTR, WMBUTLEN);

	/*
	 * Wait for input.
	 */
	for ( ; ; ) {
		i = readchar();
		if (i == ESC) {

			/*
			 * It may be a mouse report sequence.
			 */
			if ((i = pbuild()) < 0) {

				/*
				 * Request a new mouse report.
				 */
				write(STDOUT, WMBUTSTR, WMBUTLEN);
				continue;
			}
		}
		if (ICONTEST(i)) {

			/*
			 * An icon has been used.
			 */
			iconinp(i);
		}
	}
}	/* end of main() */



/*
 * Load one Picture Object Code file. Adjust all indices. ERROR is returned if
 * we fail, otherwise OK.
 */

static int
loadfile(fd)
int	fd;		/* file descriptor for file */
{
	Register int	size;		/* size of part to load */
	Register char	*p;		/* pointer to area to load to */
	Register ipc	*codep;		/* pointer to last loaded pseudo code part */
	Register int	poffs;		/* index to last loaded pseudo code part */
	Register int	soffs;		/* index to last loaded symbol table part */
	dpohead		head;		/* used to read file header */
	char		*m_alloc();

	/*
	 * First read the file header.
	 */
	if (read(fd, (char *)&head, sizeof(dpohead)) != sizeof(dpohead) ||
	    head.oh_magic != O_MAGIC || head.oh_psz <= 0 || head.oh_ssz < 0 ||
	    head.oh_csz < 0 || head.oh_str < 0 || head.oh_assz < 0 ||
	    head.oh_lssz < 0 || head.oh_sargs < 0) {
		return(ERROR);		/* illegal format */
	}

	/*
	 * Adjust the maximal sizes of the arithmetic and logical expression
	 * stacks and the string values temporary buffer.
	 */
	if (head.oh_assz > Astksz) {
		Astksz = head.oh_assz;
	}
	if (head.oh_lssz > Lstksz) {
		Lstksz = head.oh_lssz;
	}
	if (head.oh_sargs > Svalsz) {
		Svalsz = head.oh_sargs;
	}

	/*
	 * Load the pseudo code part of the file.
	 */
	size = head.oh_psz * sizeof(ipc);
	if ((p = m_alloc((long)(sizeof(int) + size), MR_PCODE, 1)) == NULL) {
		memerr();
	}
	poffs = Pcodsz;		/* save index to start of pseudo code */
	Pcodsz += *((int *)p) = head.oh_psz - 1;
	p += sizeof(int);
	codep = (ipc *)p;	/* save pointer to start of pseudo code */
	if (read(fd, p, size) != size) {
		return(ERROR);
	}

	/*
	 * Load the symbol table part of the file.
	 */
	size = head.oh_ssz * sizeof(struct symbst);
	if ((p = m_alloc((long)(sizeof(int) + size), MR_STBL, 1)) == NULL) {
		memerr();
	}
	soffs = Stblsz;		/* save index to start of symbol table part */
	Stblsz += *((int *)p) = head.oh_ssz;
	p += sizeof(int);
	if (read(fd, p, size) != size) {
		return(ERROR);
	}

	/*
	 * Adjust all indices in the pseudo code into the symbol, constant,
	 * and string tables.
	 */
	adjindices(codep, soffs, Constsz, Strsz, (struct symbst *)p);

	/*
	 * Adjust indices into the pseudo code.
	 */
	size = head.oh_ssz;
	while (--size >= 0) {
		((struct symbst *)p)->s_prog += poffs;
		p += sizeof(struct symbst);
	}

	/*
	 * Load the constant table part.
	 */
	size = head.oh_csz * sizeof(double);
	if ((p = m_alloc((long)(sizeof(int) + size), MR_CONST, 1)) == NULL) {
		memerr();
	}
	Constsz += *((int *)p) = head.oh_csz;
	if (read(fd, p + sizeof(int), size) != size) {
		return(ERROR);
	}

	/*
	 * Load the string table part.
	 */
	size = head.oh_str * sizeof(char);
	if ((p = m_alloc((long)(sizeof(int) + size + 2), MR_STRT, 1)) == NULL) {
		memerr();
	}
	Strsz += *((int *)p) = size;
	if (read(fd, p + sizeof(int), size + 2) != size) {
		return(ERROR);
	}

	return(OK);
}	/* end of loadfile() */



/*
 * Adjust all indices into the symbol and constant tables.
 */

static
adjindices(codep, soffs, coffs, stroffs, symbp)
Register	ipc	*codep;	/* index to start of pseudo code to adjust */
Register	int	soffs;	/* what to add to symbol table indices */
Register	int	coffs;	/* what to add to constant table indices */
int			stroffs;/* what to add to string indices */
Register struct	symbst	*symbp;	/* pointer to start of symbol table for this part */
{
	Register int	cnt;
	Register ipc	code;		/* save of pseudo code */
	ipc		*adjexpr();
	ipc		*adjtexpr();

	while (*codep != C_PROGEND) {
		code = *codep++;
		*codep++ += soffs;
		while (*codep == C_LOGIN || *codep == C_LOGOUT || *codep == C_DESCR) {
			if (*codep != C_DESCR) {
				*(codep + 1) += coffs;
				*(codep + 2) += coffs;
				codep += 3;
			}
			else {
				*(codep + 2) += stroffs;
				*(codep + 4) += coffs;
				codep += 5;
			}
		}

		switch (code) {

		case C_PICTURE:		/* picture declaration */
			while (*codep != C_END) {

				switch (*codep++) {

				case C_ASSIGN:		/* assignment */
					codep = adjexpr(codep + 1, coffs);
					break;

				case C_IFGOTO:
					codep++;

				case C_TSTFALSE:	/* test expression */
					codep = adjtexpr(codep + 1, coffs);
					break;

				case C_GOTO:		/* goto */
					codep++;
					break;

				case C_REFER:		/* picture reference */
					cnt = (symbp + *codep)->s_args;
					*codep++ += soffs;
					while (--cnt >= 0) {
						codep = adjexpr(codep, coffs);
					}
					code = *codep++;
					if (code & PF_POS) {
						cnt = 4;
						if (code & PF_TILT) {
							cnt++;
						}
						do {
							codep = adjexpr(codep, coffs);
						} while (--cnt > 0);
					}
					break;
				}
			}
			codep++;
			break;

		case C_DOT:		/* dot primitive */
		case C_PAINT:		/* paint primitive */
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs);
			break;

		case C_LINE:		/* line primitive */
		case C_BOX:		/* box primitive */
		case C_FILLBOX:		/* fillbox primitive */
		case C_ELLIPSE:		/* ellipse primitive */
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs);
			break;

		case C_STRING:		/* string primitive */
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs) + 1;
			codep = adjexpr(codep, coffs);
			codep = adjexpr(codep, coffs);
			*codep++ += stroffs;	/* adjust string index */
			cnt = *codep++;
			while (--cnt >= 0) {
				codep = adjexpr(codep, coffs);
			}
			break;
		}
	}

	return;
}	/* end of adjindices() */



/*
 * Adjust all constant indices in a logical test expression.
 */

static ipc *
adjtexpr(codep, coffs)
Register ipc	*codep;		/* pointer to expression */
Register int	coffs;		/* what to add to the indices */
{
	ipc	*adjexpr();

	while (*codep != C_END) {

		switch (*codep) {

		case C_CONST:
		case C_VAR:
		case C_EXPR:
			codep = adjexpr(codep, coffs);
			break;

		default:
			codep++;	/* skip operator */
			break;
		}
	}

	return(codep + 1);
}	/* end of adjtexpr() */



/*
 * Adjust all indices to constants in an arithmetic expression.
 */

static ipc *
adjexpr(codep, coffs)
Register ipc	*codep;		/* pointer to expression */
Register int	coffs;		/* what to add to the indices */
{
	switch (*codep++) {

	case C_VAR:
		break;

	case C_CONST:
		*codep += coffs;
		break;

	case C_EXPR:
		while (*codep != C_END) {

			switch (*codep++) {

			case C_VAR:
				codep++;
				break;

			case C_CONST:
				*codep++ += coffs;
				break;

			case C_ADD:	/* addition */
			case C_SUB:	/* subtraction */
			case C_MUL:	/* multiplication */
			case C_DIV:	/* division */
			case C_EXP:	/* power */
			case C_UMINUS:	/* unary minus */
				break;

			case C_IFUNC:	/* built in function */
				codep++;
				break;
			}
		}
		break;
	}

	return(codep + 1);
}	/* end of adjexpr() */



/*
 * This function concatenates the "types" of different files to one part for
 * each "type".
 */

static
concat()
{
	Register char	*sp2;	/* source pointer */
	Register char	*dp;	/* destination pointer */
	Register int	size2;	/* size */
	Register char	*sp;	/* start of each source block */
	Register int	size;	/* size of each type */
	char		*m_alloc();
	char		*m_find();
	char		*m_fnext();

	/*
	 * Concatenate the pseudo code parts.
	 */
	size = Pcodsz;
	if ((dp = m_alloc((long)((size + 1) * sizeof(ipc)), MR_PCODE, 0)) == NULL) {
		memerr();
	}
	sp = m_find(MR_PCODE, 1);
	while (size > 0) {
		sp2 = sp + sizeof(int);
		size2 = *((int *)sp);
		size -= size2;
		size2 *= sizeof(ipc);
		while (--size2 >= 0) {
			*dp++ = *sp2++;
		}
		sp = m_fnext(sp);
	}
	*((ipc *)dp) = C_PROGEND;	/* insert end of program code */
	m_free(MR_PCODE, 1);

	/*
	 * Concatenate the symbol table parts.
	 */
	size = Stblsz;
	if ((dp = m_alloc((long)(size * sizeof(struct symbst)), MR_STBL, 0)) == NULL) {
		memerr();
	}
	sp = m_find(MR_STBL, 1);
	while (size > 0) {
		sp2 = sp + sizeof(int);
		size2 = *((int *)sp);
		size -= size2;
		size2 *= sizeof(struct symbst);
		while (--size2 >= 0) {
			*dp++ = *sp2++;
		}
		sp = m_fnext(sp);
	}
	m_free(MR_STBL, 1);

	/*
	 * Concatenate the constant table parts.
	 */
	size = Constsz;
	if ((dp = m_alloc((long)(size * sizeof(double)), MR_CONST, 0)) == NULL) {
		memerr();
	}
	sp = m_find(MR_CONST, 1);
	while (size > 0) {
		sp2 = sp + sizeof(int);
		size2 = *((int *)sp);
		size -= size2;
		size2 *= sizeof(double);
		while (--size2 >= 0) {
			*dp++ = *sp2++;
		}
		sp = m_fnext(sp);
	}
	m_free(MR_CONST, 1);

	/*
	 * Concatenate the string table parts.
	 */
	size = Strsz;
	if ((dp = m_alloc((long)(size * sizeof(char)), MR_STRT, 0)) == NULL) {
		memerr();
	}
	sp = m_find(MR_STRT, 1);
	while (size > 0) {
		sp2 = sp + sizeof(int);
		size2 = *((int *)sp);
		size -= size2;
		size2 *= sizeof(char);
		while (--size2 >= 0) {
			*dp++ = *sp2++;
		}
		sp = m_fnext(sp);
	}
	m_free(MR_STRT, 1);

	/*
	 * Compress memory.
	 */
	m_compress();

	return;
}	/* end of concat() */



/*
 * This function fixes a new symbol table from the tables obtained from the
 * different files. It checks that no symbols are multiple defined and that
 * all symbols are defined. Lastly it marks all symbol table entries that are
 * used, computes indices to the local variables area for each picture, and
 * computes the total size of the local variables area.
 */

static int
stblfix()
{
	Register struct	symbst	*symp1;		/* pointer into symbol table */
	Register struct	symbst	*symp2;		/* pointer into symbol table */
	Register	int	cnt1;		/* size of symbol table */
	Register	int	cnt2;		/* size of symbol table */
	Register	int	errflag;	/* error flag */
	Register struct	symbst	*symp;		/* pointer to start of symbol table */
	char			*m_find();

	errflag = OK;
	symp = symp1 = (struct symbst *)m_find(MR_STBL, 0);
	cnt1 = Stblsz;
	while (--cnt1 >= 0) {
		if (symp1->s_decl > 0) {
			if ((symp1->s_type & F_LOCAL) == 0) {

				/*
				 * Check if the symbol is multiple defined.
				 */
				symp2 = symp1 + 1;
				cnt2 = cnt1;
				while (--cnt2 >= 0) {
					if (symp2->s_decl > 0 && (symp2->s_type & F_LOCAL) == 0 &&
					    strcmp(&symp1->s_name[0], &symp2->s_name[0]) == 0) {
						symberr(&symp1->s_name[0], "multiple defined");
						errflag = ERROR;
					}
					symp2++;
				}
			}
		}
		else {

			/*
			 * Try to find the declaration of the picture.
			 */
			symp2 = symp;
			cnt2 = Stblsz;
			symp1->s_next = symp1;
			while (--cnt2 >= 0) {
				if (strcmp(&symp1->s_name[0], &symp2->s_name[0]) == 0) {
					if (symp1->s_args != symp2->s_args &&
					    symp1->s_args >= 0 && symp2->s_args >= 0) {
						symberr(&symp1->s_name[0], "variable number of argumets");
						errflag = ERROR;
					}
					if (symp2->s_decl > 0) {
						if ((symp2->s_type & F_LOCAL) == 0) {
							symp1->s_next = symp2;
							break;
						}
					}
					else if (symp2 < symp1->s_next) {
						symp1->s_next = symp2;
					}
				}
				symp2++;
			}
			if (symp1->s_next->s_decl == 0) {

				/*
				 * The symbol is undefined.
				 */
				symberr(&symp1->s_name[0], "undefined");
				errflag = ERROR;
			}
		}
		symp1++;
	}

	/*
	 * Mark all symbol table entries which are used and if they are non-
	 * local, give them an id.
	 * Also compute indices to the local variables area for each picture
	 * and the total size of the local variables area.
	 */
	symp1 = symp;
	cnt1 = Stblsz;
	cnt2 = 0;
	Pictcnt = 0;
	while (--cnt1 >= 0) {
		if (symp1->s_decl > 0 || symp1->s_next == symp1) {
			symp1->s_id = USED;
			if ((symp1->s_type & F_LOCAL) == 0) {
				symp1->s_id = Pictcnt++;
			}
			symp1->s_tmp = cnt2;
			cnt2 += symp1->s_locals + 5;
		}
		else {
			symp1->s_id = NOTUSED;
		}
		symp1++;
	}
	Lvarsz = cnt2;

	/*
	 * For the unused entries in the symbol table, copy some values
	 * from the corresponding "used" symbol table entry, in order to
	 * make the interpreter work correctly.
	 */
	cnt1 = Stblsz;
	symp1 = symp;
	while (--cnt1 >= 0) {
		if (symp1->s_id == NOTUSED) {
			symp2 = symp1->s_next;
			symp2->s_prog = symp1->s_prog;
			symp2->s_type = symp1->s_type;
			symp2->s_args = symp1->s_args;
			symp2->s_tmp = symp1->s_tmp;
		}
		symp1++;
	}

	return(errflag);
}	/* end of stblfix() */



/*
 * Display an error message indicating that we failed to allocate memory and
 * then exit with error status.
 */

memerr()
{
	fnerrex(Progname, "failed to allocate memory\n");
}	/* end of memerr() */



/*
 * Function used to read standard input (buffered). The ASCII code for the
 * next character is returned.
 */

int
readchar()
{
	static	char	rdbuf[RDBUFSZ];	/* read buffer */
	static	char	*rdbufp;	/* pointer to next character */
	static	int	rdcnt = 0;	/* remaining characters in buffer */
	extern	int	errno;

	while (rdcnt <= 0) {
		if ((rdcnt = read(STDIN, &rdbuf[0], RDBUFSZ)) < 0 && errno != EINTR) {
			winpanic("failed to read standard input\n\r");
		}
		rdbufp = &rdbuf[0];
	}
	rdcnt--;

	return(*rdbufp++ & CMASK);
}	/* end of readchar() */



/*
 * Function used to read 1 character from the specified channel.
 */

int
read1char(fd)
int	fd;	/* file descriptor for the channel to read */
{
	char		c;	/* one character buffer */
	int		cnt;	/* read count */
	extern	int	errno;

	while ((cnt = read(fd, &c, 1)) != 1) {
		if (cnt < 0 && errno != EINTR) {
			close(fd);
			winpanic("failed to read channel\n\r");
		}
	}

	return(c & CMASK);
}	/* end of read1char() */



/*
 * Display the name of the Interactive Picture Building program followed by
 * two strings.
 */

symberr(s1, s2)
char	*s1;
char	*s2;
{
	errdisp(Progname);
	errdisp(": '");
	errdisp(s1);
	errdisp("' ");
	errdisp(s2);
	errdisp("\n");

	return;
}	/* end of symberr() */



/*
 * This function displays the correct syntax and then exits.
 */

usage()
{
	errdisp("usage: ");
	errdisp(Progname);
	errdisp(" -w libraries\n");
	exit(1);
}	/* end of usage() */



/*
 * Display the two arguments separated by a colon and then exit with error
 * status.
 */

fnerrex(s1, s2)
char	*s1;
char	*s2;
{
	fnerror(s1, s2);
	exit(1);
}	/* end of fnerrex() */



/*
 * Display the two arguments separated by a colon.
 */

fnerror(s1, s2)
char	*s1;
char	*s2;
{
	errdisp(s1);
	errdisp(": ");
	errdisp(s2);

	return;
}	/* end of fnerror() */



/*
 * Write an error message to the standard error output.
 */

errdisp(s)
char	*s;
{
	write(STDERR, s, strlen(s));

	return;
}	/* end of errdisp() */



/*
 * Come here if the terminate signal is received.
 */

termtrap()
{
	exit(0);
}	/* end of termtrap() */



/*
 * Supply our own exit function.
 */

exit(stat)
int	stat;		/* exit status */
{

	/*
	 * Restore the tty driver if necessary.
	 */
	if (Tsavflg != NO) {
		ioctl(STDIN, TCSETA, &Ttysav);
	}

	_exit(stat);
}	/* end of exit() */
