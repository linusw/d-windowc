/* spsm.c */

/*
 * Generate an escape sequence set a private mode.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
spsm(s, mode)
Register char	*s;		/* destination pointer */
int		mode;		/* mode to set */
{
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	if (mode > 0) {
		*s++ = mode + '0';
	}
	*s = PSM;

	return(s + 1);
}	/* end of spsm() */
