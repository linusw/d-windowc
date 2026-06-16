
# line 13 "parser.y"
typedef union  {
	struct	tmpsymb	*symbval;	/* pointer to a symbol */
	double		fval;		/* a constant */
	int		str;		/* index to a string */
	int		subcode;	/* code for a reserved word */
} YYSTYPE;
# define LOCAL 257
# define IF 258
# define ELSE 259
# define BBEGIN 260
# define END 261
# define PICTURE 262
# define DOT 263
# define LINE 264
# define BOX 265
# define FILLBOX 266
# define ELLIPSE 267
# define PAINT 268
# define STRING 269
# define FOR 270
# define LOGICAL 271
# define IN 272
# define OUT 273
# define DESCRIBE 274
# define SCONST 275
# define SVAR 276
# define SCOLOUR 277
# define SFONT 278
# define WHILE 279
# define BREAK 280
# define CONTINUE 281
# define CONST 282
# define ISTRING 283
# define IDFIER 284
# define ASSIGN 285
# define EXPONENT 286
# define LESS 287
# define LESSEQ 288
# define GREATER 289
# define GREATEQ 290
# define EQUAL 291
# define NOTEQ 292
# define AND 293
# define OR 294
# define XOR 295
# define IMP 296
# define EQV 297
# define NOT 298
# define UMINUS 299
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

# line 1436 "parser.y"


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
yytabelem yyexca[] ={
-1, 1,
	0, -1,
	-2, 0,
-1, 156,
	40, 134,
	-2, 210,
-1, 288,
	256, 178,
	-2, 158,
-1, 396,
	59, 118,
	-2, 178,
	};
# define YYNPROD 226
# define YYLAST 899
yytabelem yyact[]={

   111,   142,   294,   112,   141,   155,   323,   326,    57,    55,
    59,    56,   197,    58,   365,   366,   367,   368,   369,   235,
   291,   325,   327,   395,    60,    31,   370,   371,   372,   373,
   374,   375,   295,   175,   174,   173,   172,   171,   330,   170,
   266,   195,   193,   115,   194,   169,   196,   168,   315,   195,
   193,   195,   194,   409,   196,   121,   196,   107,    98,   195,
   193,    97,   194,    96,   196,    95,    94,    93,   116,    84,
   269,   415,   354,   115,   316,   254,   203,   358,   359,   360,
   361,   101,   139,   136,   120,   187,   120,   133,   130,   127,
   231,   281,   106,    69,    69,    70,    70,    70,    69,    69,
    69,    70,    70,    70,   124,   201,   279,   277,   275,   273,
   190,   118,   286,   271,   267,    69,   223,   220,    70,   199,
   200,   217,    69,    81,   186,    70,    85,    86,    87,    88,
    89,    90,    91,    92,    69,    79,   218,    70,   214,   221,
    77,    75,    73,   224,   211,   208,    69,    71,    64,    70,
   205,    69,    69,    69,    70,    70,    70,   189,    69,    69,
   452,    70,    70,   432,   414,   397,   332,   122,   293,   232,
   229,   110,   185,   137,   134,   108,   438,   429,    68,   440,
   131,   433,    67,   425,   396,   102,    99,   393,   362,   356,
   353,   437,   427,   321,   128,   320,   319,   260,   261,   262,
   263,   264,   265,   318,   125,   314,   280,   270,   278,   256,
   272,   233,   226,   274,   225,   204,   276,   192,   258,   381,
   259,   453,   382,    34,    23,    24,    25,    26,    62,    33,
    35,    36,    37,    38,    39,    40,    27,    41,    42,    43,
   105,   449,   443,   434,   103,    28,    29,    30,    44,   423,
    45,   394,    54,    46,    47,    48,    49,    50,    51,    52,
    53,    57,    55,    59,    56,   338,    58,   304,   305,   306,
   307,   308,   309,   317,   312,   268,   313,    60,   150,   105,
   113,   322,   114,   103,   328,   197,   183,   182,   324,   334,
   335,   328,   207,   197,   202,   197,   329,   191,   336,    57,
    55,    59,    56,   197,    58,   365,   366,   367,   368,   369,
   113,   219,   114,   222,   216,    60,   150,   339,   340,   341,
   342,   343,   344,   345,   346,   213,   450,   420,   392,   391,
   328,   328,   210,   390,   378,   389,   388,   380,   387,   386,
   385,   384,    57,    55,    59,    56,   383,    58,   364,   355,
    66,   352,   376,   377,   351,   350,   349,   252,    60,   150,
   348,   347,   337,   257,   379,   303,   328,   328,   328,   328,
   328,   403,   404,   405,   406,   407,   408,   302,   301,   300,
   328,   299,   224,   413,   298,   297,   296,   410,   398,   399,
   400,   401,   402,    57,    55,    59,    56,   328,    58,   290,
   285,   284,   419,   288,   418,   283,   282,   255,   251,    60,
   150,   250,   249,   248,   247,   246,   119,   237,   198,   424,
   292,   224,   311,   119,   435,   119,   224,   119,     4,   119,
   439,   119,    63,   119,   117,   442,   289,   441,   422,   444,
   421,   157,    22,   224,   447,    22,   324,   445,    65,   412,
   451,   333,   234,   287,   455,   331,   224,   454,    57,    55,
    59,    56,   236,    58,   230,    72,    74,    76,    78,    80,
    82,   154,   228,   448,    60,   150,   430,   166,   417,   363,
   456,   158,   159,   160,   161,   162,   163,   164,   165,   152,
    41,    42,    43,   227,   310,   253,   104,   428,   153,   148,
   149,    44,   426,   156,   416,    54,    46,    47,    48,    49,
    50,    51,    52,    53,   245,   166,   181,    21,   446,   158,
   159,   160,   161,   162,   163,   164,   165,   152,    41,    42,
    43,   244,   180,    20,   243,   179,   153,   148,   149,    44,
    19,   156,   242,    54,    46,    47,    48,    49,    50,    51,
    52,    53,   178,    18,   241,   177,    17,   240,   166,   176,
    16,   436,   158,   159,   160,   161,   162,   163,   164,   165,
   152,    41,    42,    43,   239,   167,    15,   151,   147,   153,
   148,   149,    44,   146,   156,   145,    54,    46,    47,    48,
    49,    50,    51,    52,    53,   144,   143,   238,   188,   184,
   100,    61,   140,    83,    32,    14,    13,    12,    11,   166,
    10,     9,   431,   158,   159,   160,   161,   162,   163,   164,
   165,   152,    41,    42,    43,     8,     7,     6,     5,     3,
   153,   148,   149,    44,     2,   156,   357,    54,    46,    47,
    48,    49,    50,    51,    52,    53,    57,    55,    59,    56,
   109,    58,     1,     0,     0,     0,     0,     0,     0,     0,
     0,     0,    60,   150,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,   166,     0,     0,   411,   158,   159,
   160,   161,   162,   163,   164,   165,   152,    41,    42,    43,
     0,     0,     0,     0,     0,   153,   148,   149,    44,     0,
   156,     0,    54,    46,    47,    48,    49,    50,    51,    52,
    53,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,   123,     0,   126,     0,   129,     0,   132,     0,
   135,     0,   138,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,   206,   123,     0,   209,   126,     0,
   212,   129,     0,   215,   132,     0,     0,   135,     0,     0,
   138,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,   166,     0,     0,     0,   158,   159,   160,   161,
   162,   163,   164,   165,   152,    41,    42,    43,     0,     0,
     0,     0,     0,   153,   148,   149,    44,     0,   156,     0,
    54,    46,    47,    48,    49,    50,    51,    52,    53 };
yytabelem yypact[]={

   -34, -1000, -1000,   -34, -1000, -1000, -1000, -1000, -1000, -1000,
 -1000, -1000, -1000, -1000, -1000,  -112,  -113,  -118,  -119,  -120,
  -125,  -137, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,
 -1000, -1000, -1000,  -215,  -136,  -217,  -218,  -219,  -221,  -223,
  -226, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,
 -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,
 -1000,  -179,  -227, -1000,    28,  -149, -1000, -1000, -1000,  -186,
  -229,    28,  -156,    28,  -171,    28,  -172,    28,  -173,    28,
  -177,    28,  -178,   604, -1000,  -237,  -239,  -245,  -247,  -248,
  -249,  -250,  -251, -1000, -1000, -1000, -1000, -1000, -1000, -1000,
  -179,  -133, -1000, -1000, -1000, -1000,  -188, -1000,  -104,    28,
   253,   159,    17, -1000,   378,    28,    28,  -151,    28, -1000,
  -206,   157,  -111,    28,    28,  -116,    28,    28,  -117,    28,
    28,  -123,    28,    28,  -140,    28,    28,  -144,    28,    28,
  -145,   604, -1000, -1000, -1000, -1000, -1000, -1000,   155,   153,
 -1000, -1000, -1000, -1000,  -169,   152,  -266, -1000, -1000, -1000,
 -1000, -1000, -1000, -1000, -1000, -1000, -1000,   377, -1000, -1000,
 -1000, -1000, -1000, -1000, -1000, -1000,   375,   374,   373,   372,
   371,   368, -1000, -1000,  -133, -1000, -1000,  -207,   367, -1000,
   150,    28,   175,    28,    28,    28,    28,    28,    28, -1000,
    -1, -1000,  -147,   231,  -213, -1000,    28,  -148, -1000,    28,
  -152, -1000,    28,  -153, -1000,    28,  -154, -1000,   149,  -155,
 -1000,   147,  -170, -1000, -1000, -1000, -1000,   366,   365, -1000,
  -169,  -146, -1000, -1000,   363, -1000,   359,  -252,   346,   345,
   344,   341,   339,   338,   337,   325,  -252,  -252,  -252,  -252,
  -252,  -252, -1000,  -252,   230,  -252, -1000,   146, -1000, -1000,
     9,     9,  -274,  -274,  -274,     7, -1000, -1000,  -208,   229,
   144, -1000,   137, -1000,   136, -1000,   134, -1000, -1000, -1000,
    28, -1000,  -263,    -2, -1000, -1000, -1000,   -94,    28,    28,
    -2,   321, -1000,   221, -1000, -1000,  -252,  -252,  -252,  -252,
  -252,  -252,  -252,  -252,   320,   319,   315,   314,   313,   310,
   131,   221,  -210,   308, -1000, -1000,   130,  -198, -1000, -1000,
 -1000, -1000,   129, -1000, -1000,  -266,   307,  -279,  -261,    -2,
    -2,   324,   604,   178, -1000, -1000,   305, -1000,  -252,   299,
   298,   297,   295,   294,   292,   288,   287, -1000, -1000, -1000,
 -1000, -1000, -1000, -1000,   128, -1000, -1000,   207, -1000, -1000,
 -1000, -1000,  -260,   125,   -95,    -2,    -2,    -2,    -2,    -2,
    28,    28,    28,    28,    28,    28, -1000,    12,    -1,    -2,
   416, -1000,    28,   -96, -1000, -1000, -1000, -1000, -1000, -1000,
 -1000, -1000, -1000, -1000,  -211, -1000,    -2,   604, -1000, -1000,
 -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,
   286, -1000,   205, -1000,   604,   124,   133, -1000, -1000,   351,
   -97,   122,   199,    28,   300, -1000, -1000, -1000,   132,    28,
   120, -1000,   604, -1000,    28,   198, -1000, -1000,    28, -1000,
  -263,   257, -1000,    28, -1000, -1000, -1000,   197,   285,    28,
  -100,   177,   604,    28,   219, -1000, -1000 };
yytabelem yypgo[]={

     0,   652,   636,   634,   629,   428,   628,   627,   626,   625,
   611,   610,   608,   607,   606,   605,   604,   603,   602,   601,
   186,   600,   599,   598,    20,   597,     4,     1,   596,   595,
   585,   583,   578,   577,   576,   175,   448,   575,   574,   650,
     0,   560,   167,   559,   557,   556,   204,   555,   554,   553,
   194,   552,   542,   540,   180,   535,   534,   533,   174,   532,
   531,   517,   173,   516,   514,   504,   502,   497,   185,   350,
   182,   496,   178,   172,   495,   494,   493,     6,   479,   478,
   476,   473,     5,     7,   472,   471,   170,   464,   462,   169,
   455,   453,   452,   451,   449,   440,   438,   436,    22,   171,
     3,   434,   420,   168,     2,   441 };
yytabelem yyr1[]={

     0,     1,     3,     3,     4,     4,     5,     5,     5,     5,
     5,     5,     5,     5,     5,     6,    17,    15,    16,    16,
    20,    20,    23,    19,    25,    19,    18,    18,    26,    26,
    27,    27,    27,    27,    27,    27,    27,    27,    27,     7,
     7,    37,    34,    38,    34,    35,     8,     8,    43,    41,
    44,    41,    42,     9,     9,    47,    45,    48,    45,    46,
    10,    10,    51,    49,    52,    49,    50,    11,    11,    55,
    53,    56,    53,    54,    12,    12,    59,    57,    60,    57,
    58,    13,    13,    63,    61,    64,    61,    65,    62,    66,
    66,    21,    21,    36,    36,    68,    68,    68,    69,    69,
    70,    71,    72,     2,     2,     2,     2,    22,    22,    74,
    73,    76,    78,    80,    81,    28,    77,    77,    79,    79,
    84,    29,    30,    30,    30,    30,    88,    85,    87,    87,
    90,    89,    91,    86,    92,    94,    32,    95,    95,    95,
    96,    31,    97,    82,    83,    98,    98,    98,    98,    98,
    98,    98,    98,    98,    98,    98,    98,    98,    93,    93,
    93,    67,    67,    39,    99,    99,    99,    40,   100,   100,
   100,   100,   100,   100,   100,   100,   100,   100,   101,   100,
    24,   102,   102,    75,   103,   103,   104,    14,    14,    14,
    14,    14,    14,    14,    14,    14,    14,    33,    33,    33,
    33,    33,    33,    33,    33,    33,   105,   105,   105,   105,
   105,   105,   105,   105,   105,   105,   105,   105,   105,   105,
   105,   105,   105,   105,   105,   105 };
yytabelem yyr2[]={

     0,     3,     0,     2,     2,     4,     2,     2,     2,     2,
     2,     2,     2,     2,     3,     3,     1,     8,     4,     6,
     2,     4,     1,    13,     1,    15,     0,     2,     2,     4,
     2,     2,     2,     2,     2,     5,     5,     2,     3,     8,
    10,     1,    13,     1,    15,     6,     8,    10,     1,    13,
     1,    15,     8,     8,    10,     1,    13,     1,    15,     8,
     8,    10,     1,    13,     1,    15,     8,     8,    10,     1,
    13,     1,    15,     8,     8,    10,     1,    13,     1,    15,
     6,     8,    10,     1,    13,     1,    15,     1,    17,     2,
     4,     2,     4,     2,     4,     2,     2,     2,     2,     2,
    13,    13,    19,     3,     3,     3,     3,     2,     4,     1,
     8,     1,     1,     1,     1,    31,     0,     2,     0,     2,
     1,    17,     2,     4,     4,     6,     1,    17,     2,     4,
     1,    19,     1,    11,     1,     1,    16,     1,     3,     7,
    16,     4,     1,     8,     3,     7,     7,     7,     7,     7,
     7,     7,     7,     7,     7,     7,     5,     6,     0,     2,
     6,     4,     6,     8,     3,     7,     7,     3,     3,     3,
     9,     7,     7,     7,     7,     5,     7,     6,     1,     5,
     3,     0,     2,     3,     2,     6,     3,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2 };
yytabelem yychk[]={

 -1000,    -1,    -3,    -4,    -5,    -6,    -7,    -8,    -9,   -10,
   -11,   -12,   -13,   -14,   -15,   -34,   -41,   -45,   -49,   -53,
   -57,   -61,  -105,   258,   259,   260,   261,   270,   279,   280,
   281,    59,   -16,   263,   257,   264,   265,   266,   267,   268,
   269,   271,   272,   273,   282,   284,   287,   288,   289,   290,
   291,   292,   293,   294,   286,    43,    45,    42,    47,    44,
    58,   -19,   262,    -5,   260,   -36,   -69,   -70,   -72,   271,
   274,   260,   -36,   260,   -36,   260,   -36,   260,   -36,   260,
   -36,   260,   -36,   -17,   284,   262,   263,   264,   265,   266,
   267,   268,   269,   284,   284,   284,   284,   284,   284,   -20,
   -21,   260,   -68,   -70,   -71,   -72,   271,   284,   -35,   -39,
   -99,   -40,  -100,   282,   284,    45,    40,  -101,   260,   -69,
   272,   284,   -42,   -39,   260,   -46,   -39,   260,   -50,   -39,
   260,   -54,   -39,   260,   -58,   -39,   260,   -62,   -39,   260,
   -18,   -26,   -27,   -28,   -29,   -30,   -31,   -32,   280,   281,
    59,   -33,   270,   279,   -85,   -82,   284,  -105,   262,   263,
   264,   265,   266,   267,   268,   269,   258,   -37,   284,   284,
   284,   284,   284,   284,   284,   284,   -43,   -47,   -51,   -55,
   -59,   -63,   -20,   -68,   -22,   -73,   257,   273,   -23,   261,
   -40,    44,    58,    43,    45,    42,    47,   286,    40,  -100,
  -100,   256,   -35,   282,    58,   261,   -39,   -42,   261,   -39,
   -46,   261,   -39,   -50,   261,   -39,   -54,   261,   -40,   -58,
   261,   -40,   -62,   261,   -27,    59,    59,   -76,   -84,   -86,
   -87,   259,   -89,    59,   -92,   285,   -88,    40,   -25,   -38,
   -44,   -48,   -52,   -56,   -60,   -64,    40,    40,    40,    40,
    40,    40,   -73,   -74,   282,    40,    59,   -99,    43,    45,
  -100,  -100,  -100,  -100,  -100,  -100,    41,   261,    44,   283,
   -40,   261,   -40,   261,   -40,   261,   -40,   261,    59,   261,
    59,   261,    40,    40,   -86,   -89,   258,   -91,    40,   -97,
    40,   -24,  -102,  -103,  -104,   284,    40,    40,    40,    40,
    40,    40,    40,    40,   -24,   -24,   -24,   -24,   -24,   -24,
   -75,  -103,    44,   -24,    59,    41,   282,    44,    59,    59,
    59,    59,   -40,   -77,   -82,   284,   -83,   -98,   -40,   298,
    40,   -90,   260,   -93,   -40,   -40,   -83,    41,    44,   -24,
   -24,   -24,   -24,   -24,   -24,   -24,   -24,    41,    41,    41,
    41,    41,    41,    59,   282,    41,    59,    -2,   275,   276,
   277,   278,    59,   -78,    41,   293,   294,   295,   296,   297,
   287,   288,   289,   290,   291,   292,   -98,   -98,  -100,    40,
   -26,    41,    44,    41,  -104,    41,    41,    41,    41,    41,
    41,    41,    41,    59,    44,   283,    59,   260,   -98,   -98,
   -98,   -98,   -98,   -40,   -40,   -40,   -40,   -40,   -40,    41,
   -83,   261,   -94,   -40,   260,   282,   -65,   -79,   -83,   -26,
    41,   -95,   -96,    44,   -26,    59,   -66,    59,   -67,    44,
   -80,   261,   260,    59,    44,   -40,   261,    59,    44,   -40,
    59,   -26,   -40,    44,   -40,   -77,   261,   -40,   -81,    44,
    41,   -40,   260,    44,   -26,   -40,   261 };
yytabelem yydef[]={

     2,    -2,     1,     3,     4,     6,     7,     8,     9,    10,
    11,    12,    13,    14,    15,     0,     0,     0,     0,     0,
     0,     0,   187,   188,   189,   190,   191,   192,   193,   194,
   195,   196,    16,     0,     0,     0,     0,     0,     0,     0,
     0,   206,   207,   208,   209,   210,   211,   212,   213,   214,
   215,   216,   217,   218,   219,   220,   221,   222,   223,   224,
   225,     0,     0,     5,   178,     0,    93,    98,    99,     0,
     0,   178,     0,   178,     0,   178,     0,   178,     0,   178,
     0,   178,     0,    26,    41,     0,     0,     0,     0,     0,
     0,     0,     0,    48,    55,    62,    69,    76,    83,    18,
     0,    20,    91,    95,    96,    97,     0,    22,     0,   178,
     0,   164,   167,   168,   169,   178,   178,     0,   178,    94,
     0,     0,     0,   178,   178,     0,   178,   178,     0,   178,
   178,     0,   178,   178,     0,   178,   178,     0,   178,   178,
     0,    27,    28,    30,    31,    32,    33,    34,     0,     0,
    37,    38,   111,   120,   122,     0,    -2,   197,   198,   199,
   200,   201,   202,   203,   204,   205,   126,     0,    24,    43,
    50,    57,    64,    71,    78,    85,     0,     0,     0,     0,
     0,     0,    19,    92,    21,   107,   109,     0,     0,    39,
     0,   178,     0,   178,   178,   178,   178,   178,   178,   175,
     0,   179,     0,     0,     0,    46,   178,     0,    53,   178,
     0,    60,   178,     0,    67,   178,     0,    74,     0,     0,
    81,     0,     0,    17,    29,    35,    36,     0,     0,   123,
   124,   132,   128,   141,     0,   142,     0,   181,     0,     0,
     0,     0,     0,     0,     0,     0,   181,   181,   181,   181,
   181,   181,   108,     0,     0,   181,    45,     0,   165,   166,
   171,   172,   173,   174,   176,     0,   177,    40,     0,     0,
     0,    47,     0,    54,     0,    61,     0,    68,    80,    75,
   178,    82,   116,   178,   125,   129,   130,     0,    -2,   178,
   178,     0,   180,   182,   184,   186,   181,   181,   181,   181,
   181,   181,   181,   181,     0,     0,     0,     0,     0,     0,
     0,   183,     0,     0,   163,   170,     0,     0,    52,    59,
    66,    73,     0,   112,   117,     0,     0,   144,     0,   178,
   178,     0,     0,     0,   159,   143,     0,    42,     0,     0,
     0,     0,     0,     0,     0,     0,     0,    49,    56,    63,
    70,    77,    84,   110,     0,    23,   100,     0,   103,   104,
   105,   106,     0,     0,     0,   178,   178,   178,   178,   178,
   178,   178,   178,   178,   178,   178,   156,     0,   167,   178,
     0,   135,   178,     0,   185,    25,    44,    51,    58,    65,
    72,    79,    86,   101,     0,    87,    -2,     0,   151,   152,
   153,   154,   155,   145,   146,   147,   148,   149,   150,   157,
     0,   133,   137,   160,     0,     0,     0,   113,   119,     0,
     0,     0,   138,   178,     0,   102,    88,    89,     0,   178,
     0,   121,     0,   136,   178,     0,   127,    90,   178,   161,
   116,     0,   139,   178,   162,   114,   131,     0,     0,   178,
     0,     0,     0,   178,     0,   140,   115 };
typedef struct { char *t_name; int t_val; } yytoktype;
#ifndef YYDEBUG
#	define YYDEBUG	0	/* don't allow debugging */
#endif

#if YYDEBUG

yytoktype yytoks[] =
{
	"LOCAL",	257,
	"IF",	258,
	"ELSE",	259,
	"BBEGIN",	260,
	"END",	261,
	"PICTURE",	262,
	"DOT",	263,
	"LINE",	264,
	"BOX",	265,
	"FILLBOX",	266,
	"ELLIPSE",	267,
	"PAINT",	268,
	"STRING",	269,
	"FOR",	270,
	"LOGICAL",	271,
	"IN",	272,
	"OUT",	273,
	"DESCRIBE",	274,
	"SCONST",	275,
	"SVAR",	276,
	"SCOLOUR",	277,
	"SFONT",	278,
	"WHILE",	279,
	"BREAK",	280,
	"CONTINUE",	281,
	"CONST",	282,
	"ISTRING",	283,
	"IDFIER",	284,
	"ASSIGN",	285,
	"EXPONENT",	286,
	"LESS",	287,
	"LESSEQ",	288,
	"GREATER",	289,
	"GREATEQ",	290,
	"EQUAL",	291,
	"NOTEQ",	292,
	"AND",	293,
	"OR",	294,
	"XOR",	295,
	"IMP",	296,
	"EQV",	297,
	"NOT",	298,
	"+",	43,
	"-",	45,
	"*",	42,
	"/",	47,
	"UMINUS",	299,
	"-unknown-",	-1	/* ends search */
};

char * yyreds[] =
{
	"-no such reduction-",
	"completeprogram : program",
	"program : /* empty */",
	"program : declarations",
	"declarations : declaration",
	"declarations : declarations declaration",
	"declaration : picture",
	"declaration : dotprimitive",
	"declaration : lineprimitive",
	"declaration : boxprimitive",
	"declaration : fillboxprimitive",
	"declaration : ellipseprimitive",
	"declaration : paintprimitive",
	"declaration : stringprimitive",
	"declaration : declerr",
	"picture : picture1",
	"picture1 : picture2",
	"picture1 : picture2 pictbody END",
	"picture2 : picthead picture3",
	"picture2 : picthead pseudolist picture3",
	"picture3 : BBEGIN",
	"picture3 : BBEGIN locals",
	"picthead : PICTURE IDFIER",
	"picthead : PICTURE IDFIER '(' identifierlist1 ')'",
	"picthead : LOCAL PICTURE IDFIER",
	"picthead : LOCAL PICTURE IDFIER '(' identifierlist1 ')'",
	"pictbody : /* empty */",
	"pictbody : statements",
	"statements : statement",
	"statements : statements statement",
	"statement : forloop",
	"statement : whileloop",
	"statement : teststatement",
	"statement : assignstate",
	"statement : reference",
	"statement : BREAK ';'",
	"statement : CONTINUE ';'",
	"statement : ';'",
	"statement : staterr",
	"dotprimitive : dothead BBEGIN dotbody END",
	"dotprimitive : dothead pseudoinlist BBEGIN dotbody END",
	"dothead : DOT IDFIER",
	"dothead : DOT IDFIER '(' identifierlist1 ')'",
	"dothead : LOCAL DOT IDFIER",
	"dothead : LOCAL DOT IDFIER '(' identifierlist1 ')'",
	"dotbody : modexprpair expression ';'",
	"lineprimitive : linehead BBEGIN linebody END",
	"lineprimitive : linehead pseudoinlist BBEGIN linebody END",
	"linehead : LINE IDFIER",
	"linehead : LINE IDFIER '(' identifierlist1 ')'",
	"linehead : LOCAL LINE IDFIER",
	"linehead : LOCAL LINE IDFIER '(' identifierlist1 ')'",
	"linebody : modexprpair modexprpair expression ';'",
	"boxprimitive : boxhead BBEGIN boxbody END",
	"boxprimitive : boxhead pseudoinlist BBEGIN boxbody END",
	"boxhead : BOX IDFIER",
	"boxhead : BOX IDFIER '(' identifierlist1 ')'",
	"boxhead : LOCAL BOX IDFIER",
	"boxhead : LOCAL BOX IDFIER '(' identifierlist1 ')'",
	"boxbody : modexprpair modexprpair expression ';'",
	"fillboxprimitive : fillboxhead BBEGIN fillboxbody END",
	"fillboxprimitive : fillboxhead pseudoinlist BBEGIN fillboxbody END",
	"fillboxhead : FILLBOX IDFIER",
	"fillboxhead : FILLBOX IDFIER '(' identifierlist1 ')'",
	"fillboxhead : LOCAL FILLBOX IDFIER",
	"fillboxhead : LOCAL FILLBOX IDFIER '(' identifierlist1 ')'",
	"fillboxbody : modexprpair modexprpair expression ';'",
	"ellipseprimitive : ellipsehead BBEGIN ellipsebody END",
	"ellipseprimitive : ellipsehead pseudoinlist BBEGIN ellipsebody END",
	"ellipsehead : ELLIPSE IDFIER",
	"ellipsehead : ELLIPSE IDFIER '(' identifierlist1 ')'",
	"ellipsehead : LOCAL ELLIPSE IDFIER",
	"ellipsehead : LOCAL ELLIPSE IDFIER '(' identifierlist1 ')'",
	"ellipsebody : modexprpair modexprpair expression ';'",
	"paintprimitive : painthead BBEGIN paintbody END",
	"paintprimitive : painthead pseudoinlist BBEGIN paintbody END",
	"painthead : PAINT IDFIER",
	"painthead : PAINT IDFIER '(' identifierlist1 ')'",
	"painthead : LOCAL PAINT IDFIER",
	"painthead : LOCAL PAINT IDFIER '(' identifierlist1 ')'",
	"paintbody : modexprpair expression ';'",
	"stringprimitive : stringhead BBEGIN stringbody END",
	"stringprimitive : stringhead pseudoinlist BBEGIN stringbody END",
	"stringhead : STRING IDFIER",
	"stringhead : STRING IDFIER '(' identifierlist1 ')'",
	"stringhead : LOCAL STRING IDFIER",
	"stringhead : LOCAL STRING IDFIER '(' identifierlist1 ')'",
	"stringbody : modexprpair expression ';' expression ';' ISTRING",
	"stringbody : modexprpair expression ';' expression ';' ISTRING stringbody2",
	"stringbody2 : ';'",
	"stringbody2 : sexprlist ';'",
	"pseudolist : inoutdesc",
	"pseudolist : pseudolist inoutdesc",
	"pseudoinlist : indesc",
	"pseudoinlist : pseudoinlist indesc",
	"inoutdesc : logicalin",
	"inoutdesc : logicalout",
	"inoutdesc : argdesc",
	"indesc : logicalin",
	"indesc : argdesc",
	"logicalin : LOGICAL IN CONST ',' CONST ';'",
	"logicalout : LOGICAL OUT CONST ',' CONST ';'",
	"argdesc : DESCRIBE IDFIER ':' ISTRING ',' selector ',' CONST ';'",
	"selector : SCONST",
	"selector : SVAR",
	"selector : SCOLOUR",
	"selector : SFONT",
	"locals : local",
	"locals : locals local",
	"local : LOCAL",
	"local : LOCAL identifierlist2 ';'",
	"forloop : FOR",
	"forloop : FOR '(' loopassign",
	"forloop : FOR '(' loopassign ';' looptest",
	"forloop : FOR '(' loopassign ';' looptest ';' loopassign",
	"forloop : FOR '(' loopassign ';' looptest ';' loopassign ')' BBEGIN statements END",
	"loopassign : /* empty */",
	"loopassign : assignment",
	"looptest : /* empty */",
	"looptest : logicaltest",
	"whileloop : WHILE",
	"whileloop : WHILE '(' logicaltest ')' BBEGIN statements END",
	"teststatement : if",
	"teststatement : if else",
	"teststatement : if elseif",
	"teststatement : if elseif else",
	"if : IF",
	"if : IF '(' logicaltest ')' BBEGIN statements END",
	"elseif : elseif1",
	"elseif : elseif elseif1",
	"elseif1 : ELSE IF",
	"elseif1 : ELSE IF '(' logicaltest ')' BBEGIN statements END",
	"else : ELSE",
	"else : ELSE BBEGIN statements END",
	"reference : IDFIER",
	"reference : IDFIER '(' expressionlist ')'",
	"reference : IDFIER '(' expressionlist ')' position ';'",
	"position : /* empty */",
	"position : expression4",
	"position : expression4 ',' expression",
	"expression4 : ',' expression ',' expression ',' expression ',' expression",
	"assignstate : assignment ';'",
	"assignment : IDFIER ASSIGN",
	"assignment : IDFIER ASSIGN expression",
	"logicaltest : test",
	"test : expression LESS expression",
	"test : expression LESSEQ expression",
	"test : expression GREATER expression",
	"test : expression GREATEQ expression",
	"test : expression EQUAL expression",
	"test : expression NOTEQ expression",
	"test : test AND test",
	"test : test OR test",
	"test : test XOR test",
	"test : test IMP test",
	"test : test EQV test",
	"test : NOT test",
	"test : '(' test ')'",
	"expressionlist : /* empty */",
	"expressionlist : expression",
	"expressionlist : expressionlist ',' expression",
	"sexprlist : ',' expression",
	"sexprlist : sexprlist ',' expression",
	"modexprpair : modexpr ',' modexpr ';'",
	"modexpr : expression",
	"modexpr : expression ':' '+'",
	"modexpr : expression ':' '-'",
	"expression : expr",
	"expr : CONST",
	"expr : IDFIER",
	"expr : IDFIER '(' expr ')'",
	"expr : expr '+' expr",
	"expr : expr '-' expr",
	"expr : expr '*' expr",
	"expr : expr '/' expr",
	"expr : '-' expr",
	"expr : expr EXPONENT expr",
	"expr : '(' expr ')'",
	"expr : /* empty */",
	"expr : error",
	"identifierlist1 : identlist1",
	"identlist1 : /* empty */",
	"identlist1 : identlist2",
	"identifierlist2 : identlist2",
	"identlist2 : identifier",
	"identlist2 : identlist2 ',' identifier",
	"identifier : IDFIER",
	"declerr : tokenerr",
	"declerr : IF",
	"declerr : ELSE",
	"declerr : BBEGIN",
	"declerr : END",
	"declerr : FOR",
	"declerr : WHILE",
	"declerr : BREAK",
	"declerr : CONTINUE",
	"declerr : ';'",
	"staterr : tokenerr",
	"staterr : PICTURE",
	"staterr : DOT",
	"staterr : LINE",
	"staterr : BOX",
	"staterr : FILLBOX",
	"staterr : ELLIPSE",
	"staterr : PAINT",
	"staterr : STRING",
	"tokenerr : LOGICAL",
	"tokenerr : IN",
	"tokenerr : OUT",
	"tokenerr : CONST",
	"tokenerr : IDFIER",
	"tokenerr : LESS",
	"tokenerr : LESSEQ",
	"tokenerr : GREATER",
	"tokenerr : GREATEQ",
	"tokenerr : EQUAL",
	"tokenerr : NOTEQ",
	"tokenerr : AND",
	"tokenerr : OR",
	"tokenerr : EXPONENT",
	"tokenerr : '+'",
	"tokenerr : '-'",
	"tokenerr : '*'",
	"tokenerr : '/'",
	"tokenerr : ','",
	"tokenerr : ':'",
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
# line 85 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_PROGEND);
				PRINT1("Program end\n");
			} break;
case 14:
# line 113 "parser.y"
{
				errline("syntax error");
			} break;
case 15:
# line 122 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("Picture declaration end\n");
			} break;
case 16:
# line 131 "parser.y"
{

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 22:
# line 153 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of picture, and
				 * set up for a new list of local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_PICTURE);
				ins2pcod((ipc)C_PICTURE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Picture header\n");
			} break;
case 23:
# line 167 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();
			} break;
case 24:
# line 175 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of picture, and
				 * set up for a new list of local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_PICTURE | F_LOCAL));
				ins2pcod((ipc)C_PICTURE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Picture header (local)\n");
			} break;
case 25:
# line 189 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();
			} break;
case 35:
# line 218 "parser.y"
{
				ipc	*ins1pcod();

				if (Loopdepth <= 0) {
					errline("break statement outside loop");
				}
				ins1pcod((ipc)C_BREAK);
				PRINT1("Break statement\n");
			} break;
case 36:
# line 228 "parser.y"
{
				ipc	*ins1pcod();

				if (Loopdepth <= 0) {
					errline("continue statement outside loop");
				}
				ins1pcod((ipc)C_CONTINUE);
				PRINT1("Continue statement\n");
			} break;
case 38:
# line 239 "parser.y"
{
				errline("syntax error");
			} break;
case 41:
# line 255 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of dot
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_DOT);
				ins2pcod((ipc)C_DOT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Dot primitive header\n");
			} break;
case 42:
# line 270 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 43:
# line 283 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of dot
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_DOT | F_LOCAL));
				ins2pcod((ipc)C_DOT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Dot primitive header (local)\n");
			} break;
case 44:
# line 298 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 48:
# line 329 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of line
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_LINE);
				ins2pcod((ipc)C_LINE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Line primitive declaration\n");
			} break;
case 49:
# line 344 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 50:
# line 357 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of line
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_LINE | F_LOCAL));
				ins2pcod((ipc)C_LINE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Line primitive declaration (local)\n");
			} break;
case 51:
# line 372 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 55:
# line 403 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of box
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_BOX);
				ins2pcod((ipc)C_BOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Box primitive declaration\n");
			} break;
case 56:
# line 418 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 57:
# line 431 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of box
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_BOX | F_LOCAL));
				ins2pcod((ipc)C_BOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Box primitive declaration (local)\n");
			} break;
case 58:
# line 446 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 62:
# line 477 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of fillbox
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_FILLBOX);
				ins2pcod((ipc)C_FILLBOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Fillbox primitive declaration\n");
			} break;
case 63:
# line 492 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 64:
# line 505 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of fillbox
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_FILLBOX | F_LOCAL));
				ins2pcod((ipc)C_FILLBOX, (ipc)Lastsymb);
				initlocal();
				PRINT1("Fillbox primitive declaration (local)\n");
			} break;
case 65:
# line 520 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 69:
# line 551 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of ellipse
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_ELLIPSE);
				ins2pcod((ipc)C_ELLIPSE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Ellipse primitive declaration\n");
			} break;
case 70:
# line 566 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 71:
# line 579 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of ellipse
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_ELLIPSE | F_LOCAL));
				ins2pcod((ipc)C_ELLIPSE, (ipc)Lastsymb);
				initlocal();
				PRINT1("Ellipse primitive declaration (local)\n");
			} break;
case 72:
# line 594 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 76:
# line 625 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of paint
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_PAINT);
				ins2pcod((ipc)C_PAINT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Paint primitive declaration\n");
			} break;
case 77:
# line 640 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 78:
# line 653 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of paint
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_PAINT | F_LOCAL));
				ins2pcod((ipc)C_PAINT, (ipc)Lastsymb);
				initlocal();
				PRINT1("Paint primitive declaration (local)\n");
			} break;
case 79:
# line 668 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 83:
# line 699 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of string
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)F_STRING);
				ins2pcod((ipc)C_STRING, (ipc)Lastsymb);
				initlocal();
				PRINT1("String primitive declaration\n");
			} break;
case 84:
# line 714 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 85:
# line 727 "parser.y"
{
				hashpos	inssymb();

				/*
				 * Insert the identifier into the symbol table,
				 * insert code indicating start of string
				 * primitive, and set up for a new list of
				 * local variables.
				 */
				Lastsymb = inssymb(yypvt[-0].symbval, (long)(F_STRING | F_LOCAL));
				ins2pcod((ipc)C_STRING, (ipc)Lastsymb);
				initlocal();
				PRINT1("String primitive declaration (local)\n");
			} break;
case 86:
# line 742 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();

				/*
				 * Save the total amount of local variables.
				 */
				locsave();
			} break;
case 87:
# line 760 "parser.y"
{
				ipc	*ins1pcod();

				/*
				 * Save index to the string.
				 */
				ins1pcod((ipc)yypvt[-0].str);

				/*
				 * Make space for the expression count.
				 */
				Argcnt = 0;
				Ecntp = ins1pcod((ipc)0);
			} break;
case 88:
# line 775 "parser.y"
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
			} break;
case 100:
# line 818 "parser.y"
{
				ipc	*ins1pcod();

				ins2pcod((ipc)C_LOGIN, (ipc)insconst(yypvt[-3].fval));
				ins1pcod((ipc)insconst(yypvt[-1].fval));
				PRINT1("Logical input declaration\n");
			} break;
case 101:
# line 831 "parser.y"
{
				ipc	*ins1pcod();

				ins2pcod((ipc)C_LOGOUT, (ipc)insconst(yypvt[-3].fval));
				ins1pcod((ipc)insconst(yypvt[-1].fval));
				PRINT1("Logical output declaration\n");
			} break;
case 102:
# line 844 "parser.y"
{
				ipc	*ins1pcod();

				ins2pcod((ipc)C_DESCR, (ipc)localsymb(yypvt[-7].symbval));
				ins2pcod((ipc)yypvt[-5].str, (ipc)yypvt[-3].subcode);
				ins1pcod((ipc)insconst(yypvt[-1].fval));
				PRINT1("Argument description\n");
			} break;
case 103:
# line 855 "parser.y"
{
				yyval.subcode = C_SCONST;
			} break;
case 104:
# line 859 "parser.y"
{
				yyval.subcode = C_SVAR;
			} break;
case 105:
# line 863 "parser.y"
{
				yyval.subcode = C_SCOLOUR;
			} break;
case 106:
# line 867 "parser.y"
{
				yyval.subcode = C_SFONT;
			} break;
case 109:
# line 880 "parser.y"
{
				PRINT1("Local variables declaration\n");
			} break;
case 111:
# line 890 "parser.y"
{
				ipc	*ins1pcod();

				Loopdepth++;
				ins1pcod((ipc)C_FOR);
				PRINT1("For loop\n");
			} break;
case 112:
# line 898 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_1ASSIGN);
				PRINT1("End first assignment\n");
			} break;
case 113:
# line 905 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_1TEST);
				PRINT1("End test\n");
			} break;
case 114:
# line 912 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_2ASSIGN);
				PRINT1("End last assignment\n");
			} break;
case 115:
# line 919 "parser.y"
{
				ipc	*ins1pcod();

				Loopdepth--;
				ins1pcod((ipc)C_END);
				PRINT1("For loop end\n");
			} break;
case 120:
# line 946 "parser.y"
{
				ipc	*ins1pcod();

				Loopdepth++;
				ins1pcod((ipc)C_WHILE);
				PRINT1("While loop\n");
			} break;
case 121:
# line 954 "parser.y"
{
				ipc	*ins1pcod();

				Loopdepth--;
				ins1pcod((ipc)C_END);
				PRINT1("While loop end\n");
			} break;
case 126:
# line 973 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_IF);
				PRINT1("If statement start\n");
			} break;
case 127:
# line 980 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("If statement end\n");
			} break;
case 130:
# line 993 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_ELIF);
				PRINT1("Else If statement start\n");
			} break;
case 131:
# line 1000 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("Else If statement end\n");
			} break;
case 132:
# line 1009 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_ELSE);
				PRINT1("Else statement\n");
			} break;
case 133:
# line 1016 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_END);
				PRINT1("Else statement end\n");
			} break;
case 134:
# line 1028 "parser.y"
{
				hashpos	inssymb();

				Lastsymb = inssymb(yypvt[-0].symbval, (long)0);
				ins2pcod((ipc)C_REFER, (ipc)Lastsymb);
				Argcnt = 0;
				PRINT1("Reference\n");
			} break;
case 135:
# line 1037 "parser.y"
{

				/*
				 * Save the number of arguments.
				 */
				argsave();
			} break;
case 137:
# line 1052 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOPOS);
				PRINT1("No position or tilt\n");
			} break;
case 138:
# line 1059 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOTILT);
				PRINT1("Just position, no tilt\n");
			} break;
case 139:
# line 1066 "parser.y"
{
				PRINT1("Both position and tilt\n");
			} break;
case 142:
# line 1084 "parser.y"
{
				ins2pcod((ipc)C_ASSIGN, (ipc)localsymb(yypvt[-1].symbval));
				PRINT1("Assignment\n");
			} break;
case 144:
# line 1095 "parser.y"
{
				ipc	*ins1pcod();

				if (Letmpstack > Lestack) {
					Lestack = Letmpstack;
				}
				Letmpstack = 1;
				ins1pcod((ipc)C_TEST);
				PRINT1("TEST END\n");
			} break;
case 145:
# line 1108 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_LESS);
				PRINT1("Less than\n");
			} break;
case 146:
# line 1115 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_LESSEQ);
				PRINT1("Less than or equal\n");
			} break;
case 147:
# line 1122 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_GRTR);
				PRINT1("Greater than\n");
			} break;
case 148:
# line 1129 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_GRTREQ);
				PRINT1("Greater than or equal\n");
			} break;
case 149:
# line 1136 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_EQUAL);
				PRINT1("Equal\n");
			} break;
case 150:
# line 1143 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOTEQ);
				PRINT1("Not equal\n");
			} break;
case 151:
# line 1150 "parser.y"
{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_AND);
				PRINT1("And\n");
			} break;
case 152:
# line 1158 "parser.y"
{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_OR);
				PRINT1("Or\n");
			} break;
case 153:
# line 1166 "parser.y"
{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_XOR);
				PRINT1("Xor\n");
			} break;
case 154:
# line 1174 "parser.y"
{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_IMP);
				PRINT1("Imp\n");
			} break;
case 155:
# line 1182 "parser.y"
{
				ipc	*ins1pcod();

				Letmpstack++;
				ins1pcod((ipc)C_EQV);
				PRINT1("Eqv\n");
			} break;
case 156:
# line 1190 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_NOT);
				PRINT1("Not\n");
			} break;
case 164:
# line 1225 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)0);
				PRINT1("No modifier\n");
			} break;
case 165:
# line 1232 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_ADD);
				PRINT1("Plus modifier\n");
			} break;
case 166:
# line 1239 "parser.y"
{
				ipc	*ins1pcod();

				ins1pcod((ipc)C_SUB);
				PRINT1("Minus modifier\n");
			} break;
case 167:
# line 1251 "parser.y"
{
				ipc	*ins1pcod();

				if (Etmpstack > Estack) {
					Estack = Etmpstack;
				}
				Etmpstack = 1;
				Argcnt++;	/* one more expression in list */
				ins1pcod((ipc)C_EXPR);
				PRINT1("EXPRESSION END\n");
			} break;
case 168:
# line 1265 "parser.y"
{
				Etmpstack++;
				ins2pcod((ipc)C_CONST, (ipc)insconst(yypvt[-0].fval));
				PRINT1("Constant\n");
			} break;
case 169:
# line 1271 "parser.y"
{
				Etmpstack++;
				ins2pcod((ipc)C_VAR, (ipc)localsymb(yypvt[-0].symbval));
				PRINT1("Identifier\n");
			} break;
case 170:
# line 1277 "parser.y"
{
				int	code;

				Etmpstack += 2;
				if ((code = inbuilt(yypvt[-3].symbval)) < 0) {
					errline("unrecognized built in function");
				}
				ins2pcod((ipc)C_IFUNC, (ipc)code);
				PRINT1("Inbuilt function\n");
			} break;
case 171:
# line 1288 "parser.y"
{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_ADD);
				PRINT1("Plus\n");
			} break;
case 172:
# line 1296 "parser.y"
{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_SUB);
				PRINT1("Minus\n");
			} break;
case 173:
# line 1304 "parser.y"
{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_MUL);
				PRINT1("Multiplication\n");
			} break;
case 174:
# line 1312 "parser.y"
{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_DIV);
				PRINT1("Division\n");
			} break;
case 175:
# line 1320 "parser.y"
{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_UMINUS);
				PRINT1("Unary minus\n");
			} break;
case 176:
# line 1328 "parser.y"
{
				ipc	*ins1pcod();

				Etmpstack++;
				ins1pcod((ipc)C_EXP);
				PRINT1("Exponentiation\n");
			} break;
case 178:
# line 1337 "parser.y"
{
				noyyerror = YES;
			} break;
case 179:
# line 1341 "parser.y"
{
				errline("illegal expression");
			} break;
case 180:
# line 1351 "parser.y"
{
				PRINT1("IDENTIFIER LIST END\n");
			} break;
case 183:
# line 1365 "parser.y"
{
				PRINT1("IDENTIFIER LIST END\n");
			} break;
case 186:
# line 1375 "parser.y"
{
				inslocsymb(yypvt[-0].symbval);
				PRINT1("Identifier\n");
			} break;
	}
	goto yystack;		/* reset registers in driver code */
}
