/* getdot.c */

/*
 * This function reads the value of the specified pixel in a window. If the
 * pixel is not visible and the bitmap is not saved for the window, a zero
 * value is returned.
 */

/* 1987-11-11, Peter Andersson, Diab Data AB */

#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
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


int
v_getdot(x, y, colp)
Register int	x;		/* x coordinate of pixel to read */
Register int	y;		/* y coordinate of pixel to read */
col_t		*colp;		/* where to put the colour value of the pixel */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  winpart *wrp;		/* pointer to window parts */
	Register volatile word	  *cmdreg;	/* pointer to command register of the ACRTC */
	Register	  int	  ax;		/* word aligned x coordinate */
	Register	  int	  n;		/* counter */
	Register	  word	  val;		/* value read from frame buffer or bitmap save area */
	Register	  dword	  addr;		/* frame buffer address */

	wsp = Gv_draw.ds_wsp;
	if (x < 0 || x >= wsp->iw_vir.r_s.s_x || y < 0 || y >= wsp->iw_vir.r_s.s_y) {
		return(DRW_ERR);	/* error, outside virtual screen */
	}
	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Try to read the contents directly from the frame buffer.
	 */
	x += wsp->iw_vir.r_o.p_x;
	y += wsp->iw_vir.r_o.p_y;
	wrp = Gv_wpp[wsp->iw_wn];
	n = Gv_rcnt[wsp->iw_wn];
	while (--n >= 0) {
		if ((wrp->wp_flg & B_NOTEMPTY) &&
		    x >= wrp->wp_nb.r_o.p_x && x <= wrp->wp_nb.r_c.p_x &&
		    y >= wrp->wp_nb.r_o.p_y && y <= wrp->wp_nb.r_c.p_y) {

			/*
			 * The pixel is visible on the screen.
			 */
			ax = WHOLEWORD(x);
			addr = (Gv_hw.fg_usr.cf_rorg - y) * Gv_hw.fg_usr.cf_mwidth +
			       Gv_hw.fg_usr.cf_corg + ax / Gv_hw.fg_ppw;
			cmdreg = GCADDR();
			AWTCMD(Wpr(RN_RWP0), cmdreg);
			AWTCMD((addr >> 12) | DN_BS, cmdreg);
			AWTCMD(Wpr(RN_RWP1), cmdreg);
			AWTCMD(addr << 4, cmdreg);
			WAITENDCMD();		/* wait until all commands has terminated */
			ACCREMPTY(val);		/* make sure the read FIFO is empty */
			AWTCMD(Rd(), cmdreg);
			ACCRREADY();		/* wait until something to read */
			val = RDFIFO();
			break;
		}
		wrp++;
	}
	if (n < 0) {

		/*
		 * The pixel was not visible on the screen.
		 */
		if ((wsp->iw_flags & W_SBMAP) == 0) {
			val = 0;
		}
		else {
			v_bmupd1(wsp);		/* update the bitmap save area */
			x -= wsp->iw_vir.r_o.p_x;
			y -= wsp->iw_vir.r_o.p_y;
			ax = WHOLEWORD(x);
			val = *((word *)m_find(MR_BITMAP, wsp->iw_wn) +
				(wsp->iw_vir.r_s.s_y - 1 - y) * wsp->iw_wordw + ax / Gv_hw.fg_ppw);
		}
	}

	/*
	 * Extract the pixel which was requested.
	 */
	n = 16 / Gv_hw.fg_ppw;
	val >>= n * (x - ax);
	val &= Gv_hw.fg_usr.cf_colrs - 1;
	*colp = val;

	return(DRW_OK);
}	/* end of v_getdot() */
