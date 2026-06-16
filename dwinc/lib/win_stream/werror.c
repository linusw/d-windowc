/* werror.c */

/*
 * Check if an error has occured on a window stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<vg100io.h>
#undef werror()

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
werror(wp)
WINDOW	*wp;
{
	return(wp->_werr);
}	/* end of werror() */
