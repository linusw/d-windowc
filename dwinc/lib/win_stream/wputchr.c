/* wputchr.c */

/*
 * Put a character on the standard output window stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#undef	wputchr()

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wputchr(c)
int		c;		/* character to put on stream */
{
	Register WINDOW	*wp;	/* window stream pointer */

	wp = wstdout;
	wputc(wp, c);

	return;
}	/* end of wputchr() */
