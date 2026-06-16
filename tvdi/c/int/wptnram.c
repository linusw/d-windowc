/* wptnram.c */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set up the pattern RAM of the ACRTC.
 */

#include	<tvdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

v_wptnram(start, n, pp)
int		start;		/* start word in pattern RAM */
Register int	n;		/* number of pattern words to write */
Register word	*pp;		/* pattern pointer */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */

	cmdreg = Gcaddr();
	Accwempty();			/* wait until write FIFO empty */
	Awtcmd(Wptn(start), cmdreg);	/* command */
	Awtcmd(n, cmdreg);		/* number of words to write */
	Accwempty();
	while (--n >= 0) {
		Facwempty();
		Awtcmd(*pp++, cmdreg);
	}

	return;
}	/* end of v_wptnram() */
