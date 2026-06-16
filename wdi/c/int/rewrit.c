/* rewrit.c */

/* 1985-10-02, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Rewrite the rectangle pointed to by 'wrp' in the window whose status is
 * pointed to by 'wsp'.
 */

#include	<wdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_rewrit(wsp, wrp)
Register iwindow *wsp;		/* pointer to window status */
Register winpart *wrp;		/* pointer to rectangle */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	sleft;		/* left coordinate in bitmap save area */
	int	 		sright;		/* right coordinate in bitmap save area */
	Register	  int	sdown;		/* lower coordinate in bitmap save area */
	int	 		sup;		/* upper coordinate in bitmap save area */
	int	 		asleft;		/* word aligned 'sleft' */
	int	 		asright;	/* word aligned 'sright' */
	int	 		tmpdleft;	/* current left side of destination area */
	int	 		tmpddown;	/* current lower side of destination area */
	Register	  int	tmpsleft;	/* current left side in bitmap save area */
	Register	  int	tmpsright;	/* current right side in bitmap save area */
	Register	  int	tmpsup;		/* current upper side in bitmap save area */
	Register	  int	loffs;		/* offset from left side when graphic copy */
	int	 		roffs;		/* offset from right side when graphic copy */
	int			tmp;		/* temporary */

	if (wrp->wp_flg & B_NOTEMPTY) {

		if (Gv_bmu.bm_wn == wsp->iw_wn) {

			/*
			 * Copy possible contents of the work area to the
			 * bitmap save area.
			 */
			v_bmuwa();
		}

		/*
		 * The rectangle is not empty.
		 * Compute the sides of the source area (the bitmap save area).
		 */
		sleft = wrp->wp_nb.r_o.p_x - wsp->iw_vir.r_o.p_x;
		sright = wrp->wp_nb.r_c.p_x - wsp->iw_vir.r_o.p_x;
		sdown = wrp->wp_nb.r_o.p_y - wsp->iw_vir.r_o.p_y;
		sup = wrp->wp_nb.r_c.p_y - wsp->iw_vir.r_o.p_y;

		/*
		 * Compute word aligned left and right source coordinates.
		 */
		asleft = WHOLEWORD(sleft);
		asright = WHOLEWORD(sright) + Gv_hw.fg_ppw - 1;

		if (asleft == sleft && asright == sright &&
		    WHOLEWORD(wsp->iw_vir.r_o.p_x) == wsp->iw_vir.r_o.p_x) {

			/*
			 * We can copy directly from the CPU memory into the
			 * window on the screen.
			 */
			v_cputoframe(wsp, sleft, sright, sdown, sup, wrp->wp_nb.r_o.p_x, wrp->wp_nb.r_o.p_y);
		}
		else {

			/*
			 * We have to copy to the work area and from there
			 * copy it out in the window.
			 */
			v_bmuwa();	/* save possible contents in work area */
			cmdreg = GCADDR();
			tmpddown = wrp->wp_nb.r_o.p_y;
			do {
				tmpdleft = wrp->wp_nb.r_o.p_x;
				tmpsleft = asleft;
				tmpsup = sdown + Gv_hw.fg_wrkm1.s_y;
				if (tmpsup > sup) {
					tmpsup = sup;
				}
				roffs = 0;
				if ((loffs = sleft - asleft) != 0) {
					roffs = Gv_hw.fg_ppw - loffs;
				}

				do {
					tmpsright = tmpsleft + Gv_hw.fg_wrkm1.s_x;
					if (tmpsright >= asright) {
						tmpsright = asright;
						roffs = asright - sright;
					}

					/*
					 * Copy from the CPU memory to the work
					 * area.
					 */
					v_cputoframe(wsp, tmpsleft, tmpsright, sdown, tmpsup,
						     Gv_hw.fg_usr.cf_wrk.r_o.p_x,
						     Gv_hw.fg_usr.cf_wrk.r_o.p_y);

					/*
					 * Now move it out in the window using
					 * graphic copy.
					 */
					ACCWEMPTY();
					AWTCMD(Amove(), cmdreg);
					AWTCMD(tmpdleft, cmdreg);
					AWTCMD(tmpddown, cmdreg);
					AWTCMD(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
					AWTCMD(Gv_hw.fg_usr.cf_wrk.r_o.p_x + loffs, cmdreg);
					AWTCMD(Gv_hw.fg_usr.cf_wrk.r_o.p_y, cmdreg);
					tmp = loffs + roffs;
					AWTCMD(tmpsright - tmpsleft - tmp, cmdreg);
					AWTCMD(tmpsup - sdown, cmdreg);

					/*
					 * Next column.
					 */
					tmp = Gv_hw.fg_usr.cf_wrk.r_s.s_x - tmp;
					tmpdleft += tmp;
					tmpsleft += tmp;
				} while (tmpsleft <= asright);

				/*
				 * Next row.
				 */
				tmpddown += Gv_hw.fg_usr.cf_wrk.r_s.s_y;
				sdown += Gv_hw.fg_usr.cf_wrk.r_s.s_y;
			} while (sdown <= sup);

			/*
			 * Mark the work area to not hold the bitmap for any
			 * window.
			 */
			Gv_bmu.bm_wn = NOTSETUP;
		}
	}

	return;
}	/* end of v_rewrit() */
