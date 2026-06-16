/* wptnram.c */

/* 1985-09-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set up the pattern RAM of the ACRTC.
 */

#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/macros.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_wptnram(start, n, pp)
int		start;		/* start word in pattern RAM */
Register int	n;		/* number of pattern words to write */
Register word	*pp;		/* pattern pointer */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */

	cmdreg = GCADDR();
	ACCWEMPTY();			/* wait until write FIFO empty */
	AWTCMD(Wptn(start), cmdreg);	/* command */
	AWTCMD(n, cmdreg);		/* number of words to write */
	ACCWEMPTY();
	while (--n >= 0) {
		FACWEMPTY();
		AWTCMD(*pp++, cmdreg);
	}

	return;
}	/* end of v_wptnram() */
