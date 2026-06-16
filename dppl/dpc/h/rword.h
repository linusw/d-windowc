/* rword.h */

/*
 * This file contains an array containing all the reserved word which if
 * they were not a reserved word would be an identifier.
 */

/* 1985-12-09, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Structure containing data for one reserved word.
 */
struct	rwordst {
	char	*rw_name;
	int	rw_code;
};

/*
 * The array containing data for all reserved words.
 */
struct	rwordst	Rwords[] = {
	"local", LOCAL,
	"if", IF,
	"else", ELSE,
	"begin", BBEGIN,
	"end", END,
	"picture", PICTURE,
	"dot", DOT,
	"line", LINE,
	"box", BOX,
	"fillbox", FILLBOX,
	"ellipse", ELLIPSE,
	"paint", PAINT,
	"string", STRING,
	"for", FOR,
	"logical", LOGICAL,
	"in", IN,
	"out", OUT,
	"describe", DESCRIBE,
	"constant", SCONST,
	"variable", SVAR,
	"colour", SCOLOUR,
	"font", SFONT,
	"while", WHILE,
	"break", BREAK,
	"continue", CONTINUE,
	"and", AND,
	"or", OR,
	"xor", XOR,
	"imp", IMP,
	"eqv", EQV,
	"not", NOT,
	NULL, 0
};
