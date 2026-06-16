/* wdsr.c */

/*
 * Device status report.
 */

/* 1987-09-16, Peter Andersson, Diab Data AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		5

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wdsr(wp, sel)
Register WINDOW	*wp;		/* window stream pointer */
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
	if (tmp > 0) {
		do {
			*--cp = REMAINDER(tmp, ten) + '0';
		} while ((tmp = DIVIDE(tmp, ten)) > 0);
	}

	/*
	 * Now we are ready to put the escape sequence on the window
	 * output stream.
	 */
	wputc(wp, ESC);
	wputc(wp, '[');
	if (sel < 0) {
		wputc(wp, '?');
	}
	while (cp < cpe) {
		wputc(wp, *cp++);
	}
	wputc(wp, 'n');

	return;
}	/* end of wdsr() */
