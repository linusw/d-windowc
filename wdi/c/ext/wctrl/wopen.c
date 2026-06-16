/* wopen.c */

/* 1985-09-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function opens a window on the top level or on the lowest level if it
 * is a special window.
 * On entry the pointer argument must point to a structure containing the
 * data for the window.
 * The window number or an error code is returned.
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_wopen(winp)
Register window	*winp;		/* pointer to window data */
{
	Register iwindow *wsp;		/* pointer to internal window status */
	Register iwindow *wsp2;		/* various uses */
	Register int	 wn;		/* window number */
	Register int	 i;		/* loop index */
	Register int	 tmp;		/* temporary and loop index */
	Register int	 xt;		/* temporary */
	Register int	 yt;		/* temporary */
	Register int	 lev;		/* level of new window */
	int		 wnt;		/* temporary window number */
	Register winpart *rgp;		/* pointer to rectangle group */
	word		 *wp;		/* used to init pattern for window */
	int		 (*ntopact)();	/* moved from top report function */
	srect		 virt;		/* position and size of virtual screen */
	srect		 wind;		/* position and size of window */
	char		 ovrlp[MAXWINS];/* temporary save of window overlapped flags */

	/*
	 * Try to find a free window number.
	 */
	if ((wn = v_nxtwn()) < 0) {
		return(wn);		/* no window entry left */
	}

	/*
	 * Check that all the given parameters are legal.
	 */
	if (winp->w_border < 0 || winp->w_border >= MAXBORDER || winp->w_symbl < 0 ||
	    (winp->w_flags & (W_LOCK | W_SPEC)) == (W_LOCK | W_SPEC) ||
	    (winp->w_flags & (W_SBMAP | W_STEXT)) == (W_SBMAP | W_STEXT)) {
		return(V_ILPARA);	/* illegal parameter(s) */
	}
	if (((symbgen *)wsp2 = (symbgen *)m_find(MR_SGEN, winp->w_symbl)) == NULL) {
		return(V_NOSYMB);	/* symbol generator not defined */
	}

	/*
	 * A special window shall be put on the lowest level.
	 * Note that the following code can add a window on any allowed
	 * level, but only adding windows on the top and at the bottom levels
	 * are used at the moment.
	 */
	lev = 0;
	if (winp->w_flags & W_SPEC) {
		lev = Gv_nwin;
	}

	/*
	 * If the size of the window is given in units of symbol boxes,
	 * convert to pixel sizes.
	 */
	virt = winp->w_virt;
	wind = winp->w_wind;
	if (winp->w_flags & W_TXTSZ) {
		virt.r_s.s_x *= ((symbgen *)wsp2)->sg_fbs.s_x;
		virt.r_s.s_y *= ((symbgen *)wsp2)->sg_fbs.s_y;
		wind.r_o.p_x *= ((symbgen *)wsp2)->sg_fbs.s_x;
		wind.r_o.p_y = virt.r_s.s_y - (wind.r_o.p_y + wind.r_s.s_y) * ((symbgen *)wsp2)->sg_fbs.s_y;
		wind.r_s.s_x *= ((symbgen *)wsp2)->sg_fbs.s_x;
		wind.r_s.s_y *= ((symbgen *)wsp2)->sg_fbs.s_y;
	}

	/*
	 * Check if the window will fit on the screen.
	 */
	(struct borddst *)rgp = &Gv_bordat[winp->w_border];	/* point to border data */
	if ((tmp = v_cksize(&virt, &wind, (struct borddst *)rgp)) != 0) {
		return(tmp);	/* the window does not fit */
	}
	if (wind.r_s.s_x <= 0 || wind.r_s.s_y <= 0 || wind.r_o.p_x < 0 ||
	    wind.r_o.p_y < 0 || virt.r_s.s_x > MAXWINSIZE || virt.r_s.s_y > MAXWINSIZE) {
		return(V_ILPARA);	/* cannot make window fit */
	}
	if ((winp->w_flags & W_ALLSCR) && (virt.r_s.s_x != wind.r_s.s_x || virt.r_s.s_y != wind.r_s.s_y)) {
		return(V_ALLSCR);	/* whole virtual screen must be visible */
	}

	/*
	 * Allocate memory for the internal window structure.
	 */
	if ((wsp = (iwindow *)m_alloc((long)sizeof(iwindow), MR_WINDOW, wn)) == NULL) {
		return(V_NOMEM);
	}

	/*
	 * Fill the internal window status structure.
	 */
	wsp->iw_vir.r_s = virt.r_s;
	wsp->iw_boxes = winp->w_boxes;
	wsp->iw_brdflg = ((struct borddst *)rgp)->bd_flags;	/* get border flags */
	v_cpst(wsp, &virt, &wind, (struct borddst *)rgp);
	wsp->iw_border = winp->w_border;
	wsp->iw_symb = winp->w_symbl;
	wsp->iw_scsiz.s_x = ((symbgen *)wsp2)->sg_fbs.s_x - 1;
	wsp->iw_scsiz.s_y = ((symbgen *)wsp2)->sg_fbs.s_y - 1;
	wsp->iw_fincr.s_x = ((symbgen *)wsp2)->sg_fbs.s_x;
	wsp->iw_fincr.s_y = 0;
	wsp->iw_scur.p_x = 0;
	wsp->iw_scur.p_y = wsp->iw_vir.r_s.s_y - ((symbgen *)wsp2)->sg_fbs.s_y;
	wsp->iw_bcol = (*Gv_trcol)(winp->w_bcolr);
	wsp->iw_fcol = (*Gv_trcol)(winp->w_fcolr);
	wsp->iw_msbcol = wsp->iw_mcbcol = wsp->iw_sbcol = wsp->iw_cbcol = (*Gv_trcol)(winp->w_cbcolr);
	wsp->iw_msfcol = wsp->iw_mcfcol = wsp->iw_sfcol = wsp->iw_cfcol = (*Gv_trcol)(winp->w_cfcolr);
	wsp->iw_invmsk = (*Gv_trcol)(winp->w_invmsk);
	wsp->iw_bmask = ~0;
	wsp->iw_ibmask = (*Gv_trcol)(0);
	wsp->iw_flags = winp->w_flags;
	wsp->iw_flags &= ~W_OVRLP;
	wsp->iw_hdrlen = 0;
	wsp->iw_icid = 0;
	wsp->iw_closact = NULL;
	wsp->iw_chngact = NULL;
	wsp->iw_topact = NULL;
	wsp->iw_ntopact = NULL;
	wsp->iw_wn = wn;

	/*
	 * Set up defaults for graphics.
	 */
	wsp->iw_ccmp = wsp->iw_cbcol;
	wsp->iw_clar.r_o.p_x = 0;
	wsp->iw_clar.r_o.p_y = 0;
	wsp->iw_clar.r_c.p_x = wsp->iw_vir.r_s.s_x - 1;
	wsp->iw_clar.r_c.p_y = wsp->iw_vir.r_s.s_y - 1;
	wsp->iw_opm = OPM_RPL;
	wsp->iw_opclr = OPM_RPL | COL_01;
	wsp->iw_andclr = OPM_AND | COL_01;
	wsp->iw_psp.p_x = 0;
	wsp->iw_psp.p_y = 0;
	wsp->iw_pep.p_x = PRAMWIDTH - 1;
	wsp->iw_pep.p_y = PRAMHEIGHT - 1;
	wsp->iw_cpp.p_x = 0;
	wsp->iw_cpp.p_y = 0;
	wsp->iw_prc0 = Ptncoord(0, 0);
	wsp->iw_prc1 = Ptncoord(0, 0);
	wsp->iw_prc2 = Ptncoord(PRAMWIDTH - 1, PRAMHEIGHT - 1);
	wsp->iw_sdptn = SD_RU;
	wsp->iw_uxinc = 0;
	wsp->iw_uyinc = PRAMHEIGHT;
	wsp->iw_lxinc = PRAMWIDTH;
	wsp->iw_lyinc = 0;
	wsp->iw_lsso = 0;
	wsp->iw_rsso = wsp->iw_scsiz.s_x;
	wsp->iw_dsso = 0;
	wsp->iw_usso = wsp->iw_scsiz.s_y;
	wsp->iw_ulin.s_x = wsp->iw_scsiz.s_x + 1;
	wsp->iw_ulin.s_y = 0;
	i = 16;
	wp = &wsp->iw_pattrn[0];
	do {
		*wp++ = ~0;
	} while (--i > 0);

	/*
	 * Check that an old window or the new one with the W_NOVER flag set
	 * will not be overlapped.
	 */
	yt = 0;		/* new window overlapped flag */
	if (Gv_nwin > 0) {

		/*
		 * First check if the new window will be overlapped.
		 */
		for (i = 0 ; i < lev ; i++) {
			yt += v_ovrlp(&wsp->iw_anb, &((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]))->iw_ab);
		}
		if (yt != 0 && (wsp->iw_flags & W_NOVER)) {
			goto error1;	/* new window will be overlapped */
		}

		/*
		 * Check if windows on lower levels will be overlapped.
		 */
		for ( ; i < Gv_nwin ; i++) {
			wsp2 = (iwindow *)m_find(MR_WINDOW, Gv_ltow[i]);
			if ((ovrlp[i] = v_ovrlp(&wsp->iw_ab, &wsp2->iw_anb)) != 0 &&
			    (wsp2->iw_flags & W_NOVER)) {
				goto error1;	/* old window will be overlapped */
			}
		}

		/*
		 * Check if the level 0 window is LOCKed and the new window
		 * will be added on level 0 or if the new window is locked
		 * that it will be added on level 0.
		 */
		if ((lev == 0 && (((iwindow *)m_find(MR_WINDOW, Gv_ltow[0]))->iw_flags & W_LOCK)) ||
		    (lev != 0 && (wsp->iw_flags & W_LOCK))) {
			goto error1;
		}
	}
	wsp->iw_stat = PTNSET;		/* init internal status flags */

	/*
	 * Set overlap flag for the new window.
	 */
	if (yt != 0) {
		wsp->iw_flags |= W_OVRLP;
	}

	/*
	 * Allocate memory for the area to hold the bitmap or the text
	 * contents.
	 */
	if (wsp->iw_flags & W_SBMAP) {
		if (v_balloc(wsp) != OK) {
			tmp = V_NOMEM;		/* no memory */
			goto error2;
		}
	}
	else if (wsp->iw_flags & W_STEXT) {
		if ((tmp = v_talloc(wsp)) != OK) {
			goto error2;
		}
	}

	/*
	 * Update all the overlapped flags for all the old windows.
	 */
	for (i = lev ; i < Gv_nwin ; i++) {
		if (ovrlp[i] != 0) {
			((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]))->iw_flags |= W_OVRLP;
		}
	}

	/*
	 * Move all windows on level 'lev' and lower one level down.
	 */
	for (i = MAXWINS ; i >= 0 ; i--) {
		if (Gv_wtol[i] >= lev) {
			Gv_wtol[i]++;
		}
		if (i > lev) {
			Gv_ltow[i] = Gv_ltow[i-1];
		}
	}
	Gv_wtol[wn] = lev;
	Gv_ltow[lev] = wn;

	/*
	 * Make some initializations before splitting the new window.
	 */
	Gv_rcnt[wn] = 0;
	Gv_wpp[wn] = &Gv_wp[0] + Gv_rtot;	/* point to area to store the rectangles */

	/*
	 * Now we have one more window.
	 */
	Gv_nwin++;
	if ((wsp->iw_flags & W_SPEC) == 0) {
		Gv_nnswin++;	/* one more non-special window */
	}

	/*
	 * Split the new window.
	 */
	v_wsplit(wn);

#ifdef BLINK

	/*
	 * Stop symbol cursor blink.
	 */
	v_offblnk();
#endif BLINK

	/*
	 * Remove the mouse pointer.
	 */
	v_mpoff();

	/*
	 * Remove any inverted icon.
	 */
	v_invoff();

	/*
	 * Split all the rectangles belonging to the other windows when
	 * overlayed by the new window.
	 */
	rgp = &Gv_work.wa_wpt[0];
	for (i = lev + 1 ; i <= Gv_nwin ; i++) {	/* include the background */
		wnt = Gv_ltow[i];
		v_cpyrect(wnt);		/* copy old rectangles to temp area */
		xt = yt = Gv_rcnt[wnt];
		for (tmp = 0 ; tmp < yt ; tmp++) {	/* split all rectangles in one window */
			xt = v_rsplit(wsp, rgp, rgp + tmp, rgp + xt);
		}
		tmp = v_rmcon(rgp, xt);		/* fix the rectangles */
		v_rplrect(wnt, tmp);		/* insert new rectangles in wp[] */
		if (i < Gv_nwin) {		/* not for the background */
			v_visible(wnt, Gv_wpp[wnt], tmp);
		}
	}

	/*
	 * Alter the header for the old level 0 window from inverse to normal
	 * (if the flags says so).
	 */
	ntopact = NULL;
	if (Gv_nwin > 1 && lev == 0) {
		wsp2 = (iwindow *)m_find(MR_WINDOW, Gv_ltow[1]);
		v_dsphdr(wsp2, ON);
		ntopact = wsp2->iw_ntopact;
	}

	/*
	 * Remove the symbol cursor.
	 */
	v_curoff();

	/*
	 * Make sure all the bitmap save areas for windows overlapped by the
	 * new window are up to date.
	 */
	for (i = lev + 1 ; i < Gv_nwin ; i++) {
		if (ovrlp[i-1] != 0) {
			v_bmupd1((iwindow *)m_find(MR_WINDOW, Gv_ltow[i]));
		}
	}

	/*
	 * Draw an empty window on the screen.
	 */
	v_drwbord(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y);
	v_clrwin(wsp, 0, Gv_hw.fg_scm1.s_x, 0, Gv_hw.fg_scm1.s_y, ~0);

	/*
	 * Turn on the symbol cursor again.
	 */
	v_curon();

	/*
	 * Restore possible inverted icon.
	 */
	v_iconchk();

	/*
	 * Set the layout of the mouse pointer for this window equal to the
	 * layout of the global mouse pointer.
	 */
	v_cpmem((char *)(&Gv_mpd), (char *)(&wsp->iw_mpd), sizeof(imouse));

	/*
	 * Restore the mouse pointer.
	 */
	v_chkmpon();
#ifdef BLINK

	/*
	 * Enable text cursor blink again.
	 */
	v_onblnk();
#endif BLINK

	/*
	 * Clear flag indicating that which windows that are overlapped by the
	 * mouse pointer has been computed.
	 */
	Gv_mpnt.pd_flags &= ~PD_OLAP;

	/*
	 * Mark window number as used.
	 */
	Gv_wn[wn] = USED;

	/*
	 * Report level change.
	 */
	if (ntopact != NULL) {
		(*ntopact)(Gv_ltow[1]);
	}

	return(wn);

error1:
	tmp = V_LORO;
error2:
	/*
	 * Free the space allocated for the internal window status.
	 */
	m_free(MR_WINDOW, wn);
	return(tmp);
}	/* end of v_wopen() */
