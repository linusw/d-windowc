/* odump.c */

/*
 * This program dumps a file produced by the DPPL compiler - dpc - in a
 * readable format.
 * The syntax is:
 *
 *	odump file
 */

/* 1985-12-08, Peter Andersson, Dataindustrier DIAB AB */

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

struct	symbst	*symbols;	/* pointer to symbol table */
double		*constants;	/* pointer to constant table */
char		*strings;	/* pointer to strings */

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
	dpohead		head;		/* file header */
	char		*sbrk();

	if (argc != 2) {
		fprintf(stderr, "usage: %s file\n", *argv);
		exit(1);
	}
	filename = *(argv + 1);
	if ((fd = open(filename, 0)) < 0) {
		fprintf(stderr, "%s: cannot open\n", filename);
		exit(1);
	}
	if (read(fd, (char *)&head, sizeof(dpohead)) != sizeof(dpohead) || head.oh_magic != O_MAGIC) {
		fprintf(stderr, "%s: illegal file type\n", filename);
		exit(1);
	}
	if (head.oh_psz <= 0 || head.oh_ssz < 0 || head.oh_csz < 0 || head.oh_str < 0 ||
	    head.oh_assz < 0 || head.oh_lssz < 0 || head.oh_sargs < 0) {
		fprintf(stderr, "%s: illegal format\n", filename);
		exit(1);
	}

	/*
	 * Read the data from the file.
	 */
	size = head.oh_psz * sizeof(ipc) + head.oh_ssz * sizeof(struct symbst)
	       + head.oh_csz * sizeof(double) + head.oh_str * sizeof(char);
	if ((int)(p = sbrk(size + 2)) < 0) {
		fprintf(stderr, "%s: cannot allocate memory\n", *argv);
		exit(1);
	}
	if (read(fd, p, size + 2) != size) {
		fprintf(stderr, "%s: illegal format\n", filename);
		exit(1);
	}
	close(fd);
	symbols = (struct symbst *)(p + head.oh_psz * sizeof(ipc));
	constants = (double *)((char *)symbols + head.oh_ssz * sizeof(struct symbst));
	strings = (char *)(constants + head.oh_csz);

	/*
	 * Dump the pseudo code in a readable format.
	 */
	listprgrm((ipc *)p);

	exit(0);
}	/* end of main() */



/*
 * Dump the pseudo code in a readable format to the standard output.
 */

listprgrm(codep)
Register ipc	*codep;		/* pointer to start of pseudo code */
{
	int		pc;	/* program counter */
	Register int	cnt;	/* count */
	Register int	i;	/* counter */
	Register ipc	code;	/* psedo code */
	Register char	*cp;
	ipc		*expression();
	ipc		*testexpr();
	ipc		*mexpression();

	pc = 0;
	while (*codep != C_PROGEND) {

		switch (code = *codep++) {

		case C_PICTURE:
			cp = "picture";
			break;

		case C_DOT:
			cp = "dot";
			break;

		case C_LINE:
			cp = "line";
			break;

		case C_BOX:
			cp = "box";
			break;

		case C_FILLBOX:
			cp = "fillbox";
			break;

		case C_ELLIPSE:
			cp = "ellipse";
			break;

		case C_PAINT:
			cp = "paint";
			break;

		case C_STRING:
			cp = "string";
			break;
		}
		printf("%5d:  %s %s(", pc, cp, &(symbols + *codep)->s_name[0]);
		cnt = (symbols + *codep)->s_args;
		i = 0;
		if (cnt > 0) {
			while (cnt - 1 > i) {
				printf("$%d, ", i++);
			}
			printf("$%d", i++);
		}
		printf(")\n");
		cnt = (symbols + *codep++)->s_locals;
		pc += 2;

		while (*codep == C_LOGIN || *codep == C_LOGOUT || *codep == C_DESCR) {
			if (*codep != C_DESCR) {
				if (*codep == C_LOGIN) {
					cp = "in";
				}
				else {
					cp = "out";
				}
				printf("%5d:  logical %s %g, %g\n", pc, cp, *(constants + *(codep + 1)),
				       *(constants + *(codep + 2)));
				codep += 3;
				pc += 3;
			}
			else {
				switch (*(codep + 3)) {

				case C_SCONST:
					cp = "constant";
					break;

				case C_SVAR:
					cp = "variable";
					break;

				case C_SCOLOUR:
					cp = "colour";
					break;

				case C_SFONT:
					cp = "font";
					break;
				}
				printf("%5d:  describe $%d: \"%s\", %s, %g\n",
				       pc, (int)*(codep + 1), strings + *(codep + 2),
				       cp, *(constants + *(codep + 4)));
				codep += 5;
				pc += 5;
			}
		}

		switch (code) {

		case C_PICTURE:
			if (cnt > i) {
				printf("%5d:  local ", pc);
				while (cnt - 1 > i) {
					printf("$%d, ", i++);
				}
				printf("$%d\n", i);
			}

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

				case C_IFGOTO:
					printf("%5d:  IF FALSE GOTO %d (%d)  ", pc,
					       (int)(pc + *codep), (int)(pc + 1 + *(codep + 1)));
					codep += 2;
					pc += 3;
					codep = testexpr(codep, &pc);
					putchar('\n');
					break;

				case C_GOTO:
					printf("%5d:  GOTO %d\n", pc, (int)(pc + *codep++));
					pc += 2;
					break;

				case C_REFER:
					printf("%5d:  %s(", pc, &(symbols + *codep)->s_name[0]);
					cnt = (symbols + *codep++)->s_args;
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
			codep++;	/* skip picture end mark */
			pc++;
			break;

		case C_DOT:
		case C_PAINT:
			printf("%5d:  ", pc);
			codep = mexpression(codep, &pc);
			putchar(',');
			putchar(' ');
			codep = mexpression(codep, &pc);
			printf("\n%5d:  ", pc);
			codep = expression(codep, &pc);
			putchar('\n');
			break;

		case C_LINE:
		case C_BOX:
		case C_FILLBOX:
		case C_ELLIPSE:
			printf("%5d:  ", pc);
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

		case C_STRING:
			printf("%5d:  ", pc);
			codep = mexpression(codep, &pc);
			putchar(',');
			putchar(' ');
			codep = mexpression(codep, &pc);
			printf("\n%5d:  ", pc);
			codep = expression(codep, &pc);
			printf("\n%5d:  ", pc);
			codep = expression(codep, &pc);
			printf("\n%5d:  \"%s\"", pc++, strings + *codep++);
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
		if (*codep != C_PROGEND) {
			putchar('\n');
		}
	}	/* while (*codep != C_PROGEND) */

	return;
}	/* end of listprgrm() */



/*
 * Output a modified expression (used in primitives).
 */

ipc *
mexpression(codep, pcp)
Register ipc	*codep;		/* pointer to start of expression */
Register int	*pcp;		/* pointer to program counter */
{
	ipc	*expression();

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

ipc *
testexpr(codep, pcp)
Register ipc	*codep;		/* pointer to start of test expression */
Register int	*pcp;		/* pointer to program counter */
{
	ipc	*expression();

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

ipc *
expression(codep, pcp)
Register ipc	*codep;		/* pointer to start of expression */
Register int	*pcp;		/* pointer to program counter */
{
	(*pcp)++;	/* skip leading code */
	switch (*codep++) {

	case C_VAR:
		printf("$%d ", *codep);
		break;

	case C_CONST:
		printf("%g ", *(constants + *codep));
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
				printf("%g ", *(constants + *codep++));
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
