/* wustream.c */

/*
 * Function used to unassign a window stream.
 */

/* 1987-11-05, Peter Andersson, Diab Data AB */

#include	<vg100io.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


wustream(wp)
WINDOW	*wp;		/* pointer to window stream to unassign */
{
	if (wp >= &_wiob[3]) {
		wp->_wfd = 0;
	}

	return;
}	/* end of wustream() */
