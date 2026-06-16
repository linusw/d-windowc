/* mousehand.c */

/*
 * This file contains routines to handle the mouse (or a similar device).
 */

/* 1985-10-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_mousch()
 *	mchng()
 *	cmdbeg()
 *	mvwin()
 *	szwin()
 *	hintfix()
 *	scrwin()
 *	hindscr()
 *	vindscr()
 *	cpbeg()
 *	cptext()
 *	pnticon()
 *	dcontr()
 *	contr()
 *	hcontr()
 *	vcontr()
 *	contrsup()
 *	cpcontr()
 *	updmpos()
 *	iconsnd()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	mchng(register int);
static	void	cmdbeg(/* void */);
static	void	mvwin(register iwindow *);
static	void	szwin(register iwindow *);
static	void	hintfix(register iwindow *, int *, int *, register struct borddst *);
static	void	scrwin(register iwindow *, register int);
static	void	hindscr(register iwindow *, int, register int, int);
static	void	vindscr(register iwindow *, int, register int, int);
static	void	cpbeg(/* void */);
static	void	cptext(int, iwindow *, int, int, int, int);
static	iicon	*pnticon(register iwindow *, word);
static	void	dcontr(int, int, int, int, register struct borddst *, int);
static	void	contr(register int, register int, int, int, int);
static	void	hcontr(register pix_d, register pix_d, int, int);
static	void	vcontr(register int, register int, int, int);
static	void	contrsup(register int, register int, int, int, col_t, int, int);
static	void	cpcontr(register iwindow *, int, int, int, int);
static	void	updmpos(register pix_d, register pix_d);
static	void	iconsnd(/* void */);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	mchng();
static	void	cmdbeg();
static	void	mvwin();
static	void	szwin();
static	void	hintfix();
static	void	scrwin();
static	void	hindscr();
static	void	vindscr();
static	void	cpbeg();
static	void	cptext();
static	iicon	*pnticon();
static	void	dcontr();
static	void	contr();
static	void	hcontr();
static	void	vcontr();
static	void	contrsup();
static	void	cpcontr();
static	void	updmpos();
static	void	iconsnd();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Routine to handle mouse changes.
 */

void
v_mousch(type, x, y)
int	type;		/* type of change */
int	x;		/* x coordinate of mouse position */
int	y;		/* y coordinate of mouse position */
{
	Register	int	 wn;		/* window number */
	Register	iicon	 *iconp;	/* pointer to icon data */
	Register struct	pntstruc *pdp;		/* pointer to mouse data */
	Register	iwindow	 *wsp;		/* pointer to internal window status */

	pdp = &Gv_mpnt;
	if (pdp->pd_flags & PD_ON) {

		switch (type) {

		case M_MOVE:		/* the mouse has moved */

#ifdef BLINK
			v_offblnk();
#endif BLINK
			updmpos(x, y);		/* update mouse pointer position */
			v_mpon();		/* display mouse pointer at new position */
#ifdef BLINK
			v_onblnk();
#endif BLINK
			if (pdp->pd_flags & PD_ICSND) {
				iconsnd();
			}
			mchng(M_MOVE);		/* report to top window */
			break;

		case M_CMDBEG:		/* "command begin" given */

			cmdbeg();
			break;

		case M_CMDEND:		/* "command end" given */

			if ((wsp = v_pwinno()) != NULL && (iconp = pnticon(wsp, I_END)) != NULL) {
				v_sndicon(iconp);
			}
			else {
				mchng(M_CMDEND);	/* report to top window */
			}
			break;

		case M_CMDLEV:		/* "level command" given */

			/*
			 * Move a window to the top level or move the top
			 * window to the bottom.
			 */
			if (Gv_nnswin > 1) {

				/*
				 * First find out which window we are pointing
				 * into, if any.
				 * The window is the highest level window on
				 * which the mouse pointer is pointing.
				 */
				if ((wsp = v_pwinno()) == NULL) {
					wn = MAXWINS;
				}
				else {
					wn = wsp->iw_wn;
				}
				if (Gv_wtol[wn] >= Gv_nnswin) {

					/*
					 * We are not pointing to any non-
					 * special window, so move the top
					 * window to the bottom.
					 */
					wn = Gv_ltow[0];
				}
				v_wlevel(wn);	/* change level */
			}
			break;

		case M_CPBEG:		/* "copy begin" given */

			cpbeg();
			break;

		default:		/* another "command" has been given */

			mchng(type);		/* report to top window */
			break;
		}
	}

	return;
}	/* end of v_mousch() */



/*
 * Report mouse changes to the top level window.
 */

static void
mchng(type)
int	type;		/* type of mouse change */
{
	Register	int	 x;	/* reported position - x */
	Register	int	 y;	/* reported position - y */
	Register	iwindow	 *wsp;	/* pointer to internal window status */
	Register struct	pntstruc *pdp;	/* pointer to mouse pointer status */

	if (Gv_nwin > 0) {
		wsp = (iwindow *)m_find(MR_WINDOW, Gv_ltow[0]);
		pdp = &Gv_mpnt;

		/*
		 * Compute x position of mouse for top window.
		 */
		x = pdp->pd_mpos.p_x - wsp->iw_vir.r_o.p_x;
		if (x < 0) {
			x = 0;
		}
		else if (x >= wsp->iw_vir.r_s.s_x) {
			x = wsp->iw_vir.r_s.s_x - 1;
		}

		/*
		 * Compute y position of mouse for top window.
		 */
		y = pdp->pd_mpos.p_y - wsp->iw_vir.r_o.p_y;
		if (y < 0) {
			y = 0;
		}
		else if (y >= wsp->iw_vir.r_s.s_y) {
			y = wsp->iw_vir.r_s.s_y - 1;
		}

		/*
		 * Report it.
		 */
		u_mrep(Gv_ltow[0], x, y, type);
	}

	return;
}	/* end of mchng() */



/*
 * "Command begin" has been given, check if something shall be done and if so,
 * do it.
 */

static void
cmdbeg()
{
	Register	int	 x;	/* x coordinate of mouse pointer */
	Register	int	 y;	/* y coordinate of mouse pointer */
	Register	int	 left;	/* left side of area to check */
	Register	int	 low;	/* lower side of area to check */
	Register	int	 n;	/* counter */
	int			 size;	/* visible indicator size */
	Register	iwindow	 *wsp;	/* pointer to internal window status */
	Register	iicon	 *iconp;/* pointer to icon area data */
	Register struct	pntstruc *pdp;	/* pointer to mouse pointer data */
	Register struct	boxactd	 *bxp;	/* pointer to box data */

	pdp = &Gv_mpnt;

	/*
	 * First find out which window we are pointing into.
	 * The window is the highest level window  on which the mouse pointer
	 * is pointing.
	 */
	if ((wsp = v_pwinno()) != NULL) {

		/*
		 * We are pointing into a window.
		 */
		x = pdp->pd_mpos.p_x;
		y = pdp->pd_mpos.p_y;
		n = BOXCOUNT;
		bxp = &Gv_boxdat[0];

		do {
			if (wsp->iw_bpres & bxp->ba_flags) {

				/*
				 * This box is present in the window border.
				 */
				left = bxp->ba_offs.p_x;
				if (left >= 0) {
					left += wsp->iw_ab.r_o.p_x;
				}
				else {
					left += wsp->iw_ab.r_c.p_x;
				}
				low = bxp->ba_offs.p_y;
				if (low >= 0) {
					low += wsp->iw_ab.r_o.p_y;
				}
				else {
					low += wsp->iw_ab.r_c.p_y;
				}
				if (x >= left && x <= left + bxp->ba_size.s_x &&
				    y >= low && y <= low + bxp->ba_size.s_y) {

					/*
					 * Found pointed to box.
					 */
					switch (bxp->ba_act) {

					case BA_CLOS:	/* close box */

						/*
						 * Call the user supplied
						 * function if any has been set
						 * up.
						 */
						if (wsp->iw_closact != NULL) {
							(*(wsp->iw_closact))(wsp->iw_wn);
						}
						return;

					case BA_MOVE:	/* move box */
						mvwin(wsp);
						return;

					case BA_SIZE:	/* size box */
						szwin(wsp);
						return;

					case BA_USCR:	/* scroll up box */
						scrwin(wsp, 3);
						return;

					case BA_DSCR:	/* scroll down box */
						scrwin(wsp, 2);
						return;

					case BA_LSCR:	/* scroll left box */
						scrwin(wsp, 0);
						return;

					case BA_RSCR:	/* scroll right box */
						scrwin(wsp, 1);
						return;
					}
				}
			}

			/*
			 * Try next box.
			 */
			bxp++;
		} while (--n != 0);

		/*
		 * Check if we are pointing to the horizontal indicator.
		 */
		if (wsp->iw_bpres & BXI_HIND) {
			low = wsp->iw_ab.r_o.p_y + (DOUTBLINE + 1);	/* lower side */
			if (y >= low && y <= low + Gv_hw.fg_usr.cf_brdw - 1) {
				n = v_hviloc(wsp, &size);
				left = wsp->iw_ab.r_o.p_x + (unsigned)Gv_hw.fg_2dlbw / 2 +
				      Gv_hw.fg_usr.cf_lbsz + 1 + n;
				if (x >= left - size && x <= left + size) {

					/*
					 * We are pointing to the vertical
					 * visible indicator.
					 */
					hindscr(wsp, n, size, x - left);
				}
				return;
			}
		}

		/*
		 * Check if we are pointing to the vertical indicator.
		 */
		if (wsp->iw_bpres & BXI_VIND) {
			low = wsp->iw_ab.r_c.p_x - (DOUTBLINE + 1);	/* right side */
			if (x >= low - Gv_hw.fg_usr.cf_brdw + 1 && x <= low) {
				n = v_vviloc(wsp, &size);
				low = wsp->iw_ab.r_o.p_y + (unsigned)Gv_hw.fg_2dlbw / 2 +
				      Gv_hw.fg_usr.cf_lbsz + 1 + n;
				if (y >= low - size && y <= low + size) {

					/*
					 * We are pointing to the vertical
					 * visible indicator.
					 */
					vindscr(wsp, n, size, y - low);
				}
				return;
			}
		}

		/*
		 * Check if we are pointing into an "icon-command" area.
		 */
		if ((iconp = pnticon(wsp, I_BEGIN)) != NULL) {
			v_sndicon(iconp);
			return;
		}
	}

	/*
	 * Otherwise report the change to the top level window.
	 */
	mchng(M_CMDBEG);

	return;
}	/* end of cmdbeg() */



/*
 * Move a window using the mouse.
 */

static void
mvwin(wsp)
Register iwindow *wsp;		/* pointer to internal window status */
{
	Register	window	 *winp;		/* used to move window */
	Register struct	borddst	 *bdp;		/* pointer to border data */
	Register struct pntstruc *pdp;		/* pointer to mouse status */
	Register	int	 x;		/* x coordinate of contour */
	Register	int	 y;		/* y coordinate of contour */
	Register	int	 xsize;		/* width of contour */
	Register	int	 ysize;		/* height of contour */
	Register	int	 xd;		/* mouse pointer relative */
	Register	int	 yd;		/* contour */
	int			 type;		/* mouse change type */
	int			 xnew;		/* new mouse position - x */
	int			 ynew;		/* new mouse position - y */

	/*
	 * Start by computing the area occupied by the window.
	 */
	pdp = &Gv_mpnt;
	x = wsp->iw_ab.r_o.p_x;
	y = wsp->iw_ab.r_o.p_y;
	xsize = wsp->iw_ab.r_c.p_x - x;
	ysize = wsp->iw_ab.r_c.p_y - y;

	/*
	 * Compute the distance between the pointer and the lower left corner
	 * of the window.
	 */
	xd = pdp->pd_mpos.p_x - x;
	yd = pdp->pd_mpos.p_y - y;
#ifdef BLINK
	v_offblnk();
#endif BLINK

	/*
	 * Draw the contour of the window.
	 */
	v_mpoff();
	contr(x, y, xsize, ysize, ON);
	v_mpon();

	for ( ; ; ) {

		/*
		 * Wait until a change from the mouse.
		 */
		type = u_wmous(&xnew, &ynew);

		/*
		 * Check what has happened.
		 */
		if (type == M_MOVE) {

			/*
			 * The mouse has moved. Update it.
			 */
			updmpos(xnew, ynew);
			contr(x, y, xsize, ysize, OFF);
			if (pdp->pd_flags & PD_ICSND) {
				v_mpon();
				iconsnd();
				v_mpoff();
			}
			x = pdp->pd_mpos.p_x - xd;
			y = pdp->pd_mpos.p_y - yd;
			if (x + xsize > Gv_hw.fg_scm1.s_x) {
				x = Gv_hw.fg_scm1.s_x - xsize;
			}
			else if (x < 0) {
				x = 0;
			}
			if (y + ysize > Gv_hw.fg_scm1.s_y) {
				y = Gv_hw.fg_scm1.s_y - ysize;
			}
			else if (y < 0) {
				y = 0;
			}

			/*
			 * Redraw the mouse pointer and the contour on the new
			 * positions.
			 */
			contr(x, y, xsize, ysize, ON);
			v_mpon();
		}
		else {
			v_mpoff();
			contr(x, y, xsize, ysize, OFF);
			v_mpon();
#ifdef BLINK
			v_onblnk();
#endif BLINK
			if (type == M_CMDEND) {

				/*
				 * "Command end" given. Move the window to
				 * the new position.
				 */
				winp = &Gv_work.wa_win;
				v_wstat(wsp->iw_wn, winp);
				bdp = &Gv_bordat[wsp->iw_border];
				winp->w_virt.r_o.p_x = x - wsp->iw_win.r_o.p_x + bdp->bd_left;
				winp->w_virt.r_o.p_y = y - wsp->iw_win.r_o.p_y + bdp->bd_down;
				v_walter(wsp->iw_wn, winp);
			}
			break;
		}
	}	/* for ( ; ; ) */

	return;
}	/* end of mvwin() */



/*
 * Alter the size of a window using the mouse.
 */

static void
szwin(wsp)
Register iwindow *wsp;		/* pointer to internal window status */
{
	Register	window	 *winp;		/* used to alter size of window */
	Register struct	borddst	 *bdp;		/* pointer to border data */
	Register struct	pntstruc *pdp;		/* pointer to mouse status */
	Register	int	 x;		/* x coordinate of contour */
	Register	int	 y;		/* y coordinate of contour */
	int			 xsize;		/* width of contour minus 1 */
	int			 ysize;		/* height of contour minus 1 */
	Register	int	 xd;		/* mouse pointer relative */
	Register	int	 yd;		/* contour */
	Register		 tmp;		/* temporary */
	int			 xnew;		/* new mouse position - x */
	int			 ynew;		/* new mouse position - y */

	/*
	 * Start by computing the area occupied by the window.
	 */
	pdp = &Gv_mpnt;
	x = wsp->iw_ab.r_o.p_x;
	xsize = wsp->iw_ab.r_c.p_x - x;
	ysize = wsp->iw_ab.r_c.p_y - wsp->iw_ab.r_o.p_y;

	/*
	 * Compute the distance between the pointer and the lower right corner.
	 */
	xd = x + xsize - pdp->pd_mpos.p_x;
	yd = pdp->pd_mpos.p_y - wsp->iw_ab.r_o.p_y;
	bdp = &Gv_bordat[wsp->iw_border];
	if (wsp->iw_stat & SZHINT) {
		hintfix(wsp, &xsize, &ysize, bdp);
	}
	y = wsp->iw_ab.r_c.p_y - ysize;
#ifdef BLINK
	v_offblnk();
#endif BLINK

	/*
	 * Draw the contour of the window.
	 */
	v_mpoff();
	dcontr(x, y, xsize, ysize, bdp, ON);
	v_mpon();

	for ( ; ; ) {

		/*
		 * Wait until a change from the mouse.
		 */
		tmp = u_wmous(&xnew, &ynew);

		/*
		 * Check what has happened.
		 */
		if (tmp == M_MOVE) {

			/*
			 * The mouse has moved. Update it.
			 */
			updmpos(xnew, ynew);
			dcontr(x, y, xsize, ysize, bdp, OFF);
			if (pdp->pd_flags & PD_ICSND) {
				v_mpon();
				iconsnd();
				v_mpoff();
			}
			xsize = pdp->pd_mpos.p_x - x + xd;
			ysize = wsp->iw_ab.r_c.p_y - pdp->pd_mpos.p_y + yd;
			tmp = wsp->iw_vir.r_s.s_x + bdp->bd_left + bdp->bd_right - 1;
			if (xsize > tmp) {
				xsize = tmp;
			}
			tmp = Gv_hw.fg_scm1.s_x - x;
			if (xsize > tmp) {
				xsize = tmp;
			}
			else {
				tmp = bdp->bd_left + bdp->bd_right;
				if (xsize < tmp) {
					xsize = tmp;
				}
			}
			tmp = wsp->iw_vir.r_s.s_y + bdp->bd_up + bdp->bd_down - 1;
			if (ysize > tmp) {
				ysize = tmp;
			}
			else {
				tmp = bdp->bd_down + bdp->bd_up;
				if (ysize < tmp) {
					ysize = tmp;
				}
			}
			if ((tmp = wsp->iw_ab.r_c.p_y - ysize) < 0) {
				ysize += tmp;
			}
			if (wsp->iw_stat & SZHINT) {
				hintfix(wsp, &xsize, &ysize, bdp);
			}
			y = wsp->iw_ab.r_c.p_y - ysize;

			/*
			 * Redraw the mouse pointer and the contour on the new
			 * positions.
			 */
			dcontr(x, y, xsize, ysize, bdp, ON);
			v_mpon();
		}
		else {
			v_mpoff();
			dcontr(x, y, xsize, ysize, bdp, OFF);
			v_mpon();
#ifdef BLINK
			v_onblnk();
#endif BLINK
			if (tmp == M_CMDEND) {

				/*
				 * "Command end" has been given. Alter the
				 * size of the window.
				 */
				winp = &Gv_work.wa_win;
				v_wstat(wsp->iw_wn, winp);
				x += bdp->bd_left;
				xsize -= bdp->bd_left + bdp->bd_right - 1;
				winp->w_wind.r_s.s_x = xsize;
				tmp = winp->w_virt.r_s.s_x - xsize;
				if (winp->w_wind.r_o.p_x > (pix_d)tmp) {
					winp->w_wind.r_o.p_x = tmp;
					winp->w_virt.r_o.p_x = x - tmp;
				}
				y += bdp->bd_down;
				ysize -= bdp->bd_up + bdp->bd_down - 1;
				winp->w_virt.r_o.p_y += winp->w_wind.r_s.s_y - ysize;
				tmp = winp->w_virt.r_s.s_y - ysize;
				if (winp->w_wind.r_o.p_y > (pix_d)tmp) {
					winp->w_wind.r_o.p_y = tmp;
					winp->w_virt.r_o.p_y = y - tmp;
				}
				winp->w_wind.r_s.s_y = ysize;

				/*
				 * Now we are ready to alter the window.
				 */
				v_walter(wsp->iw_wn, winp);
			}
			break;
		}
	}	/* for ( ; ; ) */

	return;
}	/* end of szwin() */



/*
 * This function is called by szwin() to adjust the size of the window when
 * a "hint size" has been set for the window being resized.
 */

static void
hintfix(wsp, xszp, yszp, bdp)
Register	iwindow *wsp;		/* pointer to internal window status */
int		 	*xszp;		/* pointer to width to modify */
int		 	*yszp;		/* pointer to height to modify */
Register struct	borddst	*bdp;		/* pointer to border data */
{
	Register int	oldxsz;	/* old width */
	Register int	oldysz;	/* old height */
	Register long	size;	/* possible new width or height */
	Register int	bw;	/* border width */
	Register int	bh;	/* border height */

	bw = bdp->bd_left + bdp->bd_right;
	bh = bdp->bd_down + bdp->bd_up;
	oldxsz = *xszp - bw + 1;
	oldysz = *yszp - bh + 1;
	size = oldysz * wsp->iw_hint.s_x + (unsigned int)wsp->iw_hint.s_y / 2;
	size /= wsp->iw_hint.s_y;
	size--;
	if ((int)size < 0) {
		size = 0;
	}
	if ((int)size < oldxsz) {
		*xszp = (int)size + bw;
	}
	size = oldxsz * wsp->iw_hint.s_y + (unsigned int)wsp->iw_hint.s_x / 2;
	size /= wsp->iw_hint.s_x;
	size--;
	if ((int)size < 0) {
		size = 0;
	}
	if ((int)size < oldysz) {
		*yszp = (int)size + bh;
	}

	return;
}	/* end of hintfix() */



/*
 * Scroll a window one symbol row or column up, down, left, or right.
 * 'flag' indicates the direction as follows:
 *   flag = 0		scroll left
 *   flag = 1		scroll right
 *   flag = 2		scroll down
 *   flag = 3		scroll up
 */

static void
scrwin(wsp, flag)
Register iwindow *wsp;		/* internal window status structure */
Register int	 flag;		/* scroll direction flag */
{
	Register window	 *winp;	/* structure used to alter window */
	Register pix_d	 tmp;	/* temporary */

	winp = &Gv_work.wa_win;
	v_wstat(wsp->iw_wn, winp);

	tmp = wsp->iw_scsiz.s_x + 1;
	if (flag == 0) {
		winp->w_wind.r_o.p_x -= tmp;
		winp->w_virt.r_o.p_x += tmp;
		if (winp->w_wind.r_o.p_x < 0) {
			winp->w_virt.r_o.p_x += winp->w_wind.r_o.p_x;
			winp->w_wind.r_o.p_x = 0;
		}
	}

	if (flag == 1) {
		winp->w_wind.r_o.p_x += tmp;
		winp->w_virt.r_o.p_x -= tmp;
		tmp = winp->w_virt.r_s.s_x - winp->w_wind.r_s.s_x;
		if (winp->w_wind.r_o.p_x > tmp) {
			winp->w_virt.r_o.p_x += winp->w_wind.r_o.p_x - tmp;
			winp->w_wind.r_o.p_x = tmp;
		}
	}

	tmp = wsp->iw_scsiz.s_y + 1;
	if (flag == 2) {
		winp->w_wind.r_o.p_y -= tmp;
		winp->w_virt.r_o.p_y += tmp;
		if (winp->w_wind.r_o.p_y < 0) {
			winp->w_virt.r_o.p_y += winp->w_wind.r_o.p_y;
			winp->w_wind.r_o.p_y = 0;
		}
	}

	if (flag == 3) {
		winp->w_wind.r_o.p_y += tmp;
		winp->w_virt.r_o.p_y -= tmp;
		tmp = winp->w_virt.r_s.s_y - winp->w_wind.r_s.s_y;
		if (winp->w_wind.r_o.p_y > tmp) {
			winp->w_virt.r_o.p_y += winp->w_wind.r_o.p_y - tmp;
			winp->w_wind.r_o.p_y = tmp;
		}
	}

	/*
	 * Now do the scroll.
	 */
	v_walter(wsp->iw_wn, winp);

	return;
}	/* scrwin() */



/*
 * Scroll a window  by moving the horizontal visible indicator.
 */

static void
hindscr(wsp, center, size, offs)
Register iwindow *wsp;		/* pointer to internal window status */
int		 center;	/* center of indicator relative indicator area */
Register int	 size;		/* half the size of the indicator */
int		 offs;		/* offsett from center when pointing to */
{
	Register int	newcenter;	/* new center of indicator */
	Register int	wsize;		/* total size of indicator area */
	Register int	left;		/* left side of indicator area */
	Register int	type;		/* type of mouse change */
	int		xnew;		/* new mouse position - x */
	int		ynew;		/* new mouse position - y */
	Register window	*winp;		/* used to scroll window */

	newcenter = center;
	wsize = wsp->iw_bwsiz.s_x - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
	left = wsp->iw_ab.r_o.p_x + (unsigned)Gv_hw.fg_2dlbw / 2 + Gv_hw.fg_usr.cf_lbsz + 1;
#ifdef BLINK
	v_offblnk();
#endif BLINK

	for ( ; ; ) {

		/*
		 * Wait until a change from the mouse.
		 */
		type = u_wmous(&xnew, &ynew);
		if (type == M_MOVE) {

			/*
			 * The mouse has moved.
			 */
			updmpos(xnew, ynew);
			newcenter = xnew - left - offs;
			if (newcenter < size) {
				newcenter = size;
			}
			else if (newcenter >= wsize - size) {
				newcenter = wsize - size - 1;
			}

			/*
			 * Redisplay the indicator.
			 */
			v_dsphind(wsp, newcenter, size, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);
			v_mpon();
			if (Gv_mpnt.pd_flags & PD_ICSND) {
				iconsnd();
			}
		}
		else {
			if (type != M_CMDEND) {

				/*
				 * Something illegal was entered. Restore the
				 * indicator and then exit.
				 */
				v_mpoff();
				v_dsphind(wsp, center, size, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);
				v_mpon();
#ifdef BLINK
				v_onblnk();
#endif BLINK
			}
			else {

				/*
				 * "Command end" has been given, scroll the
				 * window.
				 */
#ifdef BLINK
				v_onblnk();
#endif BLINK
				winp = &Gv_work.wa_win;
				v_wstat(wsp->iw_wn, winp);
				newcenter *= wsp->iw_vir.r_s.s_x;
				newcenter /= wsize;
				newcenter -= (unsigned)wsp->iw_win.r_s.s_x / 2;
				if (newcenter < 0) {
					newcenter = 0;
				}
				type = wsp->iw_vir.r_s.s_x - wsp->iw_win.r_s.s_x;
				if (newcenter > type) {
					newcenter = type;
				}
				winp->w_virt.r_o.p_x += wsp->iw_win.r_o.p_x - newcenter;
				winp->w_wind.r_o.p_x = newcenter;

				/*
				 * Now we are ready to scroll the window.
				 */
				v_walter(wsp->iw_wn, winp);
			}
			break;
		}
	}

	return;
}	/* end of hindscr() */



/*
 * Scroll a window by moving the vertical visible indicator.
 */

static void
vindscr(wsp, center, size, offs)
Register iwindow *wsp;		/* pointer to internal window status */
int		 center;	/* center of indicator relative indicator area */
Register int	 size;		/* half the size of the indicator */
int		 offs;		/* offsett from center when pointing to */
{
	Register int	newcenter;	/* new center of indicator */
	Register int	wsize;		/* total size of indicator area */
	Register int	low;		/* lower side of indicator area */
	Register int	type;		/* type of mouse change */
	int		xnew;		/* new mouse position - x */
	int		ynew;		/* new mouse position - y */
	Register window	*winp;		/* used to scroll window */

	newcenter = center;
	wsize = wsp->iw_bwsiz.s_y - (Gv_hw.fg_2dlbw + 2 * Gv_hw.fg_usr.cf_lbsz + 2);
	low = wsp->iw_ab.r_o.p_y + (unsigned)Gv_hw.fg_2dlbw / 2 + Gv_hw.fg_usr.cf_lbsz + 1;
#ifdef BLINK
	v_offblnk();
#endif BLINK

	for ( ; ; ) {

		/*
		 * Wait until a change from the mouse.
		 */
		type = u_wmous(&xnew, &ynew);
		if (type == M_MOVE) {

			/*
			 * The mouse has moved.
			 */
			updmpos(xnew, ynew);
			newcenter = ynew - low - offs;
			if (newcenter < size) {
				newcenter = size;
			}
			else if (newcenter >= wsize - size) {
				newcenter = wsize - size - 1;
			}

			/*
			 * Redisplay the indicator.
			 */
			v_dspvind(wsp, newcenter, size, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);
			v_mpon();
			if (Gv_mpnt.pd_flags & PD_ICSND) {
				iconsnd();
			}
		}
		else {
			if (type != M_CMDEND) {

				/*
				 * Something illegal was entered. Restore the
				 * indicator and then exit.
				 */
				v_mpoff();
				v_dspvind(wsp, center, size, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);
				v_mpon();
#ifdef BLINK
				v_onblnk();
#endif BLINK
			}
			else {

				/*
				 * "Command end" has been given, scroll the
				 * window.
				 */
#ifdef BLINK
				v_onblnk();
#endif BLINK
				winp = &Gv_work.wa_win;
				v_wstat(wsp->iw_wn, winp);
				newcenter *= wsp->iw_vir.r_s.s_y;
				newcenter /= wsize;
				newcenter -= (unsigned)wsp->iw_win.r_s.s_y / 2;
				if (newcenter < 0) {
					newcenter = 0;
				}
				type = wsp->iw_vir.r_s.s_y - wsp->iw_win.r_s.s_y;
				if (newcenter > type) {
					newcenter = type;
				}
				winp->w_virt.r_o.p_y += wsp->iw_win.r_o.p_y - newcenter;
				winp->w_wind.r_o.p_y = newcenter;

				/*
				 * Now we are ready to scroll the window.
				 */
				v_walter(wsp->iw_wn, winp);
			}
			break;
		}
	}

	return;
}	/* end of vindscr() */



/*
 * "Copy begin" has been given. If the pointed to window has the text contents
 * saved, begin text copying between windows. Otherwise report the change to
 * the top level window.
 */

static void
cpbeg()
{
	Register	iwindow  *wsp;	/* pointer to internal window status */
	Register struct	pntstruc *pdp;	/* pointer to mouse pointer data */
	Register	iwindow	 *dwsp;	/* internal status for destination window */
	Register	int	 xbegc;	/* symbol coordinate of first corner */
	Register	int	 ybegc;	/* symbol coordinate of first corner */
	Register	int	 xcurc;	/* symbol coordinate of current corner */
	Register	int	 ycurc;	/* symbol coordinate of current corner */
	Register	int	 x;	/* work variable */
	Register	int	 y;	/* work variable */
	int			 xssz;	/* width of symbol box */
	int			 yssz;	/* height of symbol box */
	int			 xnew;	/* used to get new mouse position */
	int			 ynew;	/* used to get new mouse position */

	pdp = &Gv_mpnt;
	if ((wsp = v_pwinno()) == NULL || (wsp->iw_flags & W_STEXT) == 0 ||
	    pdp->pd_mpos.p_x < wsp->iw_anb.r_o.p_x || pdp->pd_mpos.p_x > wsp->iw_anb.r_c.p_x ||
	    pdp->pd_mpos.p_y < wsp->iw_anb.r_o.p_y || pdp->pd_mpos.p_y > wsp->iw_anb.r_c.p_y) {

		/*
		 * We are not pointing to a text window. Report the change.
		 */
		mchng(M_CPBEG);
	}
	else {

		/*
		 * Below the fact that the symbol cursor increment cannot be
		 * changed for a text window is used.
		 */
		xssz = wsp->iw_scsiz.s_x + 1;
		yssz = wsp->iw_scsiz.s_y + 1;
		xcurc = xbegc = (pdp->pd_mpos.p_x - wsp->iw_vir.r_o.p_x) / xssz;
		ycurc = ybegc = (wsp->iw_vir.r_o.p_y + wsp->iw_vir.r_s.s_y - 1 - pdp->pd_mpos.p_y) / yssz;
		if (xbegc < wsp->iw_tsiz.s_x && ybegc < wsp->iw_tsiz.s_y) {
#ifdef BLINK
			v_offblnk();
#endif BLINK

			/*
			 * We are pointing to a symbol box.
			 */
			v_mpoff();
			cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
			v_mpon();

			for ( ; ; ) {

				/*
				 * Wait until a change from the mouse and then
				 * act depending on the type of the change.
				 */
				x = u_wmous(&xnew, &ynew);

				if (x == M_MOVE) {

					/*
					 * The mouse has moved.
					 */
					updmpos(xnew, ynew);
					cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
					if (pdp->pd_flags & PD_ICSND) {
						v_mpon();
						iconsnd();
						v_mpoff();
					}
					xcurc = (pdp->pd_mpos.p_x - wsp->iw_vir.r_o.p_x) / xssz;
					ycurc = (wsp->iw_vir.r_o.p_y + wsp->iw_vir.r_s.s_y - 1 -
						 pdp->pd_mpos.p_y) / yssz;
					if (xcurc < 0) {
						xcurc = 0;
					}
					else if (xcurc >= wsp->iw_tsiz.s_x) {
						xcurc = wsp->iw_tsiz.s_x - 1;
					}
					if (ycurc < 0) {
						ycurc = 0;
					}
					else if (ycurc >= wsp->iw_tsiz.s_y) {
						ycurc = wsp->iw_tsiz.s_y - 1;
					}
					cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
					v_mpon();
				}
				else if (x != M_CPEND) {

					/*
					 * Illegal input, abort.
					 */
					v_mpoff();
					cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
					v_mpon();
					break;
				}
				else {

					/*
					 * Copy end has been given.
					 */
					for ( ; ; ) {
						x = u_wmous(&xnew, &ynew);
						if (x == M_MOVE) {
							updmpos(xnew, ynew);
							if (pdp->pd_flags & PD_ICSND) {
								cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
								v_mpon();
								iconsnd();
								v_mpoff();
								cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
							}
							v_mpon();
						}
						else {
							v_mpoff();
							cpcontr(wsp, xbegc, ybegc, xcurc, ycurc);
							v_mpon();
							if (x == M_CPBEG && (dwsp = v_pwinno()) != NULL) {
								x = xbegc;
								if (xbegc > xcurc) {
									x = xcurc;
									xcurc = xbegc;
								}
								y = ybegc;
								if (ybegc > ycurc) {
									y = ycurc;
									ycurc = ybegc;
								}
								cptext(dwsp->iw_wn, wsp, x, y,
								       xcurc - x + 1, ycurc - y + 1);
							}
							break;
						}
					}
					break;
				}
			}
#ifdef BLINK
			v_onblnk();
#endif BLINK
		}
	}

	return;
}	/* end of cpbeg() */



/*
 * This function is called by cpbeg() when text shall be copied from one
 * window to another.
 */

static void
cptext(wn, wsp, x, y, xsz, ysz)
int	wn;	/* destination window number */
iwindow	*wsp;	/* pointer to internal status for source window */
int	x;	/* column position for first character to copy */
int	y;	/* row position for first character to copy */
int	xsz;	/* number of columns to copy */
int	ysz;	/* number of rows to copy */
{
	Register unsigned char	 *cp;	/* pointer into text copy buffer */
	Register	  int	 *ip;	/* pointer to text save row indices */
	Register struct	  txtsav *sp;	/* pointer to saved text */
	Register	  int	 width;	/* width of area to copy */
	Register	  int	 height;/* height of area to copy */

	if (m_find(MR_CPTXT, wn) == NULL &&
	    (cp = (unsigned char *)m_alloc((long)(xsz * ysz * sizeof(unsigned char)),
	     MR_CPTXT, wn)) != NULL) {
		ip = (int *)m_find(MR_SAVTXT, wsp->iw_wn);

		/*
		 * Copy the text to the allocated buffer.
		 */
		height = ysz;
		do {
			sp = (struct txtsav *)((char *)ip + *(ip + y++)) + x;
			width = xsz;
			do {
				*cp++ = (sp++)->ts_code;
			} while (--width > 0);
		} while (--height > 0);

		/*
		 * Call the user supplied function to inform about the copy.
		 */
		u_cptxt(wn, xsz, ysz);
	}

	return;
}	/* end of cptext() */



/*
 * Check if the mouse pointer points into an icon command area in the window
 * pointed to by 'wsp'.
 * 'flag' is I_BEGIN or I_END depending on if "command begin" or "command end"
 * has been given from the mouse.
 */

static iicon *
pnticon(wsp, flag)
Register iwindow *wsp;		/* pointer to window status */
word		 flag;
{
	Register iicon	 *iconp;	/* pointer to icon data */
	Register pix_d	 left;		/* left side of area to check */
	Register pix_d	 down;		/* lower side of area to check */
	Register pix_d	 x;		/* x coordinate of mouse pointer */
	Register pix_d	 y;		/* y coordinate of mouse pointer */

	x = Gv_mpnt.pd_mpos.p_x;
	y = Gv_mpnt.pd_mpos.p_y;

	if (x >= wsp->iw_anb.r_o.p_x && x <= wsp->iw_anb.r_c.p_x &&
	    y >= wsp->iw_anb.r_o.p_y && y <= wsp->iw_anb.r_c.p_y) {

		/*
		 * We are not pointing to the border of the window.
		 */
		iconp = (iicon *)m_find(MR_ICON, wsp->iw_wn);
		while (iconp != NULL) {
			if (iconp->ii_flags & flag) {
				left = wsp->iw_vir.r_o.p_x + iconp->ii_area.r_o.p_x;
				down = wsp->iw_vir.r_o.p_y + iconp->ii_area.r_o.p_y;
				if (x >= left && x < left + iconp->ii_area.r_s.s_x &&
				    y >= down && y < down + iconp->ii_area.r_s.s_y) {
					return(iconp);
				}
			}
			iconp = (iicon *)m_fnext((char *)iconp);
		}
	}

	return(NULL);		/* no hit */
}	/* end of pnticon() */



/*
 * Draw or remove a double line contour (used when altering the size of a
 * window).
 */

static void
dcontr(x, y, xsize, ysize, bdp, flg)
int			x;	/* coordinate of lower left corner of outer */
int			y;	/* lines of the contour */
int			xsize;	/* x size of contour minus one */
int			ysize;	/* y size of contour minus one */
Register struct borddst	*bdp;	/* pointer to border data */
int			flg;	/* draw or remove contour flag (ON / OFF) */
{
	contr(x, y, xsize, ysize, flg);
	contr(x + bdp->bd_left - 1, y + bdp->bd_down - 1, xsize - bdp->bd_left - bdp->bd_right + 2,
		ysize - bdp->bd_up - bdp->bd_down + 2, flg);

	return;
}	/* end of dcontr() */



/*
 * Draw or remove a contour of a window.
 * 'flg' indicates what to do with the contour (draw or remove).
 * Warning: This routine assumes that the contour is inside the screen.
 */

static void
contr(x, y, xsize, ysize, flg)
Register int	x;		/* coordinate of lower left corner */
Register int	y;		/* of the contour */
Register int	xsize;		/* x size of the contour minus one */
Register int	ysize;		/* y size of the contour minus one */
Register int	flg;		/* draw or remove contour flag (ON / OFF) */
{
	/*
	 * The lower horizontal line.
	 */
	hcontr(x, y, xsize, flg);

	/*
	 * The upper horizontal line.
	 */
	hcontr(x, y + ysize, xsize, flg);

	/*
	 * The left vertical line.
	 */
	vcontr(x, y, ysize, flg);

	/*
	 * The right vertical line.
	 */
	vcontr(x + xsize, y, ysize, flg);

	return;
}	/* end of contr() */



/*
 * Routine used by contr() to draw horizontal lines.
 */

static void
hcontr(x, y, len, onoff)
Register pix_d	x;		/* x coordinate of start of line */
Register pix_d	y;		/* y coordinate of start of line */
int		len;		/* length minus one of line */
int		onoff;		/* draw or remove flag */
{
	Register winpart *wrp;	/* pointer to window part */
	Register iwindow *wsp;	/* pointer to internal window status */
	Register int	 tmp;	/* temporary */
	Register col_t	 invcol;/* colour used to draw the line */
	Register int	 wn;	/* window number */
	Register int	 i;	/* loop index */

	do {

		/*
		 * First find the window (or background) which occupies the
		 * current start of the line.
		 */
		wn = MAXWINS;
		for (i = 0 ; i < Gv_nwin ; i++) {
			tmp = Gv_ltow[i];
			wsp = (iwindow *)m_find(MR_WINDOW, tmp);
			if (x >= wsp->iw_ab.r_o.p_x && x <= wsp->iw_ab.r_c.p_x &&
			    y >= wsp->iw_ab.r_o.p_y && y <= wsp->iw_ab.r_c.p_y) {
				wn = tmp;
				break;
			}
		}

		/*
		 * Find the window part we are pointing to.
		 */
		wrp = Gv_wpp[wn];
		while (x < wrp->wp_b.r_o.p_x || x > wrp->wp_b.r_c.p_x ||
		       y < wrp->wp_b.r_o.p_y || y > wrp->wp_b.r_c.p_y) {
			wrp++;
		}

		/*
		 * Compute the length of the line part and the colour of it.
		 */
		if (wn == MAXWINS) {
			tmp = wrp->wp_b.r_c.p_x;
			invcol = Gv_bgd.bd_ccol;
		}
		else if (x >= wsp->iw_anb.r_o.p_x && x <= wsp->iw_anb.r_c.p_x &&
			 y >= wsp->iw_anb.r_o.p_y && y <= wsp->iw_anb.r_c.p_y) {

			/*
			 * We are inside a window (not at a window border).
			 */
			if (wrp->wp_b.r_c.p_x < wsp->iw_anb.r_c.p_x) {
				tmp = wrp->wp_b.r_c.p_x;
			}
			else {
				tmp = wsp->iw_anb.r_c.p_x;
			}
			if (wsp->iw_flags & W_IEXBF) {
				invcol = (*Gv_trcol)(wsp->iw_cbcol ^ wsp->iw_cfcol);
			}
			else {
				invcol = wsp->iw_invmsk;
			}
		}
		else {

			/*
			 * We are pointing to a window border.
			 */
			if (y < wsp->iw_anb.r_o.p_y || y > wsp->iw_anb.r_c.p_y ||
			    x > wsp->iw_anb.r_c.p_x) {
				tmp = wrp->wp_b.r_c.p_x;
			}
			else {
				if (wrp->wp_b.r_c.p_x < wsp->iw_anb.r_o.p_x) {
					tmp = wrp->wp_b.r_c.p_x;
				}
				else {
					tmp = wsp->iw_anb.r_o.p_x - 1;
				}
			}
			invcol = (*Gv_trcol)(wsp->iw_bcol ^ wsp->iw_fcol);
		}
		tmp -= x;
		if (tmp > len) {
			tmp = len;
		}

		/*
		 * Draw the line part.
		 */
		contrsup(x, y, tmp, 0, invcol, onoff, wn);

		tmp++;
		x += tmp;
	} while ((len -= tmp) >= 0);

	return;
}	/* end of hcontr() */



/*
 * Routine used by contr() to draw vertical lines.
 */

static void
vcontr(x, y, len, onoff)
Register int	x;		/* x coordinate of start of line */
Register int	y;		/* y coordinate of start of line */
Register int	len;		/* length minus one of line */
int		onoff;		/* draw or remove flag */
{
	Register winpart *wrp;	/* pointer to window part */
	Register iwindow *wsp;	/* pointer to internal window status */
	Register int	 tmp;	/* temporary */
	Register col_t	 invcol;/* colour used to draw the line */
	Register int	 wn;	/* window number */
	Register int	 i;	/* loop index */

	/*
	 * In order to draw the border contours correctly, remove the start
	 * and ending pixels of the vertical lines.
	 */
	if ((len -= 2) >= 0) {
		y++;
		do {

			/*
			 * First find the window (or background) which
			 * occupies the current start of the line.
			 */
			wn = MAXWINS;
			for (i = 0 ; i < Gv_nwin ; i++) {
				tmp = Gv_ltow[i];
				wsp = (iwindow *)m_find(MR_WINDOW, tmp);
				if (x >= wsp->iw_ab.r_o.p_x && x <= wsp->iw_ab.r_c.p_x &&
				    y >= wsp->iw_ab.r_o.p_y && y <= wsp->iw_ab.r_c.p_y) {
					wn = tmp;
					break;
				}
			}

			/*
			 * Find the window part we are pointing to.
			 */
			wrp = Gv_wpp[wn];
			while (x < wrp->wp_b.r_o.p_x || x > wrp->wp_b.r_c.p_x ||
			       y < wrp->wp_b.r_o.p_y || y > wrp->wp_b.r_c.p_y) {
				wrp++;
			}

			/*
			 * Compute the length of the line part and the colour
			 * of it.
			 */
			if (wn == MAXWINS) {
				tmp = wrp->wp_b.r_c.p_y;
				invcol = Gv_bgd.bd_ccol;
			}
			else if (x >= wsp->iw_anb.r_o.p_x && x <= wsp->iw_anb.r_c.p_x &&
				 y >= wsp->iw_anb.r_o.p_y && y <= wsp->iw_anb.r_c.p_y) {

				/*
				 * We are inside a window (not at a window
				 * border).
				 */
				if (wrp->wp_b.r_c.p_y < wsp->iw_anb.r_c.p_y) {
					tmp = wrp->wp_b.r_c.p_y;
				}
				else {
					tmp = wsp->iw_anb.r_c.p_y;
				}
				if (wsp->iw_flags & W_IEXBF) {
					invcol = (*Gv_trcol)(wsp->iw_cbcol ^ wsp->iw_cfcol);
				}
				else {
					invcol = wsp->iw_invmsk;
				}
			}
			else {

				/*
				 * We are pointing to a window border.
				 */
				if (x < wsp->iw_anb.r_o.p_x || x > wsp->iw_anb.r_c.p_x ||
				    y > wsp->iw_anb.r_c.p_y) {
					tmp = wrp->wp_b.r_c.p_y;
				}
				else {
					if (wrp->wp_b.r_c.p_y < wsp->iw_anb.r_o.p_y) {
						tmp = wrp->wp_b.r_c.p_y;
					}
					else {
						tmp = wsp->iw_anb.r_o.p_y - 1;
					}
				}
				invcol = (*Gv_trcol)(wsp->iw_bcol ^ wsp->iw_fcol);
			}
			tmp -= y;
			if (tmp > len) {
				tmp = len;
			}

			/*
			 * Draw the line part.
			 */
			contrsup(x, y, 0, tmp, invcol, onoff, wn);

			tmp++;
			y += tmp;
		} while ((len -= tmp) >= 0);
	}

	return;
}	/* end of vcontr() */



/*
 * Support function used by hcontr() and vcontr() to draw an appropriate
 * line.
 */

static void
contrsup(x, y, xlen, ylen, invcol, onoff, wn)
Register int	x;	/* starting point of line, x coordiante */
Register int	y;	/* starting point of line, y coordinate */
int		xlen;	/* length of line, x direction */
int		ylen;	/* length of line, y direction */
col_t		invcol;	/* colour used to draw the line */
int		onoff;	/* remove or not flag (ON / OFF) */
Register int	wn;	/* window number or MAXWINS */
{
	Register	  winpart *wrp;		/* pointer to window part */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */

	if (wn == MAXWINS && onoff == OFF) {

		/*
		 * Remove a drawn line in the background.
		 */
		wrp = &Gv_wpt1r[0];
		wrp->wp_b.r_o.p_x = x;
		wrp->wp_b.r_o.p_y = y;
		wrp->wp_b.r_c.p_x = x + xlen;
		wrp->wp_b.r_c.p_y = y + ylen;
		v_clrbgr(wrp);
	}
	else {

		/*
		 * Set up the ACRTC.
		 */
		cmdreg = GCADDR();
		ACCWEMPTY();
		AWTCMD(Wpr(RN_CL0), cmdreg);	/* background colour */
		AWTCMD(invcol, cmdreg);
		AWTCMD(Wpr(RN_CL1), cmdreg);	/* foreground colour */
		AWTCMD(invcol, cmdreg);

		/*
		 * Draw the line.
		 */
		ACCWEMPTY();
		AWTCMD(Amove(), cmdreg);	/* position CP */
		AWTCMD(x, cmdreg);
		AWTCMD(y, cmdreg);
		if (wn == MAXWINS) {
			AWTCMD(Rline(AR_NCK, COL_01, OPM_RPL), cmdreg);
		}
		else {
			AWTCMD(Rline(AR_NCK, COL_01, OPM_EOR), cmdreg);
		}
		AWTCMD(xlen, cmdreg);
		AWTCMD(ylen, cmdreg);
		if (wn == MAXWINS) {
			AWTCMD(Dot(AR_NCK, COL_01, OPM_RPL), cmdreg);
		}
		else {
			AWTCMD(Dot(AR_NCK, COL_01, OPM_EOR), cmdreg);
		}
	}

	return;
}	/* end of contrsup() */



/*
 * Function used to draw the contour used when marking text for copying.
 */

static void
cpcontr(wsp, xc1, yc1, xc2, yc2)
Register iwindow *wsp;	/* pointer to internal status for source window */
int		 xc1;	/* x symbol coordinate for first corner */
int		 yc1;	/* y symbol coordinate for first corner */
int		 xc2;	/* x symbol coordinate for second corner */
int		 yc2;	/* y symbol coordinate for second corner */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register	  int	  x1;		/* x coordinate of upper left corner */
	Register	  int	  y1;		/* y coordinate of upper left corner */
	Register	  int	  x2;		/* x coordinate of lower right corner */
	Register	  int	  y2;		/* y coordinate of lower right corner */
	Register	  int	  n;		/* window part counter */
	Register	  col_t	  invcol;	/* colour used when inverting */

	/*
	 * Swap coordinates if necessary and convert to pixel coordinates.
	 */
	if (xc1 <= xc2) {
		x1 = xc1;
		x2 = xc2;
	}
	else {
		x1 = xc2;
		x2 = xc1;
	}
	if (yc1 <= yc2) {
		y1 = yc1;
		y2 = yc2;
	}
	else {
		y1 = yc2;
		y2 = yc1;
	}

	/*
	 * The fact that the symbol cursor increment cannot be changed for a
	 * "text" window is used below.
	 */
	xc1 = wsp->iw_scsiz.s_x + 1;
	yc1 = wsp->iw_scsiz.s_y + 1;
	x1 *= xc1;
	x1 += wsp->iw_vir.r_o.p_x;
	x2 *= xc1;
	x2 += wsp->iw_vir.r_o.p_x + xc1 - 1;
	y1 = wsp->iw_vir.r_o.p_y + wsp->iw_vir.r_s.s_y - 1 - y1 * yc1;
	y2 = wsp->iw_vir.r_o.p_y + wsp->iw_vir.r_s.s_y - (y2 + 1) * yc1;

	/*
	 * Compute the colour used for inverting.
	 */
	if (wsp->iw_flags & W_IEXBF) {
		invcol = (*Gv_trcol)(wsp->iw_cbcol ^ wsp->iw_cfcol);
	}
	else {
		invcol = wsp->iw_invmsk;
	}

	/*
	 * For each window part: set up the clipping area to the window part
	 * and then draw the computed rectangle (box).
	 */
	wrp = Gv_wpp[wsp->iw_wn];
	n = Gv_rcnt[wsp->iw_wn];
	cmdreg = GCADDR();
	while (--n >= 0) {
		if (wrp->wp_flg & B_NOTEMPTY) {
			ACCWEMPTY();
			AWTCMD(Wpr(RN_ADR0), cmdreg);
			AWTCMD(wrp->wp_nb.r_o.p_x, cmdreg);
			AWTCMD(Wpr(RN_ADR1), cmdreg);
			AWTCMD(wrp->wp_nb.r_o.p_y, cmdreg);
			AWTCMD(Wpr(RN_ADR2), cmdreg);
			AWTCMD(wrp->wp_nb.r_c.p_x, cmdreg);
			AWTCMD(Wpr(RN_ADR3), cmdreg);
			AWTCMD(wrp->wp_nb.r_c.p_y, cmdreg);
			ACCWEMPTY();
			AWTCMD(Wpr(RN_CL0), cmdreg);
			AWTCMD(invcol, cmdreg);
			AWTCMD(Wpr(RN_CL1), cmdreg);
			AWTCMD(invcol, cmdreg);
			FACWEMPTY();
			AWTCMD(Amove(), cmdreg);
			AWTCMD(x1, cmdreg);
			AWTCMD(y1, cmdreg);
			AWTCMD(Arct(AR_DCON, COL_01, OPM_EOR), cmdreg);
			AWTCMD(x2, cmdreg);
			AWTCMD(y2, cmdreg);
		}
		wrp++;
	}

	return;
}	/* end of cpcontr() */



/*
 * Remove the mouse pointer and update the mouse position. Note that the mouse
 * pointer is not restored.
 */

static void
updmpos(x, y)
Register pix_d	x;	/* x coordinate of new mouse position */
Register pix_d	y;	/* y coordinate of new mouse position */
{
	Register	pix_d	 left;	/* left side of icon */
	Register	pix_d	 low;	/* lower side of icon */
	Register	pix_d	 right;	/* right side of icon */
	Register	pix_d	 up;	/* upper side of icon */
	Register	int	 wn;	/* window number */
	Register	iwindow	 *wsp;	/* pointer to window status */
	Register	iicon	 *iconp;/* pointer to icons */
	Register struct	pntstruc *pdp;	/* pointer to mouse status */

	pdp = &Gv_mpnt;

	/*
	 * Limit the new mouse position to the screen.
	 */
	if (x > Gv_hw.fg_scm1.s_x) {
		x = Gv_hw.fg_scm1.s_x;
	}
	else if (x < 0) {
		x = 0;
	}
	if (y > Gv_hw.fg_scm1.s_y) {
		y = Gv_hw.fg_scm1.s_y;
	}
	else if (y < 0) {
		y = 0;
	}

	/*
	 * Check if we have moved into an area with the I_ENTER flag set or
	 * moved out of an area with the I_LEAVE flag set.
	 */
	if (pdp->pd_acnt > 0) {
		iconp = (iicon *)m_fall(MR_ICON);
		while (iconp != NULL) {
			if (iconp->ii_flags & (I_ENTER | I_LEAVE)) {
				wsp = (iwindow *)m_find(MR_WINDOW, iconp->ii_wn);
				left = wsp->iw_vir.r_o.p_x + iconp->ii_area.r_o.p_x;
				low = wsp->iw_vir.r_o.p_y + iconp->ii_area.r_o.p_y;
				right = left + iconp->ii_area.r_s.s_x;
				up = low + iconp->ii_area.r_s.s_y;
				if (((iconp->ii_flags & I_ENTER) &&
				     (x >= left && x < right && y >= low && y < up) &&
				     (pdp->pd_mpos.p_x < left || pdp->pd_mpos.p_x >= right ||
				      pdp->pd_mpos.p_y < low || pdp->pd_mpos.p_y >= up)) ||
				    ((iconp->ii_flags & I_LEAVE) &&
				     (x < left || x >= right || y < low || y >= up) &&
				     (pdp->pd_mpos.p_x >= left && pdp->pd_mpos.p_x < right &&
				      pdp->pd_mpos.p_y >= low && pdp->pd_mpos.p_y < up))) {

					/*
					 * We have moved in or out of an
					 * marked area, mark the icon so we
					 * can send it later.
					 */
					iconp->ii_flags |= II_PSND;
					pdp->pd_flags |= PD_ICSND;
				}
			}
			iconp = (iicon *)m_fanext((char *)iconp);	/* next icon */
		}
	}

	/*
	 * Update the mouse position.
	 */
	pdp->pd_mpos.p_x = x;
	pdp->pd_mpos.p_y = y;

	/*
	 * Check if we shall restore an inverted icon and/or we shall invert
	 * a new icon.
	 */
	if ((wsp = v_pwinno()) == NULL) {
		wn = MAXWINS;
	}
	else {
		wn = wsp->iw_wn;
	}
	left = NO;
	if (wsp == NULL || x < wsp->iw_anb.r_o.p_x || x > wsp->iw_anb.r_c.p_x ||
	    y < wsp->iw_anb.r_o.p_y || y > wsp->iw_anb.r_c.p_y) {
		left = YES;
	}

	/*
	 * Remove mouse pointer.
	 */
	v_mpoff();

	if (pdp->pd_icnt > 0) {
		(struct invstruc *)iconp = &Gv_inv;
		if (((struct invstruc *)iconp)->inv_flg != OFF &&
		    (left != NO || (((struct invstruc *)iconp)->inv_wn != wn ||
		    x < ((struct invstruc *)iconp)->inv_area.r_o.p_x ||
		    x > ((struct invstruc *)iconp)->inv_area.r_c.p_x ||
		    y < ((struct invstruc *)iconp)->inv_area.r_o.p_y ||
		    y > ((struct invstruc *)iconp)->inv_area.r_c.p_y))) {
			v_invoff();	/* restore inverted icon */
		}
		if (wsp != NULL && ((struct invstruc *)iconp)->inv_flg == OFF) {
			v_invon(wsp);	/* check if a new icon shall be inverted */
		}
	}

	/*
	 * Determine which mouse pointer to use.
	 */
	if (left != NO) {
		pdp->pd_wn = MAXWINS;
	}
	else {
		pdp->pd_wn = wn;
	}

	/*
	 * Clear flag indicating that it has been computed which windows are
	 * overlapped by the mouse pointer.
	 */
	pdp->pd_flags &= ~PD_OLAP;

	return;
}	/* end of updmpos() */



/*
 * There are icons waiting to be sent. Do it.
 */

static void
iconsnd()
{
	Register iicon	*iconp;		/* pointer to icons */

	Gv_mpnt.pd_flags &= ~PD_ICSND;
	iconp = (iicon *)m_fall(MR_ICON);
	while (iconp != NULL) {
		if (iconp->ii_flags & II_PSND) {
			iconp->ii_flags &= ~II_PSND;
			v_sndicon(iconp);
		}
		iconp = (iicon *)m_fanext((char *)iconp);
	}

	return;
}	/* end of iconsnd() */
