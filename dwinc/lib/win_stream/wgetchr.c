/* wgetchr.c */

/*
 * Read a character from the standard input window stream. Returns WEOF if end
 * of file or error, otherwise the read character.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wgetchr()
{
	return(wgetc(wstdin));
}	/* end of wgetchr() */
