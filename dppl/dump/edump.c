/* edump.c */

/*
 * This program dumps a file produced by the DPPL linker - dpl - in a
 * readable format.
 * The syntax is:
 *
 *	edump [file]
 */

/* 1985-01-10, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>
#include	<picture.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Global variables.
 */

char		*Statp;		/* pointer to static part */
pseudoc		*Dynp;		/* pointer to dynamic part */
struct	pictdat	*Pinfop;	/* pointer to picture information table */
double		*Constp;	/* pointer to constants table */
char		*Strp;		/* pointer to strings */

char	*Funcnames[] = {
	"exp",
	"log",
	"log10",
	"sqrt",
	"sin",
	"cos",
	"tan",
	"arcsin",
	"arccos",
	"arctan",
	"abs",
	"floor",
	"ceil"
};



/*
 * The main function.
 */

main(argc, argv)
int	argc;
char	**argv;
{
	Register int	fd;		/* file descriptor */
	Register int	size;		/* size of input file */
	Register char	*filename;	/* pointer to input filename */
	Register char	*p;		/* pointer */
	dpehead		head;		/* file header */
	char		*sbrk();

	if (argc == 1) {
		filename = DFLTOUTFILE;
	}
	else {
		if (argc != 2) {
			fprintf(stderr, "usage: %s file\n", *argv);
			exit(1);
		}
		filename = *(argv + 1);
	}
	if ((fd = open(filename, 0)) < 0) {
		fprintf(stderr, "%s: cannot open\n", filename);
		exit(1);
	}
	if (read(fd, (char *)&head, sizeof(dpehead)) != sizeof(dpehead) || head.eh_magic != E_MAGIC) {
		fprintf(stderr, "%s: illegal file type\n", filename);
		exit(1);
	}

	/*
	 * Display the file header.
	 */
	printf("FILE HEADER:\n");
	printf("\tSize of static part          = %d\n", head.eh_stat);
	printf("\tSize of dynamic part         = %d\n", head.eh_dyn);
	printf("\tNo. of entries in info table = %d\n", head.eh_pisz);
	printf("\tSize of constant table       = %d\n", head.eh_csz);
	printf("\tSize of string table         = %d\n", head.eh_str);
	printf("\tSize of local variables area = %d\n", head.eh_loc);
	printf("\tSize of arithmetic stack     = %d\n", head.eh_assz);
	printf("\tSize of logical stack        = %d\n", head.eh_lssz);
	printf("\tRoot picture index           = %d\n", head.eh_rind);
	printf("\tNo. of root picture args     = %d\n", head.eh_rarg);
	printf("\tMax. number of string values = %d\n\n", head.eh_sargs);

	if (head.eh_stat < 0 || head.eh_dyn < 0 || head.eh_pisz < 0 || head.eh_csz < 0 || head.eh_str < 0 ||
	    head.eh_loc < 0 || head.eh_assz < 0 || head.eh_lssz < 0 || head.eh_rind < 0 ||
	    head.eh_rarg < 0 || head.eh_sargs < 0) {
		fprintf(stderr, "%s: illegal format\n", filename);
		exit(1);
	}

	/*
	 * Read the data from the file.
	 */
	size = head.eh_stat * sizeof(char) + head.eh_dyn * sizeof(pseudoc) +
	       head.eh_pisz * sizeof(struct pictdat) + head.eh_csz * sizeof(double) +
	       head.eh_str * sizeof(char);
	if ((int)(p = sbrk(size + 2)) < 0) {
		fprintf(stderr, "%s: cannot allocate memory\n", *argv);
		exit(1);
	}
	if (read(fd, p, size + 2) != size) {
		fprintf(stderr, "%s: illegal format\n", filename);
		exit(1);
	}
	close(fd);
	Statp = p;
	Dynp = (pseudoc *)(p + head.eh_stat);
	Pinfop = (struct pictdat *)(Dynp + head.eh_dyn);
	Constp = (double *)(Pinfop + head.eh_pisz);
	Strp = (char *)(Constp + head.eh_csz);

	/*
	 * Dump the static part of the picture in a readable format.
	 */
	size = head.eh_stat;
	p = Statp;
	while (size > 0) {

		switch (*((statc *)p)) {

		case C_DOT:
			printf("DOT:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g\n", *((double *)p));
			p += sizeof(double);
			size -= 3 * sizeof(statc) + 3 * sizeof(double);
			break;

		case C_PAINT:
			printf("PAINT:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g\n", *((double *)p));
			p += sizeof(double);
			size -= 3 * sizeof(statc) + 3 * sizeof(double);
			break;

		case C_LINE:
			printf("LINE:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g\n", *((double *)p));
			p += sizeof(double);
			size -= 5 * sizeof(statc) + 5 * sizeof(double);
			break;

		case C_BOX:
			printf("BOX:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g\n", *((double *)p));
			p += sizeof(double);
			size -= 5 * sizeof(statc) + 5 * sizeof(double);
			break;

		case C_FILLBOX:
			printf("FILLBOX:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g\n", *((double *)p));
			p += sizeof(double);
			size -= 5 * sizeof(statc) + 5 * sizeof(double);
			break;

		case C_ELLIPSE:
			printf("ELLIPSE:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g\n", *((double *)p));
			p += sizeof(double);
			size -= 5 * sizeof(statc) + 5 * sizeof(double);
			break;

		case C_STRING:
			printf("STRING:  ");
			p += sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			modstat(p);
			p += sizeof(double) + sizeof(statc);
			printf("%g ", *((double *)p));
			p += sizeof(double);
			printf("%g ", *((double *)p));
			p += sizeof(double);
			printf("\"%s\"", Strp + *((statc *)p));
			p += sizeof(statc);
			size -= 4 * sizeof(statc) + 4 * sizeof(double);
			fd = *((statc *)p);
			p += sizeof(statc);
			size -= sizeof(statc);
			while (--fd >= 0) {
				printf(", %g", *((double *)p));
				p += sizeof(double);
				size -= sizeof(double);
			}
			putchar('\n');
			break;
		}
	}

	/*
	 * Dump the dynamic part of the picture in a readable format.
	 */
	size = head.eh_pisz;
	p = (char *)Pinfop;
	fd = 0;
	while (--size >= 0) {
		listprgrm(Dynp + ((struct pictdat *)p)->pd_prog.pd_ind, fd, (struct pictdat *)p);
		if (size > 0) {
			putchar('\n');
		}
		p += sizeof(struct pictdat);
		fd++;
	}

	exit(0);
}	/* end of main() */



/*
 * Used to list a coordinate with a increment/decrement modifier when dumping
 * the static part of a picture.
 */

modstat(p)
char	*p;	/* pointer to modified coordinate */
{
	Register int	c;

	c = ' ';
	if (*((statc *)(p + sizeof(double))) == SF_INCR) {
		c = '+';
	}
	else if (*((statc *)(p + sizeof(double))) == SF_DECR) {
		c = '-';
	}
	printf("%g:%c ", *((double *)p), c);

	return;
}	/* end of modstat() */



/*
 * Dump the pseudo code of the dynamic part for a picture or a primitive in a
 * readable format on the standard output.
 */

listprgrm(codep, pno, pip)
Register	pseudoc *codep;	/* pointer to start of pseudo code */
int			pno;	/* picture number */
Register struct	pictdat	*pip;	/* pointer to picture information */
{
	int		 pc;	/* program counter */
	Register int	 cnt;	/* count */
	Register int	 i;	/* counter */
	Register pseudoc code;	/* psedo code */
	Register char	 *cp;
	pseudoc		 *expression();
	pseudoc		 *testexpr();
	pseudoc		 *mexpression();

	pc = 0;
	switch (pip->pd_type) {

	case F_PICTURE:
		cp = "picture";
		break;

	case F_DOT:
		cp = "dot";
		break;

	case F_LINE:
		cp = "line";
		break;

	case F_BOX:
		cp = "box";
		break;

	case F_FILLBOX:
		cp = "fillbox";
		break;

	case F_ELLIPSE:
		cp = "ellipse";
		break;

	case F_PAINT:
		cp = "paint";
		break;

	case F_STRING:
		cp = "string";
		break;
	}
	printf("    0:  %s P%d(", cp, pno);
	cnt = pip->pd_args;
	if (cnt > 0) {
		i = 0;
		while (cnt - 1 > i) {
			printf("$%d, ", i++ + pip->pd_locind + 5);
		}
		printf("$%d", i + pip->pd_locind + 5);
	}
	printf(")\n");

	switch (pip->pd_type) {

	case F_PICTURE:
		while (*codep != C_END) {
			switch (*codep++) {

			case C_ASSIGN:
				printf("%5d:  $%d := ", pc, *codep++);
				pc += 2;
				codep = expression(codep, &pc);
				putchar('\n');
				break;

			case C_TSTFALSE:
				printf("%5d:  IF FALSE GOTO %d  ", pc, (int)(pc + *codep++));
				pc += 2;
				codep = testexpr(codep, &pc);
				putchar('\n');
				break;

			case C_GOTO:
				printf("%5d:  GOTO %d\n", pc, (int)(pc + *codep++));
				pc += 2;
				break;

			case C_REFER:
				pip = Pinfop + *codep;
				printf("%5d:  P%d(", pc, *codep++);
				cnt = pip->pd_args;
				pc += 2;
				if (cnt > 0) {
					while (--cnt > 0) {
						codep = expression(codep, &pc);
						putchar(',');
						putchar(' ');
					}
					codep = expression(codep, &pc);
				}
				putchar(')');
				cnt = *codep++;
				pc++;
				if (cnt & PF_POS) {
					i = 4;
					if (cnt & PF_TILT) {
						i++;
					}
					do {
						putchar(',');
						putchar(' ');
						codep = expression(codep, &pc);
					} while (--i > 0);
				}
				putchar('\n');
				break;
			}
		}	/* while (*codep != C_END) */
		printf("%5d:  PICTURE END\n", pc);
		break;

	case F_DOT:
	case F_PAINT:
		printf("    0:  ");
		codep = mexpression(codep, &pc);
		putchar(',');
		putchar(' ');
		codep = mexpression(codep, &pc);
		printf("\n%5d:  ", pc);
		codep = expression(codep, &pc);
		putchar('\n');
		break;

	case F_LINE:
	case F_BOX:
	case F_FILLBOX:
	case F_ELLIPSE:
		printf("    0:  ");
		codep = mexpression(codep, &pc);
		putchar(',');
		putchar(' ');
		codep = mexpression(codep, &pc);
		printf("\n%5d:  ", pc);
		codep = mexpression(codep, &pc);
		putchar(',');
		putchar(' ');
		codep = mexpression(codep, &pc);
		printf("\n%5d:  ", pc);
		codep = expression(codep, &pc);
		putchar('\n');
		break;

	case F_STRING:
		printf("%5d:  ", pc);
		codep = mexpression(codep, &pc);
		putchar(',');
		putchar(' ');
		codep = mexpression(codep, &pc);
		printf("\n%5d:  ", pc);
		codep = expression(codep, &pc);
		printf("\n%5d:  ", pc);
		codep = expression(codep, &pc);
		printf("\n%5d:  \"%s\"", pc++, Strp + *codep++);
		cnt = *codep++;
		pc++;
		while (--cnt >= 0) {
			putchar(',');
			putchar(' ');
			codep = expression(codep, &pc);
		}
		putchar('\n');
		break;
	}

	return;
}	/* end of listprgrm() */



/*
 * Output a modified expression (used in primitives).
 */

pseudoc *
mexpression(codep, pcp)
Register pseudoc *codep;	/* pointer to start of expression */
Register int	 *pcp;		/* pointer to program counter */
{
	pseudoc	*expression();

	codep = expression(codep, pcp);
	if (*codep != 0) {
		putchar(':');
		if (*codep == C_ADD) {
			putchar('+');
		}
		else {
			putchar('-');
		}
	}
	(*pcp)++;

	return(codep + 1);
}	/* end of mexpression() */



/*
 * Output a test expression.
 */

pseudoc *
testexpr(codep, pcp)
Register pseudoc *codep;	/* pointer to start of test expression */
Register int	 *pcp;		/* pointer to program counter */
{
	pseudoc	*expression();

	while (*codep != C_END) {
		switch (*codep) {

		case C_CONST:
		case C_VAR:
		case C_EXPR:
			codep = expression(codep, pcp);
			break;

		case C_LESS:
			putchar('<');
			putchar(' ');
			codep++;
			(*pcp)++;
			break;

		case C_LESSEQ:
			printf("<= ");
			codep++;
			(*pcp)++;
			break;

		case C_GRTR:
			putchar('>');
			putchar(' ');
			codep++;
			(*pcp)++;
			break;

		case C_GRTREQ:
			printf(">= ");
			codep++;
			(*pcp)++;
			break;

		case C_EQUAL:
			printf("== ");
			codep++;
			(*pcp)++;
			break;

		case C_NOTEQ:
			printf("!= ");
			codep++;
			(*pcp)++;
			break;

		case C_AND:
			printf("and ");
			codep++;
			(*pcp)++;
			break;

		case C_OR:
			printf("or ");
			codep++;
			(*pcp)++;
			break;

		case C_XOR:
			printf("xor ");
			codep++;
			(*pcp)++;
			break;

		case C_IMP:
			printf("imp ");
			codep++;
			(*pcp)++;
			break;

		case C_EQV:
			printf("eqv ");
			codep++;
			(*pcp)++;
			break;

		case C_NOT:
			printf("not ");
			codep++;
			(*pcp)++;
			break;
		}
	}

	(*pcp)++;	/* skip test expression end mark */

	return(codep + 1);
}	/* end of testexpr() */



/*
 * Output an arithmetic expression.
 */

pseudoc *
expression(codep, pcp)
Register pseudoc *codep;	/* pointer to start of expression */
Register int	 *pcp;		/* pointer to program counter */
{
	(*pcp)++;	/* skip leading code */
	switch (*codep++) {

	case C_VAR:
		printf("$%d ", *codep);
		break;

	case C_CONST:
		printf("%g ", *(Constp + *codep));
		break;

	case C_EXPR:
		while (*codep != C_END) {
			(*pcp)++;
			switch (*codep++) {

			case C_VAR:
				printf("$%d ", *codep++);
				(*pcp)++;
				break;

			case C_CONST:
				printf("%g ", *(Constp + *codep++));
				(*pcp)++;
				break;

			case C_ADD:
				putchar('+');
				putchar(' ');
				break;

			case C_SUB:
				putchar('-');
				putchar(' ');
				break;

			case C_MUL:
				putchar('*');
				putchar(' ');
				break;

			case C_DIV:
				putchar('/');
				putchar(' ');
				break;

			case C_EXP:
				putchar('^');
				putchar(' ');
				break;

			case C_UMINUS:
				printf("U- ");
				break;

			case C_IFUNC:
				printf("(%s) ", Funcnames[*codep++]);
				(*pcp)++;
				break;
			}
		}
		break;
	}
	(*pcp)++;

	return(codep + 1);
}	/* end of expression() */
