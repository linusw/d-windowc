/* wfgen.c */

/*
 * Change font generator.
 */

/* 1986-11-23, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		4

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wfgen(wp, fno)
Register WINDOW	*wp;		/* window stream pointer */
int		fno;		/* font number */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = fno) > 0) {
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
	wputc(wp, FONTGEN);

	return;
}	/* end of wfgen() */
