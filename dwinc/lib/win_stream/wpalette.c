/* wpalette.c */

/*
 * Change the colour intensities for the current colour.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		(3 + 1 + 3 + 1 + 3 + 1 + 3)

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wpalette(wp, red, grn, blu)
Register WINDOW	*wp;		/* window stream pointer */
int		red;		/* red intensity */
int		grn;		/* green intensity */
int		blu;		/* blue intensity */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = blu) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	*--cp = ';';
	if ((tmp = grn) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	*--cp = ';';
	if ((tmp = red) > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}
	*--cp = ';';
	if ((tmp = wp->_wcol) > 0) {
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
	wputc(wp, PALETTE);

	return;
}	/* end of wpalette() */
