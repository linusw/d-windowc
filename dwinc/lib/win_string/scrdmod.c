/* scrdmod.c */

/*
 * Generate the "Coordinate Mode" device control string escape sequence.
 */

/* 1987-10-20, Peter Andersson, Diab Data AB */

#include	"winstring.h"

#define		WRKBLEN		(5 + 1 + 2 + 1 + 3)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
scrdmod(s, op, pno, col)
Register char	*s;		/* destination pointer */
int		op;		/* graphic operation */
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
	if ((tmp = op) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}

	/*
	 * Now we are ready to generate the escape sequence.
	 */
	*s = ESC;
	*(s + 1) = 'P';
	*(s + 2) = ':';
	s += 3;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = CRDMOD;

	return(s + 1);
}	/* end of scrdmod() */
