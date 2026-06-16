/* sstcur.c */

/*
 * Generate an escape sequence to move the symbol (and the graphic) cursor to
 * the specified position.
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
sstcur(s, x, y, sel)
Register char	*s;		/* destination pointer */
int		x;		/* x coordinate of symbol cursor */
int		y;		/* y coordinate of symbol cursor */
int		sel;		/* selector */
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

	/*
	 * Now we are ready to generate the escape sequence.
	 */
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = MOVE;
	*(s + 1) = ESC;
	*(s + 2) = ':';
	s += 3;
	if (sel > 0) {
		*s++ = sel + '0';
	}
	*s = STCUR;

	return(s + 1);
}	/* end of sstcur() */
