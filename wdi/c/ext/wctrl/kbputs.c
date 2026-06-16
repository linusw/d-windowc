/* kbputs.c */

/* 1985-10-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function puts a string of characters on the keyboard input buffer for
 * the topmost window.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_kbputs(cp, len)
char	*cp;		/* pointer to characters */
int	len;		/* length of string */
{
	if (Gv_nwin > 0) {
		if ((((iwindow *)m_find(MR_WINDOW, Gv_ltow[0]))->iw_flags & W_IKYBRD) == 0) {

			/*
			 * Characters entered from the keyboard shall not be
			 * ignored for the topmost window.
			 */
			u_inchar(Gv_ltow[0], cp, len, 0);
		}
	}

	return;
}	/* end of v_kbputs() */
