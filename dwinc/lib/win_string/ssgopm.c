/* ssgopm.c */

/*
 * Generate an escape sequence to set the graphic operation mode.
 */

/* 1986-10-06, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
ssgopm(s, opm)
Register char	*s;		/* destination pointer */
int		opm;		/* graphic operation mode */
{
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	if (opm > 0) {
		*s++ = opm + '0';
	}
	*s = GOPM;

	return(s + 1);
}	/* end of ssgopm() */
