/* sclrall.c */

/*
 * Generate the clear all escape sequence.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sclrall(s)
Register char	*s;	/* destination pointer */
{
	*s = ESC;
	*(s + 1) = ':';
	*(s + 2) = CLRALL;

	return(s + 3);
}	/* end of sclrall() */
