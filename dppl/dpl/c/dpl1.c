/* dpl1.c */

/*
 * This file contains one part of the code for the DPPL object module linker.
 */

/* 1985-12-12, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	main()
 *	usage()
 *	perrexit()
 *	ferrexit()
 *	error()
 *	symberr()
 *	loadfile()
 *	adjindices()
 *	adjtexpr()
 *	adjexpr()
 *	symtblfix()
 *	fixcode()
 *	fixtexpr()
 *	fixexpr()
 *	inewconst()
 *	outobj()
 *	recurck()
 *	recurs()
 *	skiptexpr()
 *	skipexpr()
 *	linkcode()
 *	fpetrap()
 */


#define	MAIN /* */

#include	<signal.h>
#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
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
	Register int	s;	/* to keep track of error status */
	Register char	*cp;	/* used to decode the arguments */
	Register char	**cpp1;	/* used to decode the arguments */
	Register char	**cpp2;	/* used to decode the arguments */

	/*
	 * Initialize some things.
	 */
	Outfile = DFLTOUTFILE;		/* default name of output file */
	Nopt = NO;
	Oopt = NO;
	s = OK;
	Progname = *argv;

	/*
	 * Decode the arguments.
	 */
	cpp1 = cpp2 = argv + 1;
	while ((cp = *++argv) != NULL) {
		if (*cp != '-') {

			/*
			 * An input file is specified.
			 */
			*cpp1 = cp;
			while (*cp != '\0') {
				cp++;
			}
			if (cp - *cpp1 < 4 || *(cp - 1) != 'o' || *(cp - 2) != 'd' || *(cp - 3) != '.') {
				error(*cpp1, "illegal file name");
				s = ERROR;
			}
			cpp1++;
		}
		else {

			/*
			 * It is an option.
			 */
			while (*++cp != '\0') {

				switch (*cp) {

				case 'n':	/* generate a new output file */
					Nopt = YES;
					break;

				case 'o':	/* name of output file */
					if (*(cp + 1) != '\0' || *++argv == NULL) {
						usage();
					}
					Oopt = YES;
					Outfile = *argv;
					break;
				}
			}
		}
	}
	if (s != OK) {
		terminate(1);
	}
	*cpp1 = NULL;
	if (cpp1 == cpp2) {
		usage();
	}
	if (Nopt != NO && Oopt == NO) {
		perrexit("'n' option given but no output file");
	}

	/*
	 * Load all the specified files.
	 */
	while (*cpp2 != NULL) {
		if (openifile(*cpp2) != OK) {
			ferrexit(*cpp2, "cannot open");
		}
		if (loadfile() != OK) {
			ferrexit(*cpp2, "illegal format");
		}
		closifile();
		cpp2++;		/* next file */
	}

	/*
	 * Fix the new symbol table.
	 */
	if (symtblfix() != OK) {
		terminate(1);
	}

	if (Nopt != NO) {

		/*
		 * Fix the code and the output a new object file.
		 */
		fixcode();
		outobj();
	}
	else {

		/*
		 * Check if the code is recursive.
		 */
		if (recurck() != OK) {
			terminate(1);
		}

		/*
		 * Link the modules and output the result.
		 */
		linkcode();
	}

	terminate(0);
}	/* end of main() */



/*
 * Display the correct syntax and then exit with error status.
 */

usage()
{
	errdisplay("usage: ");
	errdisplay(Progname);
	errdisplay(" [-n] [-o outfile] infiles\n");
	terminate(1);
}	/* end of usage() */



/*
 * Display the name of the linker followed by the specified message and then
 * exit with error status.
 */

perrexit(s)
char	*s;		/* message to display */
{
	ferrexit(Progname, s);
}	/* end of perrexit() */



/*
 * Display the two arguments separated by a colon and then exit with error
 * status.
 */

ferrexit(s1, s2)
char	*s1;
char	*s2;
{
	error(s1, s2);
	terminate(1);
}	/* end of ferrexit() */



/*
 * Display the two arguments separated by a colon.
 */

error(s1, s2)
char	*s1;
char	*s2;
{
	errdisplay(s1);
	errdisplay(": ");
	errdisplay(s2);
	errdisplay("\n");

	return;
}	/* end of error() */



/*
 * Display the name of the linker followed by the two strings.
 */

symberr(s1, s2)
char	*s1;
char	*s2;
{
	errdisplay(Progname);
	errdisplay(": '");
	errdisplay(s1);
	errdisplay("' ");
	errdisplay(s2);
	errdisplay("\n");

	return;
}	/* end of symberr() */



/*
 * Load one of the object files. ERROR is returned if we fail, otherwise OK.
 */

int
loadfile()
{
	Register char	*sp;	/* pointer to source */
	Register char	*dp;	/* pointer to destination */
	Register int	size;	/* size */
	Register int	poffs;	/* index to loaded pseudo code */
	Register int	soffs;	/* index to loaded part of symbol table */
	Register int	coffs;	/* index to loaded part of constant table */
	Register int	stroffs;/* index to loaded part of string table */
	dpohead		head;	/* used to read file header */
	char		*allocmem();

	/*
	 * First read the file header.
	 */
	if (infile((char *)&head, sizeof(dpohead)) != sizeof(dpohead) ||
	    head.oh_magic != O_MAGIC || head.oh_psz <= 0 || head.oh_ssz < 0 ||
	    head.oh_csz < 0 || head.oh_str < 0) {
		return(ERROR);		/* illegal format of file */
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
	if (head.oh_sargs > Svalargs) {
		Svalargs = head.oh_sargs;
	}

	/*
	 * Allocate memory for the new file.
	 */
	size = head.oh_psz * sizeof(ipc) + head.oh_ssz * sizeof(struct symbst) +
	       head.oh_csz * sizeof(double) + head.oh_str * sizeof(char);
	if (Prgmp == NULL) {
		sp = allocmem(size + sizeof(struct symbst));

		/*
		 * It is the first file being loaded.
		 */
		Prgmp = (ipc *)sp;
		Symbp = (struct symbst *)(sp + head.oh_psz * sizeof(ipc));
		size = head.oh_ssz;
		soffs = 0;
		if (Nopt == NO) {

			/*
			 * Install the "root" picture as undefined in the
			 * symbol table.
			 */
			size++;
			soffs++;
			sp = (char *)&Rootpict;
			dp = (char *)Symbp;
			poffs = sizeof(struct symbst);
			do {
				*dp++ = *sp++;
			} while (--poffs > 0);
		}
		Constp = (double *)((char *)Symbp + size * sizeof(struct symbst));
		Strp = (char *)(Constp + head.oh_csz);
		poffs = 0;
		coffs = 0;
		stroffs = 0;
	}
	else {
		sp = allocmem(size - sizeof(ipc));
		poffs = Prgmcnt - 1;		/* skip the last C_PROGEND code */
		soffs = Symbcnt;
		coffs = Constcnt;
		stroffs = Strcnt;

		/*
		 * Move the strings upwards.
		 */
		size = stroffs * sizeof(char);
		sp = Strp + size;
		dp = sp + head.oh_psz * sizeof(ipc) + head.oh_ssz * sizeof(struct symbst) +
		     head.oh_csz * sizeof(double);
		while (--size >= 0) {
			*--dp = *--sp;
		}
		Strp = dp;

		/*
		 * Move the constant table upwards.
		 */
		size = coffs * sizeof(double);
		sp = (char *)Constp + size;
		dp = sp + head.oh_psz * sizeof(ipc) + head.oh_ssz * sizeof(struct symbst);
		while (--size >= 0) {
			*--dp = *--sp;
		}
		Constp = (double *)dp;

		/*
		 * Move the symbol table upwards.
		 */
		size = soffs * sizeof(struct symbst);
		sp = (char *)Symbp + size;
		dp = sp + head.oh_psz * sizeof(ipc);
		while (--size >= 0) {
			*--dp = *--sp;
		}
		Symbp = (struct symbst *)dp;
	}

	/*
	 * Update the sizes of the different parts.
	 */
	Prgmcnt = poffs + head.oh_psz;
	Symbcnt = soffs + head.oh_ssz;
	Constcnt = coffs + head.oh_csz;
	Strcnt = stroffs + head.oh_str;

	/*
	 * Load the pseudo code part.
	 */
	size = head.oh_psz * sizeof(ipc);
	if (infile((char *)(Prgmp + poffs), size) != size) {
		return(ERROR);
	}

	/*
	 * Load the symbol table part.
	 */
	size = head.oh_ssz * sizeof(struct symbst);
	sp = (char *)(Symbp + soffs);
	if (infile(sp, size) != size) {
		return(ERROR);
	}

	/*
	 * Adjust indices to the start of the different declarations.
	 */
	size = head.oh_ssz;
	while (--size >= 0) {
		((struct symbst *)sp)->s_prog += poffs;
		sp += sizeof(struct symbst);
	}

	/*
	 * Load the constant table part.
	 */
	size = head.oh_csz * sizeof(double);
	if (infile((char *)(Constp + coffs), size) != size) {
		return(ERROR);
	}

	/*
	 * Load the strings part.
	 */
	if (infile(Strp + stroffs, head.oh_str) != head.oh_str) {
		return(ERROR);
	}

	/*
	 * Adjust all indices into the constant and symbol tables.
	 */
	adjindices(poffs, soffs, coffs, stroffs);

	return(OK);
}	/* end of loadfile() */



/*
 * Adjust all indices into the symbol and constant tables.
 */

adjindices(pind, soffs, coffs, stroffs)
int		pind;		/* index to start of pseudo code to adjust */
Register int	soffs;		/* what to add to symbol table indices */
Register int	coffs;		/* what to add to constant table indices */
int		stroffs;	/* what to add to string indices */
{
	Register ipc	*codep;		/* pointer into pseudo code */
	Register int	cnt;
	Register ipc	code;		/* save of pseudo code */
	ipc		*adjexpr();
	ipc		*adjtexpr();

	codep = Prgmp + pind;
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
					*codep += soffs;
					cnt = (Symbp + *codep++)->s_args;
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

ipc *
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

ipc *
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
 * This function fixes a new symbol table from the tables obtained from the
 * different files. It checks that no symbols are multiple defined and if the
 * output shall be an "executable" file it is also checked that all symbols
 * are defined.
 */

int
symtblfix()
{
	Register struct	symbst	*symp1;		/* pointer into symbol table */
	Register struct	symbst	*symp2;		/* pointer into symbol table */
	Register	int	cnt1;		/* size of symbol table */
	Register	int	cnt2;		/* size of symbol table */
	Register	int	errflag;	/* error flag */

	errflag = OK;
	symp1 = Symbp;
	cnt1 = Symbcnt;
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
			symp2 = Symbp;
			cnt2 = Symbcnt;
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
			if (symp1->s_next->s_decl == 0 && Nopt == NO) {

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
	 * Compute indices for all the symbols.
	 */
	symp1 = Symbp;
	cnt1 = Symbcnt;
	cnt2 = 0;
	while (--cnt1 >= 0) {
		if (symp1->s_decl > 0 || symp1->s_next == symp1) {
			symp1->s_id = cnt2++;
		}
		else {
			symp1->s_id = -1;
		}
		symp1++;
	}
	Nsymbcnt = cnt2;

	return(errflag);
}	/* end of symtblfix() */



/*
 * This function adjusts all the indices into the symbol table and it also
 * compresses the constants table.
 */

fixcode()
{
	Register	ipc	*codep;		/* pointer into the code */
	Register	ipc	code;
	Register struct	symbst	*symp1;		/* pointer into the symbol table */
	Register struct	symbst	*symp2;		/* pointer into the symbol table */
	Register	int	cnt;		/* counter */
	char			*allocmem();
	ipc			*fixexpr();
	ipc			*fixtexpr();

	codep = Prgmp;
	Nconstp = (double *)allocmem(Constcnt * sizeof(double));
	Nconstcnt = 0;

	while (*codep != C_PROGEND) {
		code = *codep++;
		symp1 = Symbp + *codep;
		*codep++ = symp1->s_id;
		while (*codep == C_LOGIN || *codep == C_LOGOUT || *codep == C_DESCR) {
			if (*codep == C_DESCR) {
				*(codep + 4) = inewconst((int)*(codep + 4));
				codep += 5;
			}
			else {
				*(codep + 1) = inewconst((int)*(codep + 1));
				*(codep + 2) = inewconst((int)*(codep + 2));
				codep += 3;
			}
		}

		switch (code) {

		case C_PICTURE:
			while (*codep != C_END) {
				switch (*codep++) {

				case C_ASSIGN:
					codep = fixexpr(codep + 1);
					break;

				case C_IFGOTO:
					codep++;

				case C_TSTFALSE:
					codep = fixtexpr(codep + 1);
					break;

				case C_GOTO:
					codep++;
					break;

				case C_REFER:
					symp2 = Symbp + *codep;
					if (symp2->s_id < 0) {
						*codep = symp2->s_next->s_id;
					}
					else {
						*codep = symp2->s_id;
					}
					cnt = symp2->s_args;
					codep++;
					while (--cnt >= 0) {
						codep = fixexpr(codep);
					}
					code = *codep++;
					if (code & PF_POS) {
						cnt = 4;
						if (code & PF_TILT) {
							cnt++;
						}
						do {
							codep = fixexpr(codep);
						} while (--cnt > 0);
					}
					break;
				}
			}
			codep++;
			break;

		case C_DOT:
		case C_PAINT:
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep);
			break;

		case C_LINE:
		case C_BOX:
		case C_FILLBOX:
		case C_ELLIPSE:
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep);
			break;

		case C_STRING:
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep) + 1;
			codep = fixexpr(codep);
			codep = fixexpr(codep);
			codep++;		/* skip string index */
			cnt = *codep++;		/* value count */
			while (--cnt >= 0) {
				codep = fixexpr(codep);
			}
			break;
		}
	}

	return;
}	/* end of fixcode() */



/*
 * Function used by fixcode() when handling logical expressions.
 */

ipc *
fixtexpr(codep)
Register ipc	*codep;		/* pointer to logical expression */
{
	ipc	*fixexpr();

	while (*codep != C_END) {
		switch (*codep) {

		case C_CONST:
		case C_VAR:
		case C_EXPR:
			codep = fixexpr(codep);
			break;

		default:
			codep++;	/* skip operator */
			break;
		}
	}

	return(codep + 1);
}	/* end of fixtexpr() */



/*
 * Function used by fixcode() when handling arithmetic expressions.
 */

ipc *
fixexpr(codep)
Register ipc	*codep;		/* pointer to expression */
{
	switch (*codep++) {

	case C_VAR:
		break;

	case C_CONST:
		*codep = inewconst((int)*codep);
		break;

	case C_EXPR:
		while (*codep != C_END) {

			switch (*codep++) {

			case C_VAR:
				codep++;
				break;

			case C_CONST:
				*codep = inewconst((int)*codep);
				codep++;
				break;

			case C_ADD:
			case C_SUB:
			case C_MUL:
			case C_DIV:
			case C_EXP:
			case C_UMINUS:
				break;

			case C_IFUNC:
				codep++;
				break;
			}
		}
		break;
	}

	return(codep + 1);
}	/* end of fixexpr() */



/*
 * Install a constant into the new constant table and return an index into
 * the new table.
 */

int
inewconst(oldindex)
int	oldindex;	/* index into old constant table */
{
	Register double	val;	/* value to install */
	Register double	*newp;	/* pointer into new table */
	Register int	index;	/* new constant index */

	val = *(Constp + oldindex);
	index = 0;
	newp = Nconstp;
	while (index < Nconstcnt) {
		if (*newp == val) {
			return(index);
		}
		newp++;
		index++;
	}
	*newp = val;
	Nconstcnt++;

	return(index);
}	/* end of inewconst() */



/*
 * Output the object code. This is used when a new object module shall be
 * created from the input modules.
 */

outobj()
{
	Register struct	symbst	*symp;	/* pointer into symbol table */
	Register	int	cnt;	/* counter */
	dpohead			head;	/* used to create the file header */

	if (openofile(Outfile) != OK) {
		ferrexit(Outfile, "cannot create");
	}

	/*
	 * Create the file header and output it to file.
	 */
	head.oh_magic = O_MAGIC;
	head.oh_psz = Prgmcnt;
	head.oh_ssz = Nsymbcnt;
	head.oh_csz = Nconstcnt;
	head.oh_str = Strcnt;
	head.oh_assz = Astksz;
	head.oh_lssz = Lstksz;
	head.oh_sargs = Svalargs;
	outfile((char *)&head, sizeof(dpohead));

	/*
	 * Output the pseudo code.
	 */
	outfile((char *)Prgmp, Prgmcnt * sizeof(ipc));

	/*
	 * Output the symbol table.
	 */
	symp = Symbp;
	cnt = Nsymbcnt;
	while (cnt > 0) {
		if (symp->s_id >= 0) {
			cnt--;
			outfile((char *)symp, sizeof(struct symbst));
		}
		symp++;
	}

	/*
	 * Output the constant table.
	 */
	outfile((char *)Nconstp, Nconstcnt * sizeof(double));

	/*
	 * Output the strings.
	 */
	outfile(Strp, Strcnt);

	return;
}	/* end of outobj() */



/*
 * Check that the program is non-recursive. Returns OK if it is not recursive,
 * otherwise ERROR.
 */

int
recurck()
{
	Register struct	symbst	*symp;	/* pointer into the symbol table */
	Register	int	cnt;	/* counter */

	/*
	 * Use the 's_tmp' member of the symbol table structure to indicate
	 * if a picture has been refered on a higher level.
	 * Start by setting all pictures to not have been refered.
	 */
	symp = Symbp;
	cnt = Symbcnt;
	while (--cnt >= 0) {
		symp->s_type &= ~F_ERROR;
		(symp++)->s_tmp = NO;
	}

	/*
	 * Start with the root picture.
	 */
	return(recurs(Symbp->s_next));
}	/* end of recurck() */



/*
 * This function checks one picture for recursion. It recursively calls itself
 * when a reference to a new picture is encountered.
 * OK is returned if the picture or picture on lower levels are not recursive,
 * otherwise ERROR.
 */

int
recurs(symp)
Register struct	symbst	*symp;	/* pointer to symbol table entry for the picture to check */
{
	Register	ipc	*codep;	/* pointer into picture code */
	Register struct	symbst	*symp2;	/* pointer to symbol entry for refered picture */
	Register	ipc	code;
	Register	int	cnt;	/* counter */
	Register	int	retval;	/* return value */
	ipc			*skiptexpr();
	ipc			*skipexpr();

	/*
	 * Check if the picture has been refered on a higher level and if so
	 * display an error message and return with error status.
	 */
	if (symp->s_tmp != NO) {
		if ((symp->s_type & F_ERROR) == 0) {
			symberr(&symp->s_name[0], "is recursive");
			symp->s_type |= F_ERROR;
		}
		return(ERROR);
	}

	retval = OK;
	codep = Prgmp + symp->s_prog;
	if (*codep == C_PICTURE) {
		codep += 2;
		symp->s_tmp = YES;	/* mark picture as refered */
		while (*codep == C_LOGIN || *codep == C_LOGOUT || *codep == C_DESCR) {
			if (*codep == C_DESCR) {
				codep += 5;
			}
			else {
				codep += 3;
			}
		}
		while (*codep != C_END) {

			switch (*codep++) {

			case C_ASSIGN:
				codep = skipexpr(codep + 1);
				break;

			case C_IFGOTO:
				codep++;

			case C_TSTFALSE:
				codep = skiptexpr(codep + 1);
				break;

			case C_GOTO:
				codep++;
				break;

			case C_REFER:
				symp2 = Symbp + *codep++;
				if (symp2->s_id < 0) {
					symp2 = symp2->s_next;
				}
				cnt = symp2->s_args;
				while (--cnt >= 0) {
					codep = skipexpr(codep);
				}
				code = *codep++;
				if (code & PF_POS) {
					cnt = 4;
					if (code & PF_TILT) {
						cnt++;
					}
					do {
						codep = skipexpr(codep);
					} while (--cnt > 0);
				}
				if (recurs(symp2) != OK) {
					retval = ERROR;
				}
				break;
			}
		}
		symp->s_tmp = NO;	/* mark picture as not refered */
	}

	return(retval);
}	/* end of recurs() */



/*
 * This function skips a logical expression. A pointer beyond the expression
 * is returned.
 */

ipc *
skiptexpr(codep)
Register ipc	*codep;		/* pointer to logical expression */
{
	ipc	*skipexpr();

	while (*codep != C_END) {
		switch (*codep) {

		case C_CONST:
		case C_VAR:
		case C_EXPR:
			codep = skipexpr(codep);
			break;

		default:
			codep++;	/* skip operator */
			break;
		}
	}

	return(codep + 1);
}	/* end of skiptexpr() */



/*
 * This function skips an arithmetic expression. A pointer beyond the
 * expression is returned.
 */

ipc *
skipexpr(codep)
Register ipc	*codep;		/* pointer to arithmetic expression */
{
	switch (*codep++) {

	case C_VAR:
	case C_CONST:
		break;

	case C_EXPR:
		while (*codep != C_END) {
			switch (*codep++) {

			case C_VAR:
			case C_CONST:
				codep++;

			case C_ADD:
			case C_SUB:
			case C_MUL:
			case C_DIV:
			case C_EXP:
			case C_UMINUS:
				break;

			case C_IFUNC:
				codep++;
				break;
			}
		}
		break;
	}

	return(codep + 1);
}	/* end of skipexpr() */



/*
 * Mark all picture and primitive references which lead to dynamic parts
 * of the picture. Then extract the static part of the picture and finally
 * extract the dynamic part.
 */

linkcode()
{
	Register struct	symbst	*symp;	/* pointer into symbol table */
	Register struct	varst	*varp;	/* pointer into argument area */
	Register struct	pictdat	*pdp2;	/* pointer into picture info table */
	Register struct	pictdat	*pdp;	/* pointer to picture info table */
	Register	int	cnt;	/* counter */
	Register	int	arg;	/* argument counter */
	Register	int	pindex;	/* new picture index */
	dpehead			head;	/* used to construct file header */
	extern		int	errno;
	char			*allocmem();
	int			fpetrap();

	/*
	 * Initialize.
	 */
	symp = Symbp;
	cnt = Symbcnt;
	arg = 0;
	while (--cnt >= 0) {
		if (symp->s_id >= 0) {
			symp->s_ref = 0;
			symp->s_tmp = arg;
			arg += symp->s_locals + 5;
		}
		symp++;
	}

	/*
	 * Allocate memory for the arithmetic and logical stacks.
	 */
	Astkp = (struct varst *)allocmem(Astksz * sizeof(struct varst));
	Lstkp = allocmem(Lstksz * sizeof(char));

	/*
	 * Allocate memory for the string values temporary area.
	 */
	Svalp = (struct varst *)allocmem(Svalargs * sizeof(struct varst));

	/*
	 * Allocate memory for all the arguments and local variables.
	 */
	Argareap = (struct varst *)allocmem(arg * sizeof(struct varst));

	/*
	 * Initialize the position to static and the arguments to dynamic
	 * for the "root" picture.
	 */
	symp = Symbp->s_next;
	varp = Argareap + symp->s_tmp;
	varp->v_val = 0.0;
	(varp++)->v_flag = STATIC;
	varp->v_val = 0.0;
	(varp++)->v_flag = STATIC;
	varp->v_val = 1.0;
	(varp++)->v_flag = STATIC;
	varp->v_val = 1.0;
	(varp++)->v_flag = STATIC;
	varp->v_val = 0.0;
	(varp++)->v_flag = STATIC;
	cnt = symp->s_args;
	while (--cnt >= 0) {
		(varp++)->v_flag = DYNAMIC;
	}

	/*
	 * Set up so we can trap floating point errors.
	 */
	signal(SIGFPE, fpetrap);
	Fperrflag = OK;
	errno = 0;

	/*
	 * Find the dynamic parts of a picture.
	 */
	Pass = FNDDYN;
	if (fndynamic(symp, 0, VOID) != STATIC) {
		symp->s_ref = 1;
	}

	/*
	 * Extract the static part of the picture.
	 */
	varp = Argareap + symp->s_tmp + 5;
	cnt = symp->s_args;
	while (--cnt >= 0) {
		(varp++)->v_flag = DYNAMIC;
	}
	Pass = STATGEN;
	cnt = STATIC;
	if (symp->s_ref > 0) {
		cnt = DYNAMIC;
	}
	fndynamic(symp, 0, cnt);

	/*
	 * Extract the dynamic part of the picture.
	 */
	symp = Symbp;
	cnt = Symbcnt;
	arg = 0;
	pindex = 0;
	while (--cnt >= 0) {
		if (symp->s_id >= 0) {
			if (symp->s_ref <= 0) {
				symp->s_id = -1;
			}
			else {
				symp->s_id = pindex++;
				symp->s_tmp = arg;
				arg += symp->s_locals + 5;
			}
		}
		symp++;
	}

	/*
	 * Alloctate space for the new constant list.
	 */
	Nconstp = (double *)allocmem(Constcnt * sizeof(double));
	Nconstcnt = 0;

	symp = Symbp;
	cnt = Symbcnt;
	while (--cnt >= 0) {
		if (symp->s_id >= 0) {
			dyngen(symp);
		}
		symp++;
	}

	/*
	 * Allocate space for the picture information table and create it.
	 */
	pdp = pdp2 = (struct pictdat *)allocmem(pindex * sizeof(struct pictdat));
	symp = Symbp;
	cnt = Symbcnt;
	arg = 0;
	while (--cnt >= 0) {
		if (symp->s_id >= 0) {
			pdp2->pd_prog.pd_ind = symp->s_prog;
			pdp2->pd_type = symp->s_type & (F_PICTURE | F_DOT | F_LINE | F_BOX |
					F_FILLBOX | F_ELLIPSE | F_PAINT | F_STRING);
			pdp2->pd_args = symp->s_args;
			arg += symp->s_locals + 5;
			(pdp2++)->pd_locind = symp->s_tmp;
		}
		symp++;
	}

	/*
	 * Output the linked picture to file.
	 */
	if (openofile(Outfile) != OK) {
		ferrexit(Outfile, "cannot create");
	}

	/*
	 * Fill in the object file header and output it.
	 */
	head.eh_magic = E_MAGIC;
	head.eh_stat = Statbsize;
	head.eh_dyn = Dynbsize;
	head.eh_pisz = pindex;
	head.eh_csz = Nconstcnt;
	head.eh_str = Strcnt;
	head.eh_loc = arg;
	head.eh_assz = Astksz;
	head.eh_lssz = Lstksz;
	head.eh_sargs = Svalargs;
	if ((head.eh_rind = Symbp->s_next->s_id) < 0) {
		head.eh_rind = 0;
		head.eh_rarg = 0;
	}
	else {
		head.eh_rarg = Symbp->s_next->s_args;
	}
	outfile((char *)&head, sizeof(dpehead));

	/*
	 * Output the static part.
	 */
	(struct statblk *)symp = Sblkp;
	cnt = Statbsize;
	while (cnt > 0) {
		arg = SBLKSIZE;
		if (arg > cnt) {
			arg = cnt;
		}
		cnt -= arg;
		outfile(&((struct statblk *)symp)->sb_data[0], arg);
		(struct statblk *)symp = ((struct statblk *)symp)->sb_next;
	}

	/*
	 * Output the code for the dynamic part.
	 */
	(struct dynblk *)symp = Dblkp;
	cnt = Dynbsize;
	while (cnt > 0) {
		arg = DBLKSIZE;
		if (arg > cnt) {
			arg = cnt;
		}
		cnt -= arg;
		outfile((char *)&((struct dynblk *)symp)->db_data[0], arg * sizeof(pseudoc));
		(struct dynblk *)symp = ((struct dynblk *)symp)->db_next;
	}

	/*
	 * Output the picture information table.
	 */
	outfile((char *)pdp, pindex * sizeof(struct pictdat));

	/*
	 * Output the constants table.
	 */
	outfile((char *)Nconstp, Nconstcnt * sizeof(double));

	/*
	 * Output the strings.
	 */
	outfile(Strp, Strcnt);

	/*
	 * Close the output file.
	 */
	closofile();

	return;
}	/* end of linkcode() */



/*
 * Signal routine used to trap floating point errors.
 */

fpetrap()
{
	Fperrflag = ERROR;		/* set error flag */
	signal(SIGFPE, fpetrap);

	return;
}	/* end of fpetrap() */
