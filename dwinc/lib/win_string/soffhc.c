/* soffhc.c */

/*
 * Generate the escape sequence to disable the hair cross.
 */

/* 1986-10-02, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
soffhc(s)
Register char	*s;	/* destination pointer */
{
	*s = ESC;
	*(s + 1) = ':';
	*(s + 2) = HCROSS;

	return(s + 3);
}	/* end of soffhc() */
