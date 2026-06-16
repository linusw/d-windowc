/* wscbgfg.c */

/*
 * Set the character background and foreground colours.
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


wscbgfg(wp, bcol, fcol)
Register WINDOW	*wp;		/* window stream pointer */
int		bcol;		/* character background colour */
int		fcol;		/* character foreground colour */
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
	}
	*--cp = ';';
	if ((tmp = bcol) > 0) {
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
	wputc(wp, SCBGFG);

	return;
}	/* end of wscbgfg() */
