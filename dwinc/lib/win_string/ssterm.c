/* ssterm.c */

/*
 * Generate the String Terminator control sequence.
 */

/* 1987-10-20, Peter Andersson, Diab Data AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
ssterm(s)
Register char	*s;	/* destination pointer */
{
	*s = ESC;
	*(s + 1) = '\\';

	return(s + 2);
}	/* end of ssterm() */
