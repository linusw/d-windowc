/* sdsr.c */

/*
 * Device status report.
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
sdsr(s, sel)
Register char	*s;		/* destination pointer */
int		sel;		/* selector, negative if VT100/VT200 report */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = sel) < 0) {
		tmp = -tmp;
	}
	if (tmp > 1) {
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
	if (sel < 0) {
		*s++ = '?';
	}
	while (cp < cpe) {
		*s++ = *cp++;
	}
	*s = 'n';

	return(s + 1);
}	/* end of sdsr() */
