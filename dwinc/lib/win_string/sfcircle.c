/* sfcircle.c */

/*
 * Generate an escape sequence to draw a filled circle.
 */

/* 1986-10-02, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#define		WRKBLEN		(5 + 1 + 5 + 1 + 5 + 1 + 2 + 1 + 3)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sfcircle(s, x, y, r, pno, col)
Register char	*s;		/* destination pointer */
int		x;		/* x coordinate for center of circle */
int		y;		/* y coordinate for center of circle */
int		r;		/* radius of circle */
int		pno;		/* pattern number */
int		col;		/* colour number */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = col) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
		*--cp = ';';
	}
	if ((tmp = pno) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	if (cp < cpe) {
		*--cp = ';';
	}
	if ((tmp = r) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	*--cp = ';';
	if ((tmp = y) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	*--cp = ';';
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
	*s = FCIRCLE;

	return(s);
}	/* end of sfcircle() */
