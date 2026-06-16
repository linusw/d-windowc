/* expression.y */

/*
 * YACC source used to parse arithmetic expressions in the window shell
 * preprocessor - wshpp.
 */

/* 1986-09-05, Peter Andersson, Dataindustrier DIAB AB */



%start	expression

%union {
	long	number;		/* the value of a numerical constant */
}

%type	<number>	expr

%token	<number>	NUMBER
%token			EXPRERR

%left	'<' '>'
%left	'|'
%left	'^'
%left	'&'
%left	LSHIFT RSHIFT
%left	'+' '-'
%left	'*' '/' '%'
%right	UMINUS '~'
%right	POWER

%%

expression	: expr		{ Glbl.resexpr = $1; }
		| error
		;

expr		: NUMBER	{ $$ = $1; }
		| '(' expr ')'	{ $$ = $2; }
		| expr '<' expr
			{
				if (Glbl.exptype == SIGNED) {
					if ($1 < $3) {
						$$ = $1;
					}
					else {
						$$ = $3;
					}
				}
				else {
					if ((unsigned long)$1 < (unsigned long)$3) {
						$$ = $1;
					}
					else {
						$$ = $3;
					}
				}
			}
		| expr '>' expr
			{
				if (Glbl.exptype == SIGNED) {
					if ($1 > $3) {
						$$ = $1;
					}
					else {
						$$ = $3;
					}
				}
				else {
					if ((unsigned long)$1 > (unsigned long)$3) {
						$$ = $1;
					}
					else {
						$$ = $3;
					}
				}
			}
		| expr '|' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 | $3;
				}
				else {
					$$ = (unsigned long)$1 | (unsigned long)$3;
				}
			}
		| expr '^' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 ^ $3;
				}
				else {
					$$ = (unsigned long)$1 ^ (unsigned long)$3;
				}
			}
		| expr '&' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 & $3;
				}
				else {
					$$ = (unsigned long)$1 & (unsigned long)$3;
				}
			}
		| expr LSHIFT expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 << $3;
				}
				else {
					$$ = (unsigned long)$1 << (unsigned long)$3;
				}
			}
		| expr RSHIFT expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 >> $3;
				}
				else {
					$$ = (unsigned long)$1 >> (unsigned long)$3;
				}
			}
		| expr '+' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 + $3;
				}
				else {
					$$ = (unsigned long)$1 + (unsigned long)$3;
				}
			}
		| expr '-' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 - $3;
				}
				else {
					$$ = (unsigned long)$1 - (unsigned long)$3;
				}
			}
		| expr '*' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = $1 * $3;
				}
				else {
					$$ = (unsigned long)$1 * (unsigned long)$3;
				}
			}
		| expr '/' expr
			{
				if ($3 == 0) {
					Glbl.diverr = YES;
				}
				else if (Glbl.exptype == SIGNED) {
					$$ = $1 / $3;
				}
				else {
					$$ = (unsigned long)$1 / (unsigned long)$3;
				}
			}
		| expr '%' expr
			{
				if ($3 == 0) {
					Glbl.diverr = YES;
				}
				else if (Glbl.exptype == SIGNED) {
					$$ = $1 % $3;
				}
				else {
					$$ = (unsigned long)$1 % (unsigned long)$3;
				}
			}
		| '-' expr %prec UMINUS
			{
				if (Glbl.exptype == SIGNED) {
					$$ = -$2;
				}
				else {
					$$ = -(unsigned long)$2;
				}
			}
		| '~' expr
			{
				if (Glbl.exptype == SIGNED) {
					$$ = ~$2;
				}
				else {
					$$ = ~(unsigned long)$2;
				}
			}
		| expr POWER expr
			{
				long	ipower();
				long	uipower();

				if (Glbl.exptype == SIGNED) {
					$$ = ipower($1, $3);
				}
				else {
					$$ = uipower((unsigned long)$1, (unsigned long)$3);
				}
			}
		;

%%

#include	<dwinc.h>
#include	"../h/wsh.h"
#include	"wshpp_defs.h"
#include	"wshpp_type.h"
#include	"wshpp_glbl.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function is called by the function yyparse() (produced by YACC) when
 * an error is encountered.
 */

yyerror(s)
char	*s;
{
	Glbl.experr = YES;

	return;
}	/* end of yyerror() */



/*
 * This function is called by yyparse() (produced by YACC) to obtain the next
 * token.
 */

int
yylex()
{
	Register int	c;	/* character read from file */
	Register int	i;	/* index */
	Register int	tmp;	/* temporary */
	Register int	size;	/* current size of constant name buffer */
	Register char	*cp1;	/* used to collect constant name */
	char		*cp2;	/* used to collect constant name */
	Register char	*cp3;	/* used to collect constant name */
	Register char	*cp4;	/* used to collect constant name */
	long		getdec();
	long		getoct();
	long		gethex();
	long		getbin();
	char		*allocmem();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	switch (c) {

	case '(':
	case ')':
	case '|':
	case '^':
	case '&':
	case '-':
	case '+':
	case '%':
	case '/':
	case '~':
		return(c);

	case '*':
		if ((c = creadchar()) == '*') {
			return(POWER);
		}
		backchar(c);
		return('*');

	case '>':
		if ((c = creadchar()) == '>') {
			return(RSHIFT);
		}
		backchar(c);
		return('>');

	case '<':
		if ((c = creadchar()) == '<') {
			return(LSHIFT);
		}
		backchar(c);
		return('<');

	default:
		if (c == '\n' || c == EOFILE || c == ',' || c == ':' || c == '#') {

			/*
			 * All valid expressions must end in this way.
			 */
			backchar(c);
			return(0);
		}

		/*
		 * Check if it is a number.
		 */
		if (c >= '1' && c <= '9') {
			backchar(c);
			yylval.number = getdec();
		}
		else if (c == '0') {

			/*
			 * It is an octal or a hexadecimal number.
			 */
			c = creadchar();
			backchar(c);
			if (c >= '0' && c <= '9') {
				yylval.number = getoct();
			}
			else if (c == 'x' || c == 'X') {
				c = creadchar();
				yylval.number = gethex();
			}
			else if (c == 'b' || c == 'B') {
				c = creadchar();
				yylval.number = getbin();
			}
			else {
				yylval.number = (long)0;
			}
		}
		else if ((c >= 'A' && c <= 'Z') || c == '_') {

			/*
			 * It is a constant, collect the name of it.
			 */
			i = 0;
			size = 0;
			do {
				if (i >= size) {
					size += CONBLOCK;
					cp2 = allocmem(size);
					if (i > 0) {
						cp4 = cp2;
						cp3 = cp1;
						tmp = i;
						do {
							*cp4++ = *cp3++;
						} while (--tmp > 0);
						free(cp1);
					}
					cp1 = cp2;
				}
				*(cp1 + i++) = c;
			} while (((c = creadchar()) >= 'A' && c <= 'Z') ||
				 (c >= '0' && c <='9') || c == '_');
			backchar(c);
			*(cp1 + i) = '\0';
			if (getconst(cp1, &yylval.number) != NO) {
				Glbl.udeferr = YES;
			}
		}
		else if (c == '\'') {

			/*
			 * It may be a character constant.
			 */
			c = creadchar();
			if (c == '\\') {
				yylval.number = (long)esccnv();
			}
			else {
				yylval.number = (long)c;
			}
			if (c == '\'' || c < ' ') {
				goto error;
			}
			if ((c = creadchar()) != '\'') {
				backchar(c);
				goto error;
			}
		}
		else {
			goto error;
		}

		return(NUMBER);
	}

error:
	Glbl.experr = YES;
	return(EXPRERR);
}	/* end of yylex() */
