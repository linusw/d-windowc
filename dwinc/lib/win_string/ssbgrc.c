/* ssbgrc.c */

/*
 * Generate the escape sequence to set the Bold Graphic Rendition Colours.
 */

/* 1987-09-17, Peter Andersson, Diab Data AB */

#include	"winstring.h"

#define		WRKBLEN		(1 + 5 + 1 + 5)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
ssbgrc(s, bcol, fcol)
Register char	*s;		/* destination pointer */
int		bcol;		/* background colour */
int		fcol;		/* foreground colour */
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
		*--cp = ';';
	}
	if ((tmp = bcol) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	if (cp < cpe) {
		*--cp = ';';
	}

	/*
	 * Now we are ready to generate the escape sequence.
	 */
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = SETMOD;

	return(s + 1);
}	/* end of ssbgrc() */
