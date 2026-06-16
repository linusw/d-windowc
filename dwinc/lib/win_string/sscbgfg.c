/* sscbgfg.c */

/*
 * Generate the escape sequence to set the character background and foreground
 * colours.
 */

/* 1986-10-02, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#define		WRKBLEN		(5 + 1 + 5)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sscbgfg(s, bcol, fcol)
Register char	*s;		/* destination pointer */
int		bcol;		/* character background colour */
int		fcol;		/* character foreground colour */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = fcol) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	*--cp = ';';
	if ((tmp = bcol) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}

	/*
	 * Now we are ready to put the escape sequence on the window
	 * output stream.
	 */
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = SCBGFG;

	return(s + 1);
}	/* end of sscbgfg() */
