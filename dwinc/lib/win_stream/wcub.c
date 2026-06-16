/* wcub.c */

/*
 * Move the alpha cursor backwards.
 */

/* 1986-10-27, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#include	"winstream.h"

#define		WRKBLEN		5

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wcub(wp, cnt)
Register WINDOW	*wp;		/* window stream pointer */
int		cnt;		/* number of columns to move */
{
	Register int	tmp;		/* temporary */
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	Register int	ten;		/* the constant 10 */
	char		buf[WRKBLEN];	/* work buffer */

	cp = cpe = &buf[WRKBLEN];
	ten = 10;
	if ((tmp = cnt) > 1) {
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
	while (cp < cpe) {
		wputc(wp, *cp++);
	}
	wputc(wp, 'D');

	return;
}	/* end of wcub() */
