/* wpaint.c */

/*
 * Put the escape sequence for a (non-extended) paint on the specified stream.
 */

/* 1986-10-14, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		(5 + 1 + 5 + 1 + 1 + 3)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wpaint(wp, x, y)
Register WINDOW	*wp;		/* window stream pointer */
int		x;		/* x coordinate for start of paint */
int		y;		/* y coordinate for start of paint */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = wp->_wcol) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
		*--cp = ';';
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
	 * Now we are ready to put the escape sequence on the window
	 * output stream.
	 */
	wputc(wp, ESC);
	wputc(wp, ':');
	while (cp < cpe) {
		wputc(wp, *cp++);
	}
	wputc(wp, PAINT);

	return;
}	/* end of wpaint() */
