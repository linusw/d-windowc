/* parser.y */

/*
 * YACC source to parse DPPL (Dynamic Picture Programming Language) code.
 */

/* 1985-11-29, Peter Andersson, Dataindustrier DIAB AB */



%start	completeprogram

%union {
	struct	tmpsymb	*symbval;	/* pointer to a symbol */
	double		fval;		/* a constant */
	int		str;		/* index to a string */
	int		subcode;	/* code for a reserved word */
}

%type	<subcode>	selector

%token			LOCAL
%token			IF
%token			ELSE
%token			BBEGIN
%token			END
%token			PICTURE
%token			DOT
%token			LINE
%token			BOX
%token			FILLBOX
%token			ELLIPSE
%token			PAINT
%token			STRING
%token			FOR
%token			LOGICAL
%token			IN
%token			OUT
%token			DESCRIBE
%token			SCONST
%token			SVAR
%token			SCOLOUR
%token			SFONT
%token			WHILE
%token			BREAK
%token			CONTINUE

%token	<fval>		CONST		/* a float constant */

%token	<str>		ISTRING		/* an index to a string */

%token	<symbval>	IDFIER		/* identifier */

%token			ASSIGN

%token			EXPONENT

%token			LESS
%token			LESSEQ
%token			GREATER
%token			GREATEQ
%token			EQUAL
%token			NOTEQ

%token			AND
%token			OR
%token			XOR
%token			IMP
%token			EQV
%token			NOT

%left	AND OR XOR IMP EQV
%left	NOT
%left	'+' '-'
%left	'*' '/'
%right	EXPONENT
%left	UMINUS

%%

		/*
		 * A complete program.
		 */
completeprogram	: program
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_PROGEND);
				PRINT1("Program end\n");
			}
		;

program		: /* empty */
		| declarations
		;

		/*
		 * One or several picture or primitive declarations.
		 */
declarations	: declaration
		| declarations declaration
		;

declaration	: picture
		| dotprimitive
		| lineprimitive
		| boxprimitive
		| fillboxprimitive
		| ellipseprimitive
		| paintprimitive
		| stringprimitive
		| declerr
			{
				errline("syntax error");
			}
		;

		/*
		 * Picture declaration.
		 */
picture		: picture1
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("Picture declaration end\n");
			}
		;

picture1	: picture2
			{

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		  pictbody END
		;

picture2	: picthead picture3
		| picthead pseudolist picture3
		;

picture3	: BBEGIN
		| BBEGIN locals
		;

		/*
		 * Picture declaration header.
		 */
picthead	: PICTURE IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of picture, and
				 * set up for a new list of local variables.
				 */
				Lastsymb = inssymb($2, (long)F_PICTURE);
				ins2pcod((ipc)C_PICTURE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Picture header\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();
			}
		| LOCAL PICTURE IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of picture, and
				 * set up for a new list of local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_PICTURE | F_LOCAL));
				ins2pcod((ipc)C_PICTURE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Picture header (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();
			}
		;

		/*
		 * Picture declaration body.
		 */
pictbody	: /* empty */
		| statements
		;

		/*
		 * One or more statements.
		 */
statements	: statement
		| statements statement
		;

statement	: forloop
		| whileloop
		| teststatement
		| assignstate
		| reference
		| BREAK ';'
			{
				ipc	*ins1pcod();

				if (Loopdepth <= 0) {
					errline("break statement outside loop");
				}
				ins1pcod((ipc)C_BREAK);
				PRINT1("Break statement\n");
			}
		| CONTINUE ';'
			{
				ipc	*ins1pcod();

				if (Loopdepth <= 0) {
					errline("continue statement outside loop");
				}
				ins1pcod((ipc)C_CONTINUE);
				PRINT1("Continue statement\n");
			}
		| ';'
		| staterr
			{
				errline("syntax error");
			}
		;

		/*
		 * Dot primitive declaration.
		 */
dotprimitive	: dothead BBEGIN dotbody END
		| dothead pseudoinlist BBEGIN dotbody END
		;

		/*
		 * Dot primitive declaration header.
		 */
dothead		: DOT IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of dot
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_DOT);
				ins2pcod((ipc)C_DOT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Dot primitive header\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL DOT IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of dot
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_DOT | F_LOCAL));
				ins2pcod((ipc)C_DOT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Dot primitive header (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * Dot primitive declaration body.
		 */
dotbody		: modexprpair expression ';'
		;

		/*
		 * Line primitive declaration.
		 */
lineprimitive	: linehead BBEGIN linebody END
		| linehead pseudoinlist BBEGIN linebody END
		;

		/*
		 * Line primitive declaration header.
		 */
linehead	: LINE IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of line
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_LINE);
				ins2pcod((ipc)C_LINE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Line primitive declaration\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL LINE IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of line
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_LINE | F_LOCAL));
				ins2pcod((ipc)C_LINE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Line primitive declaration (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * Line primitive declaration body.
		 */
linebody	: modexprpair modexprpair expression ';'
		;

		/*
		 * Box primitive declaration.
		 */
boxprimitive	: boxhead BBEGIN boxbody END
		| boxhead pseudoinlist BBEGIN boxbody END
		;

		/*
		 * Box primitive declaration header.
		 */
boxhead		: BOX IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of box
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_BOX);
				ins2pcod((ipc)C_BOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Box primitive declaration\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL BOX IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of box
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_BOX | F_LOCAL));
				ins2pcod((ipc)C_BOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Box primitive declaration (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * Box primitive declaration body.
		 */
boxbody		: modexprpair modexprpair expression ';'
		;

		/*
		 * Fillbox primitive declaration.
		 */
fillboxprimitive: fillboxhead BBEGIN fillboxbody END
		| fillboxhead pseudoinlist BBEGIN fillboxbody END
		;

		/*
		 * Fillbox primitive declaration header.
		 */
fillboxhead	: FILLBOX IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of fillbox
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_FILLBOX);
				ins2pcod((ipc)C_FILLBOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Fillbox primitive declaration\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL FILLBOX IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of fillbox
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_FILLBOX | F_LOCAL));
				ins2pcod((ipc)C_FILLBOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Fillbox primitive declaration (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * Fillbox primitive declaration body.
		 */
fillboxbody	: modexprpair modexprpair expression ';'
		;

		/*
		 * Ellipse primitive declaration.
		 */
ellipseprimitive: ellipsehead BBEGIN ellipsebody END
		| ellipsehead pseudoinlist BBEGIN ellipsebody END
		;

		/*
		 * Ellipse primitive declaration header.
		 */
ellipsehead	: ELLIPSE IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of ellipse
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_ELLIPSE);
				ins2pcod((ipc)C_ELLIPSE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Ellipse primitive declaration\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL ELLIPSE IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of ellipse
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_ELLIPSE | F_LOCAL));
				ins2pcod((ipc)C_ELLIPSE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Ellipse primitive declaration (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * Ellipse primitive declaration body.
		 */
ellipsebody	: modexprpair modexprpair expression ';'
		;

		/*
		 * Paint primitive declaration.
		 */
paintprimitive	: painthead BBEGIN paintbody END
		| painthead pseudoinlist BBEGIN paintbody END
		;

		/*
		 * Paint primitive declaration header.
		 */
painthead	: PAINT IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of paint
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_PAINT);
				ins2pcod((ipc)C_PAINT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Paint primitive declaration\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL PAINT IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of paint
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_PAINT | F_LOCAL));
				ins2pcod((ipc)C_PAINT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Paint primitive declaration (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * Paint primitive declaration body.
		 */
paintbody	: modexprpair expression ';'
		;

		/*
		 * String primitive declaration.
		 */
stringprimitive	: stringhead BBEGIN stringbody END
		| stringhead pseudoinlist BBEGIN stringbody END
		;

		/*
		 * String primitive declaration header.
		 */
stringhead	: STRING IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of string
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($2, (long)F_STRING);
				ins2pcod((ipc)C_STRING, (ipc)Lastsymb);
				initlocal();
				PRINT1("String primitive declaration\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		| LOCAL STRING IDFIER
			{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of string
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb($3, (long)(F_STRING | F_LOCAL));
				ins2pcod((ipc)C_STRING, (ipc)Lastsymb);
				initlocal();
				PRINT1("String primitive declaration (local)\n");
			}
		  '(' identifierlist1 ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			}
		;

		/*
		 * String primitive declaration body.
		 */
stringbody	: modexprpair expression ';' expression ';' ISTRING
			{
				ipc	*ins1pcod();

				/*
				 * Save index to the string.
				 */
				ins1pcod((ipc)$6);

				/*
				 * Make space for the expression count.
				 */
				Argcnt = 0;
				Ecntp = ins1pcod((ipc)0);
			}
		  stringbody2
			{
				/*
				 * Save the expression count.
				 */
				*Ecntp = Argcnt;

				/*
				 * Save largest string values count.
				 */
				if (Svalargs < Argcnt) {
					Svalargs = Argcnt;
				}
			}
		;

stringbody2	: ';'
		| sexprlist ';'
		;

		/*
		 * Pseudo declarations.
		 */
pseudolist	: inoutdesc
		| pseudolist inoutdesc
		;

pseudoinlist	: indesc
		| pseudoinlist indesc
		;

inoutdesc	: logicalin
		| logicalout
		| argdesc
		;

indesc		: logicalin
		| argdesc
		;

		/*
		 * Logical input pseudo statement.
		 */
logicalin	: LOGICAL IN CONST ',' CONST ';'
			{
				ipc	*ins1pcod();

				ins2pcod((ipc)C_LOGIN, (ipc)insconst($3));
				ins1pcod((ipc)insconst($5));
				PRINT1("Logical input declaration\n");
			}
		;

		/*
		 * Logical output pseudo statement.
		 */
logicalout	: LOGICAL OUT CONST ',' CONST ';'
			{
				ipc	*ins1pcod();

				ins2pcod((ipc)C_LOGOUT, (ipc)insconst($3));
				ins1pcod((ipc)insconst($5));
				PRINT1("Logical output declaration\n");
			}
		;

		/*
		 * Argument description pseudo statement.
		 */
argdesc		: DESCRIBE IDFIER ':' ISTRING ',' selector ',' CONST ';'
			{
				ipc	*ins1pcod();

				ins2pcod((ipc)C_DESCR, (ipc)localsymb($2));
				ins2pcod((ipc)$4, (ipc)$6);
				ins1pcod((ipc)insconst($8));
				PRINT1("Argument description\n");
			}
		;

selector	: SCONST
			{
				$$ = C_SCONST;
			}
		| SVAR
			{
				$$ = C_SVAR;
			}
		| SCOLOUR
			{
				$$ = C_SCOLOUR;
			}
		| SFONT
			{
				$$ = C_SFONT;
			}
		;

		/*
		 * One or several lines of local variable declarations.
		 */
locals		: local
		| locals local
		;

local		: LOCAL
			{
				PRINT1("Local variables declaration\n");
			}
		  identifierlist2 ';'
		;

		/*
		 * For loop statement.
		 */
forloop		: FOR
			{
				ipc	*ins1pcod();

				Loopdepth++;
				ins1pcod((ipc)C_FOR);
				PRINT1("For loop\n");
			}
		  '(' loopassign
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_1ASSIGN);
				PRINT1("End first assignment\n");
			}
		 ';' looptest
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_1TEST);
				PRINT1("End test\n");
			}
		 ';' loopassign
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_2ASSIGN);
				PRINT1("End last assignment\n");
			}
		 ')' BBEGIN statements END
			{
				ipc	*ins1pcod();

				Loopdepth--;
				ins1pcod((ipc)C_END);
				PRINT1("For loop end\n");
			}
		;

		/*
		 * Assignment used in a for loop body (it may be empty).
		 */
loopassign	: /* empty */
		| assignment
		;

		/*
		 * Logical test used in a for loop body (it may be empty).
		 */
looptest	: /* empty */
		| logicaltest
		;

		/*
		 * While loop statement.
		 */
whileloop	: WHILE
			{
				ipc	*ins1pcod();

				Loopdepth++;
				ins1pcod((ipc)C_WHILE);
				PRINT1("While loop\n");
			}
		  '(' logicaltest ')' BBEGIN statements END
			{
				ipc	*ins1pcod();

				Loopdepth--;
				ins1pcod((ipc)C_END);
				PRINT1("While loop end\n");
			}
		;

		/*
		 * Test statement, i.e.  if - else if - else.
		 */
teststatement	: if
		| if else
		| if elseif
		| if elseif else
		;

if		: IF
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_IF);
				PRINT1("If statement start\n");
			}
		  '(' logicaltest ')' BBEGIN statements END
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("If statement end\n");
			}
		;

elseif		: elseif1
		| elseif elseif1
		;

elseif1		: ELSE IF
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_ELIF);
				PRINT1("Else If statement start\n");
			}
		  '(' logicaltest ')' BBEGIN statements END
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("Else If statement end\n");
			}
		;

else		: ELSE
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_ELSE);
				PRINT1("Else statement\n");
			}
		  BBEGIN statements END
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("Else statement end\n");
			}
		;

		/*
		 * Picture or primitive reference.
		 */
reference	: IDFIER
			{
				hashpos	inssymb();

				Lastsymb = inssymb($1, (long)0);
				ins2pcod((ipc)C_REFER, (ipc)Lastsymb);
				Argcnt = 0;
				PRINT1("Reference\n");
			}
		  '(' expressionlist ')'
			{

				/*
				 * Save the number of arguments.
				 */
				argsave();
			}
		  position ';'
		;

		/*
		 * The position size and tilt of a refered picture or
		 * primitive.
		 */
position	: /* empty */
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOPOS);
				PRINT1("No position or tilt\n");
			}
		| expression4
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOTILT);
				PRINT1("Just position, no tilt\n");
			}
		| expression4 ',' expression
			{
				PRINT1("Both position and tilt\n");
			}
		;

expression4	: ',' expression ',' expression ',' expression ',' expression
		;

		/*
		 * Assignment statement.
		 */
assignstate	: assignment ';'
		;

		/*
		 * Assignment.
		 */
assignment	: IDFIER ASSIGN
			{
				ins2pcod((ipc)C_ASSIGN, (ipc)localsymb($1));
				PRINT1("Assignment\n");
			}
		  expression
		;

		/*
		 * Logical test expression.
		 */
logicaltest	: test
			{
				ipc	*ins1pcod();

				if (Letmpstack > Lestack) {
					Lestack = Letmpstack;
				}
				Letmpstack = 1;
				ins1pcod((ipc)C_TEST);
				PRINT1("TEST END\n");
			}
		;

test		: expression LESS expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_LESS);
				PRINT1("Less than\n");
			}
		| expression LESSEQ expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_LESSEQ);
				PRINT1("Less than or equal\n");
			}
		| expression GREATER expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_GRTR);
				PRINT1("Greater than\n");
			}
		| expression GREATEQ expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_GRTREQ);
				PRINT1("Greater than or equal\n");
			}
		| expression EQUAL expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_EQUAL);
				PRINT1("Equal\n");
			}
		| expression NOTEQ expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOTEQ);
				PRINT1("Not equal\n");
			}
		| test AND test
			{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_AND);
				PRINT1("And\n");
			}
		| test OR test
			{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_OR);
				PRINT1("Or\n");
			}
		| test XOR test
			{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_XOR);
				PRINT1("Xor\n");
			}
		| test IMP test
			{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_IMP);
				PRINT1("Imp\n");
			}
		| test EQV test
			{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_EQV);
				PRINT1("Eqv\n");
			}
		| NOT test
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOT);
				PRINT1("Not\n");
			}
		| '(' test ')'
		;

		/*
		 * A list of arithmetic expressions separated by commas.
		 */
expressionlist	: /* empty */
		| expression
		| expressionlist ',' expression
		;

		/*
		 * A list of arithmetic expressions separated by commas.
		 * A comma must precede the expressions.
		 */
sexprlist	: ',' expression
		| sexprlist ',' expression
		;

		/*
		 * Two expressions with modifier.
		 */
modexprpair	: modexpr ',' modexpr ';'
		;

		/*
		 * An expression with modifier (used in primitives).
		 */
modexpr		: expression
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)0);
				PRINT1("No modifier\n");
			}
		| expression ':' '+'
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_ADD);
				PRINT1("Plus modifier\n");
			}
		| expression ':' '-'
			{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_SUB);
				PRINT1("Minus modifier\n");
			}
		;

		/*
		 * Arithmetic expression.
		 */
expression	: expr
			{
				ipc	*ins1pcod();

				if (Etmpstack > Estack) {
					Estack = Etmpstack;
				}
				Etmpstack = 1;
				Argcnt++;	/* one more expression in list */
				ins1pcod((ipc)C_EXPR);
				PRINT1("EXPRESSION END\n");
			}
		;

expr		: CONST
			{
				Etmpstack++;
				ins2pcod((ipc)C_CONST, (ipc)insconst($1));
				PRINT1("Constant\n");
			}
		| IDFIER
			{
				Etmpstack++;
				ins2pcod((ipc)C_VAR, (ipc)localsymb($1));
				PRINT1("Identifier\n");
			}
		| IDFIER '(' expr ')'
			{
				int	code;

				Etmpstack += 2;
				if ((code = inbuilt($1)) < 0) {
					errline("unrecognized built in function");
				}
				ins2pcod((ipc)C_IFUNC, (ipc)code);
				PRINT1("Inbuilt function\n");
			}
		| expr '+' expr
			{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_ADD);
				PRINT1("Plus\n");
			}
		| expr '-' expr
			{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_SUB);
				PRINT1("Minus\n");
			}
		| expr '*' expr
			{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_MUL);
				PRINT1("Multiplication\n");
			}
		| expr '/' expr
			{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_DIV);
				PRINT1("Division\n");
			}
		| '-' expr %prec UMINUS
			{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_UMINUS);
				PRINT1("Unary minus\n");
			}
		| expr EXPONENT expr
			{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_EXP);
				PRINT1("Exponentiation\n");
			}
		| '(' expr ')'
		|
			{
				noyyerror = YES;
			}
		  error
			{
				errline("illegal expression");
			}
		;

		/*
		 * Identifier list containing zero, one, or more identifiers
		 * separated by commas.
		 */
identifierlist1	: identlist1
			{
				PRINT1("IDENTIFIER LIST END\n");
			}
		;

identlist1	: /* empty */
		| identlist2
		;

		/*
		 * Identifier list containing one or several identifiers
		 * separated by commas.
		 */
identifierlist2	: identlist2
			{
				PRINT1("IDENTIFIER LIST END\n");
			}
		;

identlist2	: identifier
		| identlist2 ',' identifier
		;

identifier	: IDFIER
			{
				inslocsymb($1);
				PRINT1("Identifier\n");
			}
		;

		/*
		 * The following are illegal when a declaration is suspected.
		 */
declerr		: tokenerr
		| IF
		| ELSE
		| BBEGIN
		| END
		| FOR
		| WHILE
		| BREAK
		| CONTINUE
		| ';'
		;

		/*
		 * The following are illegal when a statement is suspected.
		 */
staterr		: tokenerr
		| PICTURE
		| DOT
		| LINE
		| BOX
		| FILLBOX
		| ELLIPSE
		| PAINT
		| STRING
		;

		/*
		 * The following are illegal when a declaration or a statement
		 * is suspected.
		 */
tokenerr	: LOGICAL
		| IN
		| OUT
		| CONST
		| IDFIER
		| LESS
		| LESSEQ
		| GREATER
		| GREATEQ
		| EQUAL
		| NOTEQ
		| AND
		| OR
		| EXPONENT
		| '+'
		| '-'
		| '*'
		| '/'
		| ','
		| ':'
		;

%%

#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef PDEBUG
#define		PRINT1(a)	printf(a)
#define		PRINT2(a,b)	printf(a,b)
#define		PRINT3(a,b,c)	printf(a,b,c)
#else
#define		PRINT1(a)
#define		PRINT2(a,b)
#define		PRINT3(a,b,c)
printf() {}
#endif PDEBUG



/*
 * This function is called by the function yyparse() (produced by YACC) when
 * an error is encountered.
 */

static	int	noyyerror;

yyerror(s)
char	*s;
{
	if (noyyerror == NO) {
		fileline();
		errdisplay(s);
		errdisplay("\n");
	}
	noyyerror = NO;

	return;
}	/* end of yyerror() */
