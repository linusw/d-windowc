/* wdefptn.c */

/*
 * Define a new pattern.
 */

/* 1986-09-21, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		(2 + 1 + 5 + 1 + 5 + 1 + 2 + 1 + 1)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wdefptn(wp, hmask, vmask, shift, op)
Register WINDOW	*wp;		/* window stream pointer */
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

	if (wp->_wpno > 0) {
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
		if ((tmp = wp->_wpno) > 0) {
			do {
				*--cp = REMAINDER(tmp, ten) + '0';
			} while ((tmp = DIVIDE(tmp, ten)) > 0);
		}

		/*
		 * Now we are ready to put the escape sequence on the window
		 * output stream.
		 */
		wputc(wp, ESC);
		wputc(wp, ':');
		while (cp < cpe) {
			wputc(wp, *cp++);
		}
		wputc(wp, DEFPTN);
	}

	return;
}	/* end of wdefptn() */
