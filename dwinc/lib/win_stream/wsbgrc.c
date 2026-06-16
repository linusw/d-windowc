/* wsbgrc.c */

/*
 * Put the escape sequence to set the Bold Graphic Rendition Colours on the
 * specified stream.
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


wsbgrc(wp, bcol, fcol)
Register WINDOW	*wp;		/* window stream pointer */
int		bcol;		/* background colour */
int		fcol;		/* foreground colour */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = fcol) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
		*--cp = ';';
	}
	if ((tmp = bcol) > 0) {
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
	while (cp < cpe) {
		wputc(wp, *cp++);
	}
	wputc(wp, SETMOD);

	return;
}	/* end of wsbgrc() */
