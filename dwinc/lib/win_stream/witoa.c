/* witoa.c */

/*
 * Convert an integer to a decimal ASCII string and put the result on the
 * specified window stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#define		WRKBLEN		(3 * sizeof(int))

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


witoa(wp, val)
Register WINDOW	*wp;		/* window stream pointer */
Register int	val;		/* value to convert */
{
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	char		buf[WRKBLEN];	/* work buffer */

	if (val < 0) {
		wputc(wp, '-');
		val = -val;
	}
	cp = cpe = &buf[WRKBLEN];
	do {
		*--cp = val % 10 + '0';
	} while ((val /= 10) > 0);

	while (cp < cpe) {
		wputc(wp, *cp++);
	}

	return;
}	/* end of witoa() */
