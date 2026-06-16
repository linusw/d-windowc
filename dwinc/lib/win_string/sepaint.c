/* sepaint.c */

/*
 * Construct the escape sequence for an extended paint.
 */

/* 1986-10-14, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#define		WRKBLEN		(5 + 1 + 5 + 1 + 2 + 1 + 3 + 1 + 3)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sepaint(s, x, y, pno, col, edge)
Register char	*s;		/* destination pointer */
int		x;		/* x coordinate for start of paint */
int		y;		/* y coordinate for start of paint */
int		pno;		/* pattern number */
int		col;		/* colour number */
int		edge;		/* edge colour */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = edge) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
		*--cp = ';';
	}
	if ((tmp = col) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	if (cp < cpe) {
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
	 * Now we are ready to construct the escape sequence.
	 */
	*s = ESC;
	*(s + 1) = ':';
	s += 2;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = PAINT;

	return(s + 1);
}	/* end of sepaint() */
