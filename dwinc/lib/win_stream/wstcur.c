/* wstcur.c */

/*
 * Move the symbol (and the graphic) cursor to the specified position.
 */

/* 1986-10-02, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		(5 + 1 + 5)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wstcur(wp, x, y, sel)
Register WINDOW	*wp;		/* window stream pointer */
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
	}
	*--cp = ';';
	if ((tmp = x) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}

	/*
	 * Now we are ready to put the escape sequences on the window
	 * output stream.
	 */
	wputc(wp, ESC);
	wputc(wp, ':');
	while (cp < cpe) {
		wputc(wp, *cp++);
	}
	wputc(wp, MOVE);
	wputc(wp, ESC);
	wputc(wp, ':');
	if (sel > 0) {
		wputc(wp, sel + '0');
	}
	wputc(wp, STCUR);

	return;
}	/* end of wstcur() */
