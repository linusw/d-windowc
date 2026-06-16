/* smrep.c */

/*
 * Mouse report.
 */

/* 1987-09-17, Peter Andersson, Diab Data AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
smrep(s, sel)
Register char	*s;		/* destination pointer */
int		sel;		/* selector */
{
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	if (sel > 0) {
		*s++ = sel + '0';
	}
	*s = MREP;

	return(s + 1);
}	/* end of smrep() */
