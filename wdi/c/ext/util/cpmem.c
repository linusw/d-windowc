/* cpmem.c */

/*
 * Copy a memory area.
 */

/* 1985-09-24, Peter Andersson, Dataindustrier DIAB AB */

#include	<wdi.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_cpmem(sp, dp, size)
Register char	*sp;	/* pointer to source area */
Register char	*dp;	/* pointer to destination area */
Register int	size;	/* size in bytes of memory area */
{
	while (--size >= 0) {
		*dp++ = *sp++;
	}

	return;
}	/* end of v_cpmem() */
