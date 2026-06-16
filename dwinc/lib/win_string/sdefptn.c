/* sdefptn.c */

/*
 * Generate an escape sequence to define a new pattern.
 */

/* 1986-10-02, Peter Andersson, Dataindustrier DIAB AB */

#include	"winstring.h"

#define		WRKBLEN		(2 + 1 + 5 + 1 + 5 + 1 + 2 + 1 + 1)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sdefptn(s, pno, hmask, vmask, shift, op)
Register char	*s;		/* destination pointer */
int		pno;		/* pattern number */
unsigned int	hmask;		/* horizontal mask */
unsigned int	vmask;		/* vertical mask */
int		shift;		/* shift count */
int		op;		/* operation */
{
	Register	  int	tmp;		/* temporary */
	Register unsigned int	utmp;		/* temporary */
	Register	  char	*cp;		/* pointer into work buffer */
	Register	  char	*cpe;		/* pointer to end of work buffer */
	Register	  int	ten;		/* the constant 10 */
	char			buf[WRKBLEN];	/* work buffer */

	if (pno > 0) {
		cp = cpe = &buf[WRKBLEN];
		ten = 10;
		if ((tmp = op) > 0) {
			*--cp = tmp + '0';
		}
		*--cp = ';';
		if ((tmp = shift) > 0) {
			do {
				*--cp = REMAINDER(tmp, ten) + '0';
			} while ((tmp = DIVIDE(tmp, ten)) > 0);
		}
		*--cp = ';';
		if ((utmp = vmask) > 0) {
			do {
				*--cp = UREMAINDER(utmp, ten) + '0';
			} while ((utmp = UDIVIDE(utmp, ten)) > 0);
		}
		*--cp = ';';
		if ((utmp = hmask) > 0) {
			do {
				*--cp = UREMAINDER(utmp, ten) + '0';
			} while ((utmp = UDIVIDE(utmp, ten)) > 0);
		}
		*--cp = ';';
		if ((tmp = pno) > 0) {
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
		*s++ = DEFPTN;
	}

	return(s);
}	/* end of sdefptn() */
