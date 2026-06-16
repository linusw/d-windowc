/* ftocalgn.c */

/* 1985-09-27, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Copy a possible not word aligned area from a window to the bitmap save area
 * for a window. This is done by (in chunks) copying the contents of the
 * window to the work area and from the work area copy the bitmap to the CPU
 * memory.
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
v_ftocalgn(wsp, dleft, dright, ddown, dup, sleft, sdown)
iwindow		*wsp;		/* pointer to internal window status */
int		dleft;		/* left coordinate in save area */
Register int	dright;		/* right coordinate in save area */
Register int	ddown;		/* lower coordinate in save area */
int		dup;		/* upper coordinate in save area */
int		sleft;		/* left (absolute) coordinate in frame buffer */
int		sdown;		/* lower (absolute) coordinate in frame buffer */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	tmpdleft;	/* left side of one part (destination) */
	Register	  int	tmpdup;		/* upper side of one part (destination) */
	Register	  int	tmpdright;	/* right side of one part (destination) */
	Register	  int	tmpsleft;	/* left side of one part (source) */

	if (WHOLEWORD(wsp->iw_vir.r_o.p_x) == wsp->iw_vir.r_o.p_x) {

		/*
		 * The words are already aligned.
		 */
		v_frametocpu(wsp, dleft, dright, ddown, dup, sleft, sdown);
	}
	else {

		/*
		 * The words are not aligned.
		 */
		v_bmuwa();	/* update possible contents of work area */
		cmdreg = GCADDR();
		do {
			tmpsleft = sleft;
			tmpdleft = dleft;
			tmpdup = ddown + Gv_hw.fg_wrkm1.s_y;
			if (tmpdup > dup) {
				tmpdup = dup;
			}

			do {
				tmpdright = tmpdleft + Gv_hw.fg_wrkm1.s_x;
				if (tmpdright > dright) {
					tmpdright = dright;
				}

				/*
				 * Move the part to the work area.
				 */
				ACCWEMPTY();
				AWTCMD(Amove(), cmdreg);
				AWTCMD(Gv_hw.fg_usr.cf_wrk.r_o.p_x, cmdreg);
				AWTCMD(Gv_hw.fg_usr.cf_wrk.r_o.p_y, cmdreg);
				AWTCMD(Agcpy(SSM_ROW, DSD_RU, AR_NCK, OPM_RPL), cmdreg);
				AWTCMD(tmpsleft, cmdreg);
				AWTCMD(sdown, cmdreg);
				AWTCMD(tmpdright - tmpdleft, cmdreg);
				AWTCMD(tmpdup - ddown, cmdreg);

				/*
				 * Copy from the work area to the CPU memory.
				 */
				v_frametocpu(wsp, tmpdleft, tmpdright, ddown, tmpdup,
					Gv_hw.fg_usr.cf_wrk.r_o.p_x, Gv_hw.fg_usr.cf_wrk.r_o.p_y);

				/*
				 * Next column.
				 */
				tmpdleft += Gv_hw.fg_usr.cf_wrk.r_s.s_x;
				tmpsleft += Gv_hw.fg_usr.cf_wrk.r_s.s_x;
			} while (tmpdleft <= dright);

			/*
			 * Next row.
			 */
			ddown += Gv_hw.fg_usr.cf_wrk.r_s.s_y;
			sdown += Gv_hw.fg_usr.cf_wrk.r_s.s_y;
		} while (ddown <= dup);

		/*
		 * Mark the work area to not holding the bitmap from any
		 * window.
		 */
		Gv_bmu.bm_wn = NOTSETUP;
	}

	return;
}	/* end of v_ftocalgn() */
