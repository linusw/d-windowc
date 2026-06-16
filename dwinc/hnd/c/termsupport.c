/* termsupport.c */

/*
 * This file contains the functions to support the different terminal
 * emulators.
 * Note that a terminal emulator must only use external funtions from
 * this file, keyboard.c, the WDI library, and the MMR library.
 */

/* 1987-10-15, Peter Andersson, Diab Data AB */

/*
 * Functions in this file:
 *	ts_creat()
 *	ts_pdraw()
 *	ts_edraw()
 *	ts_fnkey()
 *	ts_mvmous()
 *	ts_mapfont()
 *	ts_mapcol()
 *	ts_1pal()
 *	ts_setpal()
 *	ts_paltab()
 *	ts_getrgb()
 *	ts_flash()
 *	ts_putchrs()
 *	ts_ldfont()
 *	ts_gfont()
 */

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
#include	<flash.h>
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
 * This is the standard function to be called when a window shall be created.
 */

int
ts_creat(lu, tsp, wdp)
Register	int	lu;	/* logical unit number */
struct		wtermin	*tsp;	/* pointer to terminal window status */
Register struct	windat	*wdp;	/* pointer to data for window to create */
{
	col_t	ts_mapcol();

	/*
	 * Map the colours inside the window.
	 */
	wdp->wd_wbcol = ts_mapcol(lu, wdp->wd_wbcol);
	wdp->wd_wfcol = ts_mapcol(lu, wdp->wd_wfcol);
	wdp->wd_imsk = ts_mapcol(lu, wdp->wd_imsk);

	return(0);
}	/* end of ts_creat() */



/*
 * This is the standard function to be called to prepare for drawing in a
 * window.
 */

ts_pdraw(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	v_pdraw(tsp->t_wn);
	return;
}	/* end of ts_pdraw() */



/*
 * This is the standard function to be called to finish drawing in a window.
 */

ts_edraw(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	v_edraw();
	return;
}	/* end of ts_edraw() */



/*
 * This function returns the programmed character sequence for one of the top
 * row function keys. If the function key has not been programmed, a null
 * pointer is returned. It does not matter if the window is prepared for
 * drawing or not.
 */

unsigned char *
ts_fnkey(tsp, key, lenp)
struct	 wtermin *tsp;		/* pointer to terminal window status */
Register int	 key;		/* function key to find string for */
int		 *lenp;		/* returned length of string */
{
	Register char	*p;

	p = m_find(MR_FNKEY, tsp->t_wn);
	while (p != NULL && *((int *)p) != key) {
		p = m_fnext(p);
	}
	if (p != NULL) {
		*lenp = *((int *)p + 1);
		p += 2 * sizeof(int);
	}

	return((unsigned char *)p);
}	/* end of ts_fnkey() */



/*
 * This function may be called from a terminal emulator (when the window is
 * prepared for drawing) in order to try to move the mouse pointer.
 * This function returns OK if we succeded to move the mouse, otherwise
 * ERROR is returned.
 */

int
ts_mvmous(tsp, x, y)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			x;	/* x coordinate relative virtual screen */
int			y;	/* y coordinate relative virtual screen */
{
	Register int	retval;		/* return value */

	retval = ERROR;
	(*tsp->t_emuf.ef_edraw)(tsp);		/* end drawing */
	if (v_mvmous(tsp->t_wn, &x, &y) >= 0) {

		/*
		 * We succeeded to move the mouse pointer, pan the screen
		 * if necessary and save the new mouse position.
		 */
		gc_pan2(x, (SCYSIZE - 1) - y, &G_param);
		G_mspos.mp_x = x;
		G_mspos.mp_y = y;
		retval = OK;
	}
	(*tsp->t_emuf.ef_pdraw)(tsp);		/* prepare drawing */

	return(retval);
}	/* end of ts_mvmous() */



/*
 * This function may be called to map a font number for a window. The mapped
 * font number is returned. It does not matter if the window is prepared for
 * drawing or not.
 */

int
ts_mapfont(tsp, fn)
struct	wtermin	*tsp;		/* pointer to terminal window status */
int		fn;		/* font number to map */
{
	return(mapfont(tsp->t_lu, fn));
}	/* end of ts_mapfont() */



/*
 * Map a colour for the window with the specified logical unit number.
 * It does not matter if the callin window is prepared for drawing or not.
 */

col_t
ts_mapcol(lu, col)
int	lu;		/* logical unit number */
col_t	col;		/* colour to map */
{
	Register struct	colmap	*cmp;	/* pointer to colour map table */

	if ((cmp = (struct colmap *)m_find(MR_COLMAP, lu)) == NULL) {
		cmp = &G_cmt;		/* use global colour map table */
	}

	return(cmp->cm_tbl[col%CMAPSZ]);
}	/* end of ts_mapcol() */



/*
 * Modify the hardware palette if the calling window is the top level window.
 * It is up to the caller to modify the palette table belonging to the window.
 * It does not matter if the window is prepared for drawing or not.
 */

ts_1pal(tsp, colno, red, grn, blu)
struct	wtermin	*tsp;		/* pointer to terminal window status */
int		colno;		/* colour number to modify */
int		red;		/* red intensity */
int		grn;		/* green intensity */
int		blu;		/* blue intensity */
{
	if (v_wtol(tsp->t_wn) == 0) {
		offflash();
		gc_1pal(colno, red, grn, blu);
		onflash(tsp->t_lu);
	}

	return;
}	/* end of ts_1pal() */



/*
 * This function rewrites the palette table to the hardware if the calling
 * window is the top level window. It does not matter if the window is
 * prepared for drawing or not.
 */

ts_setpal(tsp)
struct	wtermin	*tsp;		/* pointer to terminal window status */
{
	if (v_wtol(tsp->t_wn) == 0) {
		setuppal(tsp->t_wn);
	}

	return;
}	/* end of ts_setpal() */



/*
 * Modify the palette table for a terminal window. If the window is the level
 * 0 window, also modify the hardware palette. It does not matter if the
 * window is prepared for drawing or not.
 */

ts_paltab(tsp, index, red, grn, blu)
struct	wtermin	*tsp;		/* pointer to terminal window status */
int		index;		/* colour index to modify */
int		red;		/* red intensity */
int		grn;		/* green intensity */
int		blu;		/* blue intensity */
{
	Register unsigned char	*ptp;	/* pointer to palette table */
	Register unsigned char	*sp;	/* source pointer */
	Register unsigned char	*dp;	/* destination pointer */
	Register	  int	tmp;	/* temporary */

	tmp = tsp->t_lu;		/* get logical unit number */
	if ((ptp = (unsigned char *)m_find(MR_PALTAB, tmp)) == NULL) {

		/*
		 * The palette table has not been modified before.
		 */
		if ((ptp = (unsigned char *)m_alloc((long)(3 * 256 * sizeof(unsigned char)),
		     MR_PALTAB, tmp)) == NULL) {

			/*
			 * We failed to allocate memory for the palette table.
			 */
			return;
		}

		/*
		 * Copy the default palette table to the new table.
		 */
		sp = &G_paldata[0];
		dp = ptp;
		tmp = 3 * 256;
		do {
			*dp++ = *sp++;
		} while (--tmp > 0);
	}

	/*
	 * Modify the specified colour index.
	 */
	ptp += 3 * index;
	*ptp = red;
	*(ptp + 1) = grn;
	*(ptp + 2) = blu;

	/*
	 * Modify the palette.
	 */
	ts_1pal(tsp, index, red, grn, blu);

	return;
}	/* end of ts_paltab() */



/*
 * This function gets the red, green, and blue intensities for the specified
 * colour number. It does not matter if the window is prepared for drawing
 * or not when using this function.
 */

ts_getrgb(tsp, colno, redp, grnp, blup)
struct	 wtermin *tsp;		/* pointer to terminal window status */
int		 colno;		/* colour number */
unsigned char	 *redp;		/* where to put red intensity */
unsigned char	 *grnp;		/* where to put green intensity */
unsigned char	 *blup;		/* where to put blue intensity */
{
	Register unsigned char	*p;	/* pointer into palette table */

	if ((p = (unsigned char *)m_find(MR_PALTAB, tsp->t_lu)) == NULL) {
		p = &G_paldata[0];
	}
	p += 3 * colno;
	*redp = *p;
	*grnp = *(p + 1);
	*blup = *(p + 2);

	return;
}	/* end of ts_getrgb() */



/*
 * This function is called when a colour index shall flash. To turn of
 * flashing for a colour index, set 'time1' to zero.
 * OK is returned if we could set the colour to flash, otherwise ERROR.
 * It does not matter if the window is set up for drawing or not when this
 * function is called.
 */

int
ts_flash(tsp, colno, time1, red1, grn1, blu1, time2, red2, grn2, blu2)
struct	wtermin	 *tsp;		/* pointer to terminal window status */
int		 colno;		/* colour number to flash */
unsigned long	 time1;		/* time for 1st colour */
int		 red1;		/* red intensity for 1st colour */
int		 grn1;		/* green intensity for 1st colour */
int		 blu1;		/* blue intensity for 1st colour */
unsigned long	 time2;		/* time for 2nd colour */
int		 red2;		/* red intensity for 2nd colour */
int		 grn2;		/* green intensity for 2nd colour */
int		 blu2;		/* blue intensity for 2nd colour */
{
	Register struct	flshinfo *fip;	/* pointer to flash data table */
	Register struct flshinfo *fip1;	/* pointer into flash data table */
	Register struct	flshinfo *fip2;	/* pointer into flash data table */
	Register	int	 i;	/* counter */
	Register	int	 bflag;	/* any colour is flashing flag */
	Register	int	 id;	/* id. to find the flash data table */
	unsigned	char	 red;	/* red intensity */
	unsigned	char	 grn;	/* green intensity */
	unsigned	char	 blu;	/* blue intensity */

	id = tsp->t_lu;
	if ((fip = (struct flshinfo *)m_find(MR_FLASH, id)) == NULL) {

		/*
		 * No colour flash has been set for this window before.
		 */
		if (time1 == 0) {
		 	return(OK);
		}
		else if ((fip = (struct flshinfo *)m_alloc((long)(MAXFLASH * sizeof(struct flshinfo)),
			 MR_FLASH, id)) == NULL) {
			return(ERROR);		/* failed to allocate memory */
		}

		/*
		 * Initialize all colours to not flashing.
		 */
		i = MAXFLASH;
		fip1 = fip;
		do {
			(fip1++)->fi_time[0] = 0;
		} while (--i > 0);
		fip2 = fip;
	}
	else {

		/*
		 * Try to find the colour index in the table.
		 */
		fip1 = fip;
		fip2 = NULL;
		i = MAXFLASH;
		do {
			if (fip1->fi_time[0] == 0) {
				fip2 = fip1;
			}
			else if (fip1->fi_col == colno) {
				fip2 = fip1;
				break;
			}
			fip1++;
		} while (--i > 0);
	}

	/*
	 * Check that there was an entry left.
	 */
	if (fip2 == NULL) {
		return(ERROR);		/* no */
	}

	/*
	 * Start or stop colour flash for the specified colour index.
	 */
	fip2->fi_time[0] = time1;
	fip2->fi_time[1] = time2;
	fip2->fi_red[0] = red1;
	fip2->fi_red[1] = red2;
	fip2->fi_grn[0] = grn1;
	fip2->fi_grn[1] = grn2;
	fip2->fi_blu[0] = blu1;
	fip2->fi_blu[1] = blu2;
	fip2->fi_col = colno;
	if (v_wtol(tsp->t_wn) == 0) {
		setflash(id, fip2);

		/*
		 * If we are turning flash off for a window, restore the
		 * hardware palette.
		 */
		if (time1 == 0) {
			ts_getrgb(tsp, colno, &red, &grn, &blu);
			ts_1pal(tsp, colno, red, grn, blu);
		}
	}

	/*
	 * Free the table if we have no flashing colours left.
	 */
	if (time1 == 0) {
	 	i = MAXFLASH;
	 	bflag = NO;
	 	do {
	 		if (fip->fi_time[0] > 0) {
	 			bflag = YES;
	 			break;
	 		}
	 		fip++;
	 	} while (--i > 0);
	 	if (bflag == NO) {
	 		m_free(MR_FLASH, id);
	 	}
	}

	return(OK);
}	/* end of ts_flash() */



/*
 * This function is used to "send" characters received from the keyboard to
 * the TTY device driver emulator. It is also used when a terminal emulator
 * wants to send a report back to the "host".
 * The window must NOT be prepared for drawing when calling this funtion.
 */

ts_putchrs(tsp, cp, len)
struct	 wtermin *tsp;		/* pointer to terminal window status */
unsigned char	 *cp;		/* pointer to characters */
int		 len;		/* number of characters */
{
	putonque(tsp, cp, len);
	return;
}	/* end of ts_putchrs() */



/*
 * This function is used to load a font from file. It also makes sure that
 * the window handler remember that the font has been used by the calling
 * window. The window must be prepared for drawing when calling this function.
 * OK is returned if no errors, otherwise ERROR.
 */

int
ts_ldfont(tsp, fn)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			fn;	/* font number */
{
	Register int	rstat;		/* return status */

	(*tsp->t_emuf.ef_edraw)(tsp);
	if ((rstat = loadfont(fn)) == OK) {
		usefont(tsp->t_wn, fn);
	}
	(*tsp->t_emuf.ef_pdraw)(tsp);

	return(rstat);
}	/* end of ts_ldfont() */



/*
 * This function is identical to ts_ldfont() except that the calling window
 * must NOT be prepared for drawing and when the font has been loaded
 * successfully the 't_font' member structure of the terminal window status
 * structure is updated.
 */

int
ts_gfont(tsp, fn)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	fn;	/* font number */
{
	Register struct	ichrgen	*cgenp;		/* pointer to font data */

	if (tsp->t_font.f_font != fn) {

		/*
		 * It is a new font.
		 */
		 
		if (loadfont(fn) != OK) {
			return(ERROR);		/* cannot load the font */
		}

		usefont(tsp->t_wn, fn);
		cgenp = (struct ichrgen *)m_find(MR_FONT, fn);
		tsp->t_font.f_minc = cgenp->ic_head.cg_min;
		tsp->t_font.f_maxc = cgenp->ic_head.cg_max;
		tsp->t_font.f_bsiz.s_x = cgenp->ic_head.cg_xfbs;
		tsp->t_font.f_bsiz.s_y = cgenp->ic_head.cg_yfbs;
		tsp->t_font.f_base = cgenp->ic_head.cg_bas;
		tsp->t_font.f_font = fn;
	}

	return(OK);
}	/* end of ts_gfont() */
