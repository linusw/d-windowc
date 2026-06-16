/* sprm.c */

/*
 * Generate an escape sequence to reset a private mode.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sprm(s, mode)
Register char	*s;		/* destination pointer */
int		mode;		/* mode to reset */
{
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	if (mode > 0) {
		*s++ = mode + '0';
	}
	*s = PRM;

	return(s + 1);
}	/* end of sprm() */
