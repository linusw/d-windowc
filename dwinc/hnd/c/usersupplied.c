/* usersupplied.c */

/*
 * This file contains the functions which must be supplied by the program
 * that uses the WDI routines.
 */

/* 1985-10-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	u_inchar()
 *	u_siconck()
 *	u_wmous()
 *	u_mrep()
 *	u_cptxt()
 *	u_sbrk()
 */

/*
 * Avoid getting complaints from LINT regarding unused functions.
 */

/*LINTLIBRARY*/

#include	"../h/terminal.h"
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#endif PICTINT
#include	<sys/termio.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	"../h/config.h"
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Put a string of characters on the raw input buffer for the specified
 * window.
 */

u_inchar(wn, cp, len, flag)
int			wn;		/* window number */
Register unsigned char	*cp;		/* pointer to characters */
Register	  int	len;		/* length of string */
int			flag;		/* keyboard or icon flag */
{
	Register struct	wtermin	*tsp;	/* pointer to window terminal status */

#ifdef PICTINT
	wn = G_wtowt[wn];
	if (G_wtype[wn] != TERMWIN) {
		pputque((struct wpictur *)m_find(MR_WPICT, wn), cp, len);
	}
	else {
		tsp = (struct wtermin *)m_find(MR_WTERM, wn);
		if (flag != 0) {
			putonque(tsp, cp, len);
		}
		else {
			(*tsp->t_emuf.ef_kybrd)(tsp, cp, len, G_kbdascii);
		}
	}
#else
	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	if (flag != 0) {
		putonque(tsp, cp, len);
	}
	else {
		(*tsp->t_emuf.ef_kybrd)(tsp, cp, len, G_kbdascii);
	}
#endif PICTINT

	return;
}	/* end of u_inchar() */



/*
 * Determine if an icon with the I_RQST flag set shall send the icon report
 * sequence.
 * The sequence is sent if there are any pending read requests to the
 * corresponding window.
 */

int
u_siconck(wn)
int	wn;	/* window number */
{
	if (((struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]))->t_nsrrq.q_cnt > 0) {
		return(1);	/* send the sequence */
	}

	return(0);	/* do not send the sequence */
}	/* end of u_siconck() */



/*
 * Wait for the mouse to change.
 */

int
u_wmous(xp, yp)
int	*xp;
int	*yp;
{
	Register int	xoffs;		/* position change - x direction */
	Register int	yoffs;		/* position change - y direction */

	for ( ; ; ) {
		if (G_mousin == NO) {
			pause();
		}

		/*
		 * First process mouse button changes.
		 */
		if ((xoffs = getmbfifo()) >= 0) {
			return(xoffs);
		}

		G_mousem = YES;
		xoffs = G_msmv.mp_x;
		yoffs = G_msmv.mp_y;
		G_msmv.mp_x = 0;
		G_msmv.mp_y = 0;
		G_mousem = NO;
		G_mousin = NO;
		if (xoffs != 0 || yoffs != 0) {

			/*
			 * The mouse has moved.
			 */
			xoffs += G_mspos.mp_x;
			if (xoffs < 0) {
				xoffs = 0;
			}
			else if (xoffs > SCXSIZE - 1) {
				xoffs = SCXSIZE - 1;
			}
			yoffs += G_mspos.mp_y;
			if (yoffs < 0) {
				yoffs = 0;
			}
			else if (yoffs > SCYSIZE - 1) {
				yoffs = SCYSIZE - 1;
			}

			/*
			 * Pan the screen if necessary.
			 */
			gc_pan2(xoffs, (SCYSIZE - 1) - yoffs, &G_param);
			G_mspos.mp_x = *xp = xoffs;
			G_mspos.mp_y = *yp = yoffs;
			return(M_MOVE);
		}
	}
}	/* end of u_wmous() */



/*
 * This function receives mouse reports from the WDI.
 */

u_mrep(wn, x, y, type)
int		wn;
int		x;
int		y;
Register int	type;
{
	Register struct	wtermin	*tsp;	/* pointer to window terminal status */

	if (type == M_CMDBEG) {
		G_mstat.ms_but |= MS_LPRESS;
	}
	else if (type == M_CMDEND) {
		G_mstat.ms_but &= ~MS_LPRESS;
	}
	else if (type == M_CPBEG) {
		G_mstat.ms_but |= MS_MPRESS;
	}
	else if (type == M_CPEND) {
		G_mstat.ms_but &= ~MS_MPRESS;
	}
#ifdef PICTINT
	if (G_wtype[G_wtowt[wn]] == PICTINT) {
		return;		/* do not report to "Picture Window" */
	}
#endif PICTINT
	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	if (tsp->t_emuf.ef_mrep != NULL) {
		(*tsp->t_emuf.ef_mrep)(tsp, x, y, type);
	}

	return;
}	/* end of u_mrep() */



/*
 * This function is called by the WDI when text shall be copied from one
 * window to another.
 */

u_cptxt(wn, width, height)
int	wn;		/* WDI window number for destination window */
int	width;		/* number of columns to copy */
int	height;		/* number of rows to copy */
{
	Register struct	wtermin	*tsp;	/* pointer to terminal window status */

	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	tsp->t_cpsz.s_x = width;
	tsp->t_cpsz.s_y = height;
	tsp->t_cpcur.p_x = tsp->t_cpcur.p_y = 0;
	tsp->t_stat |= CPTEXT;

	/*
	 * Try to put it on the keyboard input buffer for the destination
	 * window.
	 */
	wtowcp(tsp);

	return;
}	/* end of u_cptxt() */



/*
 * Allocate memory.
 */

#define		ALLOCBLK	(100 * 1024)

char *
u_sbrk(size)
Register long	size;		/* amount to allocate */
{
	Register char	*p;		/* pointer to return */
	Register char	*ptmp;		/* new last pointer */
	Register long	lefttmp;	/* new memory left count */
	static	 char	*leftp = NULL;	/* pointer to start of free memory */
	static	 long	leftcnt = 0;	/* free memory left count */
	char		*sbrk();

	if (leftp == NULL) {
		if ((int)(leftp = sbrk(0)) == -1) {
			leftp = NULL;
			return(NULL);
		}
	}
	p = leftp;
	ptmp = leftp + size;
	lefttmp = leftcnt - size;
	if (size < 0) {
		if (lefttmp >= ALLOCBLK) {
			size = lefttmp / ALLOCBLK;
			lefttmp %= ALLOCBLK;
			if ((int)sbrk((int)(-(size * ALLOCBLK))) == -1) {
				return(NULL);
			}
		}
	}
	else if (lefttmp < 0) {
		size = (-lefttmp + (ALLOCBLK - 1)) / ALLOCBLK;
		size *= ALLOCBLK;
		lefttmp += size;
		if ((int)sbrk((int)size) == -1) {
			return(NULL);
		}
	}
	leftp = ptmp;
	leftcnt = lefttmp;

	return(p);
}	/* end of u_sbrk() */
