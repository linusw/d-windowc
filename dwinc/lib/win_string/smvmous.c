/* smvmous.c */

/*
 * Generate the escape sequence to move the mouse pointer.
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
smvmous(s, x, y)
Register char	*s;		/* destination pointer */
int		x;		/* x coordinate */
int		y;		/* y coordinate */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = y) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
		*--cp = ';';
	}
	if ((tmp = x) > 0) {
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
	*(s + 2) = '1';
	s += 3;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = SETMOD;

	return(s + 1);
}	/* end of smvmous() */
