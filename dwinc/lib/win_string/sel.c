/* sel.c */

/*
 * Erase the current row or a part of it.
 */

/* 1987-09-16, Peter Andersson, Diab Data AB */

#include	"winstring.h"

#define		WRKBLEN		5

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sel(s, selector)
Register char	*s;		/* destination pointer */
int		selector;	/* type of erase */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = selector) > 1) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}

	/*
	 * Now we are ready to generate the escape sequence.
	 * output stream.
	 */
	*s = ESC;
	*(s + 1) = '[';
	s += 2;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = 'K';

	return(s + 1);
}	/* end of sel() */
