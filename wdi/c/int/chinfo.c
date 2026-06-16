/* chinfo.c */

/* 1986-03-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function informs all windows where a change has occured about the
 * change.
 * The argument shall point to an array with MAXWINS elements. If an element
 * do not equal NO a change to the window is supposed to have happened.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_chinfo(flgp)
char	*flgp;		/* pointer to array of change flags */
{
	Register int	 wn;		/* window number */
	Register iwindow *wsp;		/* pointer to internal window status */

	for (wn = 0 ; wn < MAXWINS ; wn++) {
		if (*flgp != NO) {

			/*
			 * This window has changed.
			 */
			wsp = (iwindow *)m_find(MR_WINDOW, wn);
			if (wsp->iw_chngact != NULL) {

				/*
				 * The change shall be reported.
				 */
				(*(wsp->iw_chngact))(wn);
			}
		}
		flgp++;
	}

	return;
}	/* v_chinfo() */
