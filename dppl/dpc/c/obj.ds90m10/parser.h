
typedef union  {
	struct	tmpsymb	*symbval;	/* pointer to a symbol */
	double		fval;		/* a constant */
	int		str;		/* index to a string */
	int		subcode;	/* code for a reserved word */
} YYSTYPE;
extern YYSTYPE yylval;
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
