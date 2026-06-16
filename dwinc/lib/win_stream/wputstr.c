/* wputstr.c */

/*
 * Put a string of characters on a window output stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wputstr(wp, s)
Register WINDOW	*wp;		/* window stream pointer */
Register char	*s;		/* pointer to string */
{
	while (*s != '\0') {
		wputc(wp, *s++);
	}

	return;
}	/* end of wputstr() */
