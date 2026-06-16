/* scbt.c */

/*
 * Move the alpha cursor backward the number of tab stops specified.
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
scbt(s, cnt)
Register char	*s;		/* destination pointer */
int		cnt;		/* number of tab stops to move */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = cnt) > 1) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}

	/*
	 * Now we are ready to generate the escape sequence.
	 */
	*s = ESC;
	*(s + 1) = '[';
	s += 2;
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = 'Z';

	return(s + 1);
}	/* end of scbt() */
