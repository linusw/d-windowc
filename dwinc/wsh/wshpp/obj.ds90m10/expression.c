
# line 14 "expression.y"
typedef union  {
	long	number;		/* the value of a numerical constant */
} YYSTYPE;
# define NUMBER 257
# define EXPRERR 258
# define LSHIFT 259
# define RSHIFT 260
# define UMINUS 261
# define POWER 262
#define yyclearin yychar = -1
#define yyerrok yyerrflag = 0
extern int yychar;
extern int yyerrflag;
#ifndef YYMAXDEPTH
#define YYMAXDEPTH 150
#endif
YYSTYPE yylval, yyval;
typedef int yytabelem;
# define YYERRCODE 256

# line 207 "expression.y"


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
yytabelem yyexca[] ={
-1, 1,
	0, -1,
	-2, 0,
	};
# define YYNPROD 20
# define YYLAST 292
yytabelem yyact[]={

    19,    12,    20,     1,    37,    17,    15,     0,    16,     0,
    18,    19,    12,     5,     0,     5,    17,    15,     6,    16,
     6,    18,     0,     8,     0,     9,     0,    19,    12,     0,
     0,     0,    17,    15,     8,    16,     9,    18,    19,    12,
     0,     0,    19,    17,    15,     0,    16,    17,    18,     0,
    19,    12,    18,     0,     0,    17,    15,    11,    16,    19,
    18,     0,     0,     0,    17,    15,    19,    16,    11,    18,
     0,    17,    15,     0,    16,     0,    18,     0,     0,     0,
     0,     0,     0,     0,    11,     0,     0,    10,     0,     0,
     0,     0,     0,     0,     0,    11,     0,     0,    10,     7,
     0,     7,     0,     0,     0,     0,     0,     0,     0,     2,
     0,     0,     0,     0,    10,    21,    22,    23,    24,    25,
    26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
    36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,    13,    14,     0,    20,     0,     0,     0,     3,
     4,     0,     4,    13,    14,     0,    20,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,    13,
    14,     0,    20,     0,     0,     0,     0,     0,     0,     0,
    13,    14,     0,    20,     0,     0,     0,    20,     0,     0,
     0,     0,    13,    14,     0,    20,     0,     0,     0,     0,
     0,    13,    14,     0,    20,     0,     0,     0,     0,     0,
     0,    20 };
yytabelem yypact[]={

   -27, -1000,   -26, -1000, -1000,   -25,   -25,   -25,   -25,   -25,
   -25,   -25,   -25,   -25,   -25,   -25,   -25,   -25,   -25,   -25,
   -25,   -37,  -260,  -260,   -10,   -10,     1,    13,    22,    29,
    29,     5,     5,  -260,  -260,  -260,  -260, -1000 };
yytabelem yypgo[]={

     0,     3,   109 };
yytabelem yyr1[]={

     0,     1,     1,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2 };
yytabelem yyr2[]={

     0,     3,     2,     3,     7,     7,     7,     7,     7,     7,
     7,     7,     7,     7,     7,     7,     7,     5,     5,     7 };
yytabelem yychk[]={

 -1000,    -1,    -2,   256,   257,    40,    45,   126,    60,    62,
   124,    94,    38,   259,   260,    43,    45,    42,    47,    37,
   262,    -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,
    -2,    -2,    -2,    -2,    -2,    -2,    -2,    41 };
yytabelem yydef[]={

     0,    -2,     1,     2,     3,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,    17,    18,     5,     6,     7,     8,     9,    10,
    11,    12,    13,    14,    15,    16,    19,     4 };
typedef struct { char *t_name; int t_val; } yytoktype;
#ifndef YYDEBUG
#	define YYDEBUG	0	/* don't allow debugging */
#endif

#if YYDEBUG

yytoktype yytoks[] =
{
	"NUMBER",	257,
	"EXPRERR",	258,
	"<",	60,
	">",	62,
	"|",	124,
	"^",	94,
	"&",	38,
	"LSHIFT",	259,
	"RSHIFT",	260,
	"+",	43,
	"-",	45,
	"*",	42,
	"/",	47,
	"%",	37,
	"UMINUS",	261,
	"~",	126,
	"POWER",	262,
	"-unknown-",	-1	/* ends search */
};

char * yyreds[] =
{
	"-no such reduction-",
	"expression : expr",
	"expression : error",
	"expr : NUMBER",
	"expr : '(' expr ')'",
	"expr : expr '<' expr",
	"expr : expr '>' expr",
	"expr : expr '|' expr",
	"expr : expr '^' expr",
	"expr : expr '&' expr",
	"expr : expr LSHIFT expr",
	"expr : expr RSHIFT expr",
	"expr : expr '+' expr",
	"expr : expr '-' expr",
	"expr : expr '*' expr",
	"expr : expr '/' expr",
	"expr : expr '%' expr",
	"expr : '-' expr",
	"expr : '~' expr",
	"expr : expr POWER expr",
};
#endif /* YYDEBUG */
#ident	"@(#)yacc:yaccpar	1.10"

/*
** Skeleton parser driver for yacc output
*/

/*
** yacc user known macros and defines
*/
#define YYERROR		goto yyerrlab
#define YYACCEPT	return(0)
#define YYABORT		return(1)
#define YYBACKUP( newtoken, newvalue )\
{\
	if ( yychar >= 0 || ( yyr2[ yytmp ] >> 1 ) != 1 )\
	{\
		yyerror( "syntax error - cannot backup" );\
		goto yyerrlab;\
	}\
	yychar = newtoken;\
	yystate = *yyps;\
	yylval = newvalue;\
	goto yynewstate;\
}
#define YYRECOVERING()	(!!yyerrflag)
#ifndef YYDEBUG
#	define YYDEBUG	1	/* make debugging available */
#endif

/*
** user known globals
*/
int yydebug;			/* set to 1 to get debugging */

/*
** driver internal defines
*/
#define YYFLAG		(-1000)

/*
** global variables used by the parser
*/
YYSTYPE yyv[ YYMAXDEPTH ];	/* value stack */
int yys[ YYMAXDEPTH ];		/* state stack */

YYSTYPE *yypv;			/* top of value stack */
int *yyps;			/* top of state stack */

int yystate;			/* current state */
int yytmp;			/* extra var (lasts between blocks) */

int yynerrs;			/* number of errors */
int yyerrflag;			/* error recovery flag */
int yychar;			/* current input token number */



/*
** yyparse - return 0 if worked, 1 if syntax error not recovered from
*/
int
yyparse()
{
	register YYSTYPE *yypvt;	/* top of value stack for $vars */

	/*
	** Initialize externals - yyparse may be called more than once
	*/
	yypv = &yyv[-1];
	yyps = &yys[-1];
	yystate = 0;
	yytmp = 0;
	yynerrs = 0;
	yyerrflag = 0;
	yychar = -1;

	goto yystack;
	{
		register YYSTYPE *yy_pv;	/* top of value stack */
		register int *yy_ps;		/* top of state stack */
		register int yy_state;		/* current state */
		register int  yy_n;		/* internal state number info */

		/*
		** get globals into registers.
		** branch to here only if YYBACKUP was called.
		*/
	yynewstate:
		yy_pv = yypv;
		yy_ps = yyps;
		yy_state = yystate;
		goto yy_newstate;

		/*
		** get globals into registers.
		** either we just started, or we just finished a reduction
		*/
	yystack:
		yy_pv = yypv;
		yy_ps = yyps;
		yy_state = yystate;

		/*
		** top of for (;;) loop while no reductions done
		*/
	yy_stack:
		/*
		** put a state and value onto the stacks
		*/
#if YYDEBUG
		/*
		** if debugging, look up token value in list of value vs.
		** name pairs.  0 and negative (-1) are special values.
		** Note: linear search is used since time is not a real
		** consideration while debugging.
		*/
		if ( yydebug )
		{
			register int yy_i;

			printf( "State %d, token ", yy_state );
			if ( yychar == 0 )
				printf( "end-of-file\n" );
			else if ( yychar < 0 )
				printf( "-none-\n" );
			else
			{
				for ( yy_i = 0; yytoks[yy_i].t_val >= 0;
					yy_i++ )
				{
					if ( yytoks[yy_i].t_val == yychar )
						break;
				}
				printf( "%s\n", yytoks[yy_i].t_name );
			}
		}
#endif /* YYDEBUG */
		if ( ++yy_ps >= &yys[ YYMAXDEPTH ] )	/* room on stack? */
		{
			yyerror( "yacc stack overflow" );
			YYABORT;
		}
		*yy_ps = yy_state;
		*++yy_pv = yyval;

		/*
		** we have a new state - find out what to do
		*/
	yy_newstate:
		if ( ( yy_n = yypact[ yy_state ] ) <= YYFLAG )
			goto yydefault;		/* simple state */
#if YYDEBUG
		/*
		** if debugging, need to mark whether new token grabbed
		*/
		yytmp = yychar < 0;
#endif
		if ( ( yychar < 0 ) && ( ( yychar = yylex() ) < 0 ) )
			yychar = 0;		/* reached EOF */
#if YYDEBUG
		if ( yydebug && yytmp )
		{
			register int yy_i;

			printf( "Received token " );
			if ( yychar == 0 )
				printf( "end-of-file\n" );
			else if ( yychar < 0 )
				printf( "-none-\n" );
			else
			{
				for ( yy_i = 0; yytoks[yy_i].t_val >= 0;
					yy_i++ )
				{
					if ( yytoks[yy_i].t_val == yychar )
						break;
				}
				printf( "%s\n", yytoks[yy_i].t_name );
			}
		}
#endif /* YYDEBUG */
		if ( ( ( yy_n += yychar ) < 0 ) || ( yy_n >= YYLAST ) )
			goto yydefault;
		if ( yychk[ yy_n = yyact[ yy_n ] ] == yychar )	/*valid shift*/
		{
			yychar = -1;
			yyval = yylval;
			yy_state = yy_n;
			if ( yyerrflag > 0 )
				yyerrflag--;
			goto yy_stack;
		}

	yydefault:
		if ( ( yy_n = yydef[ yy_state ] ) == -2 )
		{
#if YYDEBUG
			yytmp = yychar < 0;
#endif
			if ( ( yychar < 0 ) && ( ( yychar = yylex() ) < 0 ) )
				yychar = 0;		/* reached EOF */
#if YYDEBUG
			if ( yydebug && yytmp )
			{
				register int yy_i;

				printf( "Received token " );
				if ( yychar == 0 )
					printf( "end-of-file\n" );
				else if ( yychar < 0 )
					printf( "-none-\n" );
				else
				{
					for ( yy_i = 0;
						yytoks[yy_i].t_val >= 0;
						yy_i++ )
					{
						if ( yytoks[yy_i].t_val
							== yychar )
						{
							break;
						}
					}
					printf( "%s\n", yytoks[yy_i].t_name );
				}
			}
#endif /* YYDEBUG */
			/*
			** look through exception table
			*/
			{
				register int *yyxi = yyexca;

				while ( ( *yyxi != -1 ) ||
					( yyxi[1] != yy_state ) )
				{
					yyxi += 2;
				}
				while ( ( *(yyxi += 2) >= 0 ) &&
					( *yyxi != yychar ) )
					;
				if ( ( yy_n = yyxi[1] ) < 0 )
					YYACCEPT;
			}
		}

		/*
		** check for syntax error
		*/
		if ( yy_n == 0 )	/* have an error */
		{
			/* no worry about speed here! */
			switch ( yyerrflag )
			{
			case 0:		/* new error */
				yyerror( "syntax error" );
				goto skip_init;
			yyerrlab:
				/*
				** get globals into registers.
				** we have a user generated syntax type error
				*/
				yy_pv = yypv;
				yy_ps = yyps;
				yy_state = yystate;
				yynerrs++;
			skip_init:
			case 1:
			case 2:		/* incompletely recovered error */
					/* try again... */
				yyerrflag = 3;
				/*
				** find state where "error" is a legal
				** shift action
				*/
				while ( yy_ps >= yys )
				{
					yy_n = yypact[ *yy_ps ] + YYERRCODE;
					if ( yy_n >= 0 && yy_n < YYLAST &&
						yychk[yyact[yy_n]] == YYERRCODE)					{
						/*
						** simulate shift of "error"
						*/
						yy_state = yyact[ yy_n ];
						goto yy_stack;
					}
					/*
					** current state has no shift on
					** "error", pop stack
					*/
#if YYDEBUG
#	define _POP_ "Error recovery pops state %d, uncovers state %d\n"
					if ( yydebug )
						printf( _POP_, *yy_ps,
							yy_ps[-1] );
#	undef _POP_
#endif
					yy_ps--;
					yy_pv--;
				}
				/*
				** there is no state on stack with "error" as
				** a valid shift.  give up.
				*/
				YYABORT;
			case 3:		/* no shift yet; eat a token */
#if YYDEBUG
				/*
				** if debugging, look up token in list of
				** pairs.  0 and negative shouldn't occur,
				** but since timing doesn't matter when
				** debugging, it doesn't hurt to leave the
				** tests here.
				*/
				if ( yydebug )
				{
					register int yy_i;

					printf( "Error recovery discards " );
					if ( yychar == 0 )
						printf( "token end-of-file\n" );
					else if ( yychar < 0 )
						printf( "token -none-\n" );
					else
					{
						for ( yy_i = 0;
							yytoks[yy_i].t_val >= 0;
							yy_i++ )
						{
							if ( yytoks[yy_i].t_val
								== yychar )
							{
								break;
							}
						}
						printf( "token %s\n",
							yytoks[yy_i].t_name );
					}
				}
#endif /* YYDEBUG */
				if ( yychar == 0 )	/* reached EOF. quit */
					YYABORT;
				yychar = -1;
				goto yy_newstate;
			}
		}/* end if ( yy_n == 0 ) */
		/*
		** reduction by production yy_n
		** put stack tops, etc. so things right after switch
		*/
#if YYDEBUG
		/*
		** if debugging, print the string that is the user's
		** specification of the reduction which is just about
		** to be done.
		*/
		if ( yydebug )
			printf( "Reduce by (%d) \"%s\"\n",
				yy_n, yyreds[ yy_n ] );
#endif
		yytmp = yy_n;			/* value to switch over */
		yypvt = yy_pv;			/* $vars top of value stack */
		/*
		** Look in goto table for next state
		** Sorry about using yy_state here as temporary
		** register variable, but why not, if it works...
		** If yyr2[ yy_n ] doesn't have the low order bit
		** set, then there is no action to be done for
		** this reduction.  So, no saving & unsaving of
		** registers done.  The only difference between the
		** code just after the if and the body of the if is
		** the goto yy_stack in the body.  This way the test
		** can be made before the choice of what to do is needed.
		*/
		{
			/* length of production doubled with extra bit */
			register int yy_len = yyr2[ yy_n ];

			if ( !( yy_len & 01 ) )
			{
				yy_len >>= 1;
				yyval = ( yy_pv -= yy_len )[1];	/* $$ = $1 */
				yy_state = yypgo[ yy_n = yyr1[ yy_n ] ] +
					*( yy_ps -= yy_len ) + 1;
				if ( yy_state >= YYLAST ||
					yychk[ yy_state =
					yyact[ yy_state ] ] != -yy_n )
				{
					yy_state = yyact[ yypgo[ yy_n ] ];
				}
				goto yy_stack;
			}
			yy_len >>= 1;
			yyval = ( yy_pv -= yy_len )[1];	/* $$ = $1 */
			yy_state = yypgo[ yy_n = yyr1[ yy_n ] ] +
				*( yy_ps -= yy_len ) + 1;
			if ( yy_state >= YYLAST ||
				yychk[ yy_state = yyact[ yy_state ] ] != -yy_n )
			{
				yy_state = yyact[ yypgo[ yy_n ] ];
			}
		}
					/* save until reenter driver code */
		yystate = yy_state;
		yyps = yy_ps;
		yypv = yy_pv;
	}
	/*
	** code supplied by user is placed in this switch
	*/
	switch( yytmp )
	{
		
case 1:
# line 35 "expression.y"
{ Glbl.resexpr = yypvt[-0].number; } break;
case 3:
# line 39 "expression.y"
{ yyval.number = yypvt[-0].number; } break;
case 4:
# line 40 "expression.y"
{ yyval.number = yypvt[-1].number; } break;
case 5:
# line 42 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					if (yypvt[-2].number < yypvt[-0].number) {
						yyval.number = yypvt[-2].number;
					}
					else {
						yyval.number = yypvt[-0].number;
					}
				}
				else {
					if ((unsigned long)yypvt[-2].number < (unsigned long)yypvt[-0].number) {
						yyval.number = yypvt[-2].number;
					}
					else {
						yyval.number = yypvt[-0].number;
					}
				}
			} break;
case 6:
# line 61 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					if (yypvt[-2].number > yypvt[-0].number) {
						yyval.number = yypvt[-2].number;
					}
					else {
						yyval.number = yypvt[-0].number;
					}
				}
				else {
					if ((unsigned long)yypvt[-2].number > (unsigned long)yypvt[-0].number) {
						yyval.number = yypvt[-2].number;
					}
					else {
						yyval.number = yypvt[-0].number;
					}
				}
			} break;
case 7:
# line 80 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number | yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number | (unsigned long)yypvt[-0].number;
				}
			} break;
case 8:
# line 89 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number ^ yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number ^ (unsigned long)yypvt[-0].number;
				}
			} break;
case 9:
# line 98 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number & yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number & (unsigned long)yypvt[-0].number;
				}
			} break;
case 10:
# line 107 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number << yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number << (unsigned long)yypvt[-0].number;
				}
			} break;
case 11:
# line 116 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number >> yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number >> (unsigned long)yypvt[-0].number;
				}
			} break;
case 12:
# line 125 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number + yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number + (unsigned long)yypvt[-0].number;
				}
			} break;
case 13:
# line 134 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number - yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number - (unsigned long)yypvt[-0].number;
				}
			} break;
case 14:
# line 143 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number * yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number * (unsigned long)yypvt[-0].number;
				}
			} break;
case 15:
# line 152 "expression.y"
{
				if (yypvt[-0].number == 0) {
					Glbl.diverr = YES;
				}
				else if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number / yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number / (unsigned long)yypvt[-0].number;
				}
			} break;
case 16:
# line 164 "expression.y"
{
				if (yypvt[-0].number == 0) {
					Glbl.diverr = YES;
				}
				else if (Glbl.exptype == SIGNED) {
					yyval.number = yypvt[-2].number % yypvt[-0].number;
				}
				else {
					yyval.number = (unsigned long)yypvt[-2].number % (unsigned long)yypvt[-0].number;
				}
			} break;
case 17:
# line 176 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = -yypvt[-0].number;
				}
				else {
					yyval.number = -(unsigned long)yypvt[-0].number;
				}
			} break;
case 18:
# line 185 "expression.y"
{
				if (Glbl.exptype == SIGNED) {
					yyval.number = ~yypvt[-0].number;
				}
				else {
					yyval.number = ~(unsigned long)yypvt[-0].number;
				}
			} break;
case 19:
# line 194 "expression.y"
{
				long	ipower();
				long	uipower();

				if (Glbl.exptype == SIGNED) {
					yyval.number = ipower(yypvt[-2].number, yypvt[-0].number);
				}
				else {
					yyval.number = uipower((unsigned long)yypvt[-2].number, (unsigned long)yypvt[-0].number);
				}
			} break;
	}
	goto yystack;		/* reset registers in driver code */
}
