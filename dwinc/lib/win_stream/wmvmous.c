/* wmvmous.c */

/*
 * Put the escape sequence to move the mouse pointer on the specified stream.
 */

/* 1987-09-17, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		(1 + 5 + 1 + 5)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wmvmous(wp, x, y)
Register WINDOW	*wp;		/* window stream pointer */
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
	 * Now we are ready to put the escape sequence on the window
	 * output stream.
	 */
	wputc(wp, ESC);
	wputc(wp, ':');
	wputc(wp, '1');
	while (cp < cpe) {
		wputc(wp, *cp++);
	}
	wputc(wp, SETMOD);

	return;
}	/* end of wmvmous() */
