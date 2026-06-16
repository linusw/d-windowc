/* clrbgr.c */

/* 1985-09-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Fill (clear) one rectangle of the background with the background pattern.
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
v_clrbgr(wrp)
Register winpart *wrp;
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register	  int	left;		/* left side of big part */
	Register	  int	right;		/* right side of big part */
	Register	  int	up;		/* upper side of big part */
	Register	  long	daddr;		/* destination address */
	Register	  long	saddr;		/* source address */

	cmdreg = GCADDR();

	/*
	 * Set up the background and foreground colours.
	 */
	ACCWEMPTY();
	AWTCMD(Wpr(RN_CL0), cmdreg);
	AWTCMD(Gv_bgd.bd_bcol, cmdreg);
	AWTCMD(Wpr(RN_CL1), cmdreg);
	AWTCMD(Gv_bgd.bd_fcol, cmdreg);

	/*
	 * Set up the pattern RAM control registers.
	 */
	AWTCMD(Wpr(RN_PRC1), cmdreg);
	AWTCMD(Ptncoord(0, 0), cmdreg);
	AWTCMD(Wpr(RN_PRC2), cmdreg);
	AWTCMD(Ptncoord(PRAMWIDTH - 1, PRAMHEIGHT - 1), cmdreg);

	/*
	 * Set up the pattern RAM.
	 */
	v_wptnram(0, PRAMHEIGHT, &Gv_bgd.bd_ptn[0]);

	/*
	 * Fill the background using the background pattern.
	 * In order to improve the speed the CPY command of the ACRTC is used
	 * for as big an area as possible.
	 */
	left = WHOLEWORD(wrp->wp_b.r_o.p_x + Gv_hw.fg_ppw - 1) - 1;
	if (left > wrp->wp_b.r_c.p_x) {
		left = wrp->wp_b.r_c.p_x;
	}

	if (left >= wrp->wp_b.r_o.p_x) {

		/*
		 * Fill the left side with the AFRCT command so the left side
		 * of the remaining part is on a word boundary.
		 */
		ACCWEMPTY();
		AWTCMD(Wpr(RN_PRC0), cmdreg);	/* current pattern pointer */
		AWTCMD(Ptncoord(wrp->wp_b.r_o.p_x & 0x0f, wrp->wp_b.r_o.p_y & 0x0f), cmdreg);
		AWTCMD(Amove(), cmdreg);
		AWTCMD(wrp->wp_b.r_o.p_x, cmdreg);
		AWTCMD(wrp->wp_b.r_o.p_y, cmdreg);
		AWTCMD(Afrct(AR_NCK, COL_01, OPM_RPL), cmdreg);
		AWTCMD(left, cmdreg);
		AWTCMD(wrp->wp_b.r_c.p_y, cmdreg);
	}

	if (++left <= wrp->wp_b.r_c.p_x) {

		/*
		 * Fill the right side with the AFRCT command so the right side
		 * of the remaining part is on a word boundary.
		 */
		right = WHOLEWORD(wrp->wp_b.r_c.p_x + 1);
		if (right <= wrp->wp_b.r_c.p_x) {
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);
			AWTCMD(Ptncoord(right & 0x0f, wrp->wp_b.r_o.p_y & 0x0f), cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(right, cmdreg);
			AWTCMD(wrp->wp_b.r_o.p_y, cmdreg);
			AWTCMD(Afrct(AR_NCK, COL_01, OPM_RPL), cmdreg);
			AWTCMD(wrp->wp_b.r_c.p_x, cmdreg);
			AWTCMD(wrp->wp_b.r_c.p_y, cmdreg);
		}

		if (left <= --right) {

			/*
			 * Fill the lower side so we have anything to copy
			 * from.
			 */
			up = (wrp->wp_b.r_c.p_y - (16 - 1)) & ~0x0f;
			if (up < wrp->wp_b.r_o.p_y) {
				up = wrp->wp_b.r_o.p_y;
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);
			AWTCMD(Ptncoord(left & 0x0f, up & 0x0f), cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(left, cmdreg);
			AWTCMD(up, cmdreg);
			AWTCMD(Afrct(AR_NCK, COL_01, OPM_RPL), cmdreg);
			AWTCMD(right, cmdreg);
			AWTCMD(wrp->wp_b.r_c.p_y, cmdreg);

			if (--up >= wrp->wp_b.r_o.p_y) {

				/*
				 * Use the CPY command to fill the big part.
				 */
				daddr = Gv_hw.fg_usr.cf_corg + left / Gv_hw.fg_ppw;
				saddr = (Gv_hw.fg_usr.cf_rorg - (up + 16)) *
					Gv_hw.fg_usr.cf_mwidth + daddr;
				daddr += (Gv_hw.fg_usr.cf_rorg - up) * Gv_hw.fg_usr.cf_mwidth;
				ACCWEMPTY();
				AWTCMD(Wpr(RN_RWP0), cmdreg);
				AWTCMD((daddr >> 12) | DN_BS, cmdreg);
				AWTCMD(Wpr(RN_RWP1), cmdreg);
				AWTCMD(daddr << 4, cmdreg);
				ACCWEMPTY();
				AWTCMD(Cpy(SSM_ROW, DSD_RD), cmdreg);
				AWTCMD(saddr >> 12, cmdreg);
				AWTCMD(saddr << 4, cmdreg);
				AWTCMD((right + 1 - left) / Gv_hw.fg_ppw - 1, cmdreg);
				AWTCMD(wrp->wp_b.r_o.p_y - up, cmdreg);
			}
		}
	}

	return;
}	/* end of v_clrbgr() */
