/* vt100_2.c */

/*
 * This file contains various function to support the VT100 emulating part
 * of the window handler.
 */

/* 1986-02-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	vtudk()
 *	vtsavudk()
 *	vtpxwrt()
 *	vtcmod()
 *	vtcmend()
 *	vtnwfont()
 *	vtsufont()
 *	vtsetcur()
 *	vtnscrll()
 *	vtrscrll()
 *	vtescr()
 *	vtelin()
 *	vtreset()
 *	vtsymcol()
 *	initpatt()
 *	vtmkpatt()
 *	vtfixmod()
 *	vtsndrep()
 *	vtitrm()
 *	vtkbrd()
 *	putkeys()
 *	vtpdraw()
 *	vtedraw()
 *	vtmrep()
 *	vtclose()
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
#include	"../h/keyboard.h"
#include	"../h/vg100defs.h"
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
 * This function is called when we are decoding a User Defined Keys (UDK)
 * device control string.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

unsigned char *
vtudk(tsp, str, len)
Register struct	  wtermin *tsp;	/* pointer to terminal window status */
Register unsigned char	  *str;	/* pointer to data (characters) */
Register	  int	  len;	/* length of data */
{
	Register	unsigned char	c;	/* read character */
	Register const	unsigned char	*kp;	/* used to check if valid key */
	Register	unsigned char	*ksp;	/* pointer to save 1 key sequence buffer */
	static	 const	unsigned char	keys[UDKCNT+1] = {	/* valid keys */
		17, 18, 19, 20,
		21, 23, 24, 25,
		26, 28, 29, 31,
		32, 33, 34, 0
	};

	/*
	 * If necessary allocate space for the temporary buffer used to hold
	 * one key sequence.
	 */
	if ((ksp = (unsigned char *)m_find(MR_UDKTMP, tsp->t_wn)) == NULL) {
		if ((ksp = (unsigned char *)m_alloc((long)(MAXUDKLEN * sizeof(unsigned char)),
		    MR_UDKTMP, tsp->t_wn)) == NULL) {
			goto abort;
		}
	}

	/*
	 * Note that we does not have to remove the 8th bit in the character
	 * because UDK is only allowed in VT200 mode.
	 */
	while (len > 0 && (c = *str) >= ' ' && c <= '~') {
		str++;
		len--;

		switch (VG.vt_udk.udk_flg) {

		case UDK_KEY:	/* we are decoding the key number */
			if (c >= '0' && c <= '9') {
				VG.vt_udk.udk_key = 10 * VG.vt_udk.udk_key + c - '0';
			}
			else if (c != '/') {
				goto abort;	/* error */
			}
			else {
				kp = &keys[0];
				while (*kp != 0) {
					if (*kp == VG.vt_udk.udk_key) {
						VG.vt_udk.udk_key = kp - &keys[0];
						break;
					}
					kp++;
				}
				if (*kp == 0) {
					goto abort;	/* illegal key number */
				}
				VG.vt_udk.udk_len = 0;
				VG.vt_udk.udk_flg = UDK_0HEX;
			}
			break;

		case UDK_0HEX:

			/*
			 * We are expecting the first hex digit in a pair or
			 * a semicolon telling us to start define a new key.
			 */
			if (c == ';') {
				if (vtsavudk(tsp) != OK) {
					goto abort;	/* failed to save */
				}
				VG.vt_udk.udk_key = 0;
				VG.vt_udk.udk_flg = UDK_KEY;
			}
			else {
				if (c >= '0' && c <= '9') {
					c -= '0';
				}
				else if (c >= 'A' && c <= 'F') {
					c -= 'A' - 10;
				}
				else if (c >= 'a' && c <= 'f') {
					c -= 'a' - 10;
				}
				else {
					goto abort;	/* error */
				}
				VG.vt_udk.udk_hex = 16 * c;
				VG.vt_udk.udk_flg = UDK_1HEX;
			}
			break;

		case UDK_1HEX:

			/*
			 * We are expecting the second digit in a hex pair.
			 */
			if (c >= '0' && c <= '9') {
				c -= '0';
			}
			else if (c >= 'A' && c <= 'F') {
				c -= 'A' - 10;
			}
			else if (c >= 'a' && c <= 'f') {
				c -= 'a' - 10;
			}
			else {
				goto abort;	/* error */
			}
			if (VG.vt_udk.udk_len < MAXUDKLEN) {
				*(ksp + VG.vt_udk.udk_len++) = VG.vt_udk.udk_hex + c;
			}
			VG.vt_udk.udk_flg = UDK_0HEX;
			break;
		}
	}

	return(str);

abort:		/* if error, abort the device control string */
	VG.vt_dcs = DCS_NO;
	VG.vt_flags |= VT_KYLOCK;	/* lock the keys */
	m_free(MR_UDKTMP, tsp->t_wn);

	return(str);
}	/* end of vtudk() */

#undef VG



/*
 * This function saves the contents of one user definable key. OK is returned
 * if we succeeded to save, otherwise error.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

int
vtsavudk(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register unsigned char	  *scp;		/* source string pointer */
	Register unsigned char	  *dcp;		/* destination string pointer */
	Register struct	  udkhead *uhp;		/* pointer to user defined keys header */
	struct		  udkhead *uhp1;	/* used to allocate new header */
	Register struct	  ilpair  *pp;		/* pointer to index, length pairs */
	struct		  ilpair  *pp1;		/* pointer to index, length pair */
	Register	  int	  tmp;		/* various uses */
	Register	  int	  diff;		/* string size difference */

	if ((uhp = (struct udkhead *)m_find(MR_UDK, tsp->t_wn)) == NULL) {
		if (VG.vt_udk.udk_len == 0) {
			return(OK);
		}

		/*
		 * Allocate a user defined keys header + buffer.
		 */
		if ((uhp = (struct udkhead *)m_alloc((long)(sizeof(struct udkhead) +
		    UDKBLK * sizeof(unsigned char)), MR_UDK, tsp->t_wn)) == NULL) {
			return(ERROR);
		}

		/*
		 * Initialize all indices and length's to zero.
		 */
		pp = &uhp->uh_pos[0];
		tmp = UDKCNT;
		do {
			pp->ilp_ind = 0;
			(pp++)->ilp_len = 0;
		} while (--tmp > 0);
		uhp->uh_use = sizeof(struct udkhead);
		uhp->uh_siz = sizeof(struct udkhead) + UDKBLK * sizeof(unsigned char);
	}

	pp = &uhp->uh_pos[VG.vt_udk.udk_key];
	diff = (VG.vt_udk.udk_len - pp->ilp_len) * sizeof(unsigned char);
	if (uhp->uh_use + diff > uhp->uh_siz) {

		/*
		 * We must allocate a bigger block to hold the key definitions.
		 */
		uhp->uh_siz += UDKBLK * sizeof(unsigned char);
		if ((uhp1 = (struct udkhead *)m_alloc((long)uhp->uh_siz, MR_UDK, tsp->t_wn)) == NULL) {
			return(ERROR);
		}
		v_cpmem((char *)uhp, (char *)uhp1, uhp->uh_use);
		m_free1((char *)uhp);
		uhp = uhp1;
	}

	if (pp->ilp_ind == 0) {
		dcp = (unsigned char *)((char *)uhp + uhp->uh_use);
	}
	else {
		dcp = (unsigned char *)((char *)uhp + pp->ilp_ind);
		if (diff != 0) {

			/*
			 * Remove the old key definition.
			 */
			scp = (unsigned char *)((char *)dcp + pp->ilp_len * sizeof(unsigned char));
			tmp = (uhp->uh_use - pp->ilp_ind) / sizeof(unsigned char) - pp->ilp_len;
			while (--tmp >= 0) {
				*dcp++ = *scp++;
			}
			pp1 = &uhp->uh_pos[0];
			tmp = UDKCNT;
			do {
				if (pp1->ilp_ind > pp->ilp_ind) {
					pp1->ilp_ind -= pp->ilp_len * sizeof(unsigned char);
				}
				pp1++;
			} while (--tmp > 0);
		}
	}
	uhp->uh_use += diff;
	if ((pp->ilp_len = VG.vt_udk.udk_len) == 0) {
		pp->ilp_ind = 0;
	}
	else {
		pp->ilp_ind = uhp->uh_use - pp->ilp_len;
		scp = (unsigned char *)m_find(MR_UDKTMP, tsp->t_wn);
		tmp = VG.vt_udk.udk_len;
		do {
			*dcp++ = *scp++;
		} while (--tmp > 0);
	}

	return(OK);
}	/* end of vtsavudk() */

#undef VG



/*
 * This function is called when we are in pixel write mode.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

unsigned char *
vtpxwrt(tsp, str, len)
Register struct	  wtermin *tsp;	/* pointer to terminal window status */
Register unsigned char	  *str;	/* pointer to pixel data (characters) */
Register	  int	  len;	/* length of pixel data */
{
	Register unsigned char	c;	/* character */
	Register unsigned char	cmask;	/* character mask */
	Register	  int	xs;	/* coord. for start of pixel block */
	Register	  col_t	*colp;	/* pointer into colour buffer */
	col_t			buf[1024];

	cmask = VT100MASK;
	if (VG.vt_tfl2 & TD2_VT200) {
		cmask = VT200MASK;
	}

	/*
	 * Make sure the graphic operation mode is correctly set up.
	 */
	if (VG.vt_chopm != VG.vt_opm) {
		v_sopmod(VG.vt_chopm);
		VG.vt_opm = VG.vt_chopm;
	}

	/*
	 * Write pixels until end of data or a non-pixel data character is
	 * encountered.
	 */
	colp = &buf[0];
	xs = VG.vt_cpv.p_x;
	while (len > 0 && (c = *str & cmask) >= ' ' && c <= '~') {
		if (c >= '`') {

			/*
			 * This is a the most significant data byte of a
			 * pixel.
			 */
			VG.vt_mspx = (c - ('`' - 1)) * ('`' - ' ');
		}
		else {

			/*
			 * Write the pixel and advance the current write
			 * pixel data pointer.
			 */
			*colp++ = G_ccmtp->cm_tbl[(unsigned int)(VG.vt_mspx+c-' ')%CMAPSZ];
			VG.vt_mspx = 0;
			if (VG.vt_cpv.p_x != VG.vt_pvp2.p_x) {
				if (colp >= &buf[1024]) {

					/*
					 * The colour buffer is full.
					 */
					v_pxwrt(xs, VG.vt_cpv.p_x, VG.vt_cpv.p_y, &buf[0]);
					colp = &buf[0];
					xs = VG.vt_cpv.p_x + VG.vt_pinc.s_x;
				}
				VG.vt_cpv.p_x += VG.vt_pinc.s_x;
			}
			else {
				v_pxwrt(xs, VG.vt_cpv.p_x, VG.vt_cpv.p_y, &buf[0]);
				colp = &buf[0];
				xs = VG.vt_cpv.p_x = VG.vt_pvp1.p_x;
				if (VG.vt_cpv.p_y != VG.vt_pvp2.p_y) {
					VG.vt_cpv.p_y += VG.vt_pinc.s_y;
				}
				else {
					VG.vt_cpv.p_y = VG.vt_pvp1.p_y;
				}
			}
		}
		str++;
		len--;
	}
	if (colp > &buf[0]) {
		v_pxwrt(xs, VG.vt_cpv.p_x - VG.vt_pinc.s_x, VG.vt_cpv.p_y, &buf[0]);
	}

	return(str);
}	/* end of vtpxwrt() */

#undef VG



/*
 * This function is called when we are in coordinate mode.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

unsigned char *
vtcmod(tsp, str, len)
Register struct	  wtermin *tsp;	/* pointer to terminal window status */
Register unsigned char	  *str;	/* pointer to coordinate data (characters) */
Register	  int	  len;	/* length of data */
{
	Register unsigned char	  c;		/* character */
	Register	  int	  x;		/* x coordinate */
	Register	  int	  y;		/* y coordinate */
	Register unsigned char	  cmask;	/* character mask */
	Register	  int	  modfix;	/* WDI modes correctly set up flag */
	Register union	  fpolydt *fpp;		/* pointer to start of filled polygon data */
	Register union	  fpolydt *fpp1;	/* pointer to filled polygon data */

	cmask = VT100MASK;
	if (VG.vt_tfl2 & TD2_VT200) {
		cmask = VT200MASK;
	}
	modfix = NO;
	fpp = NULL;

	/*
	 * Read coordinates and draw graphics until end of data or a non-
	 * coordinate data character is encountered.
	 */
	while (len > 0 && (c = *str & cmask) >= ' ' && c <= C_DEL) {
		len--;
		str++;
		if (c >= '`') {

			/*
			 * Low Y or Extra byte.
			 */
			if ((VG.vt_flags & VT_LOYR) == 0) {
				VG.vt_cmod.vt_loy = c;
				VG.vt_flags |= VT_LOYR;
			}
			else {
				VG.vt_cmod.vt_xtra = VG.vt_cmod.vt_loy;
				VG.vt_cmod.vt_loy = c;
			}
		}
		else if (c >= '@') {

			/*
			 * Low X byte.
			 */
			x = (((VG.vt_cmod.vt_hix & M5BITS) << 7) | ((c & M5BITS) << 2) |
			    (VG.vt_cmod.vt_xtra & M2BITS)) + VG.vt_gorig.p_x;
			y = (((VG.vt_cmod.vt_hiy & M5BITS) << 7) | ((VG.vt_cmod.vt_loy & M5BITS) << 2) |
			    ((VG.vt_cmod.vt_xtra & (M2BITS << 2)) >> 2)) + VG.vt_gorig.p_y;
			if (VG.vt_cmod.vt_first.p_x < 0) {
				VG.vt_cmod.vt_first.p_x = x;
				VG.vt_cmod.vt_first.p_y = y;
			}
			VG.vt_flags &= ~(VT_LOYR | VT_HIXR);

			/*
			 * Now the action depends on the type of operation.
			 */
			switch (VG.vt_cmod.vt_type) {
			case CM_DOT:		/* dots */
				if (modfix == NO) {
					vtfixmod(tsp, 0, VG.vt_cmod.vt_col, VG.vt_chopm, WD_C1, PT_SET);
					modfix = YES;
				}
				v_dot(x, y);
				break;
			case CM_LINE:		/* lines */
				if (VG.vt_cmod.vt_prev.p_x < 0) {
					VG.vt_cmod.vt_prev.p_x = x;
					VG.vt_cmod.vt_prev.p_y = y;
				}
				else {
					if (modfix == NO) {
						vtfixmod(tsp, VG.vt_cmod.vt_ptn, VG.vt_cmod.vt_col,
							 VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
						modfix = YES;
					}
					v_line(VG.vt_cmod.vt_prev.p_x, VG.vt_cmod.vt_prev.p_y, x, y);
					VG.vt_cmod.vt_prev.p_x = -1;
				}
				break;
			case CM_PLIN:		/* polyline */
			case CM_PGON:		/* polygon */
				if (VG.vt_cmod.vt_prev.p_x < 0) {
					VG.vt_cmod.vt_prev.p_x = x;
					VG.vt_cmod.vt_prev.p_y = y;
				}
				else if ((pix_d)x == VG.vt_cmod.vt_prev.p_x &&
					 (pix_d)y == VG.vt_cmod.vt_prev.p_y) {
					if (VG.vt_cmod.vt_type == CM_PGON &&
					    (VG.vt_cmod.vt_prev.p_x != VG.vt_cmod.vt_first.p_x ||
					     VG.vt_cmod.vt_prev.p_y != VG.vt_cmod.vt_first.p_y)) {

						/*
						 * Close the polygon.
						 */
						if (modfix == NO) {
							vtfixmod(tsp, VG.vt_cmod.vt_ptn, VG.vt_cmod.vt_col,
								 VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
							modfix = YES;
						}
						v_line(VG.vt_cmod.vt_prev.p_x, VG.vt_cmod.vt_prev.p_y,
						       VG.vt_cmod.vt_first.p_x, VG.vt_cmod.vt_first.p_y);
					}
					VG.vt_cmod.vt_prev.p_x = -1;
					VG.vt_cmod.vt_first.p_x = -1;
				}
				else {

					/*
					 * Draw a line from the previous point
					 * to the new one.
					 */
					if (modfix == NO) {
						vtfixmod(tsp, VG.vt_cmod.vt_ptn, VG.vt_cmod.vt_col,
							 VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
						modfix = YES;
					}
					v_line(VG.vt_cmod.vt_prev.p_x, VG.vt_cmod.vt_prev.p_y, x, y);
					VG.vt_cmod.vt_prev.p_x = x;
					VG.vt_cmod.vt_prev.p_y = y;
				}
				break;
			case CM_FILL:		/* filled rectangle */
				if (VG.vt_cmod.vt_prev.p_x < 0) {
					VG.vt_cmod.vt_prev.p_x = x;
					VG.vt_cmod.vt_prev.p_y = y;
				}
				else {
					if (modfix == NO) {
						vtfixmod(tsp, VG.vt_cmod.vt_ptn, VG.vt_cmod.vt_col,
							 VG.vt_chopm, VG.vt_chcolm, PT_WHOLE);
						modfix = YES;
					}
					if (VG.vt_tflgs & TD_PHASE) {

						/*
						 * Phased pattern mode.
						 */
						v_scpp((unsigned int)VG.vt_cmod.vt_prev.p_x % WD_XPSIZ,
						       (unsigned int)VG.vt_cmod.vt_prev.p_y % WD_YPSIZ);
					}
					v_fill(VG.vt_cmod.vt_prev.p_x, VG.vt_cmod.vt_prev.p_y, x, y);
					VG.vt_cmod.vt_prev.p_x = -1;
				}
				break;
			case CM_FPOL:		/* filled polygon */
			case CM_NFPOL:		/* filled polygon excluding border */
				if (fpp == NULL) {
					if (VG.vt_cmod.vt_psiz > 0) {
						fpp = (union fpolydt *)m_find(MR_FPOLY, tsp->t_wn);
					}
				}
				if (VG.vt_cmod.vt_pend + 2 >= VG.vt_cmod.vt_psiz) {
					if ((fpp1 = (union fpolydt *)m_alloc((long)((VG.vt_cmod.vt_psiz +
					    FPOLYBLK) * sizeof(union fpolydt)), MR_FPOLY,
					    tsp->t_wn)) == NULL) {

						/*
						 * We failed to allocate more
						 * memory. Change the type so
						 * we just will consume
						 * characters.
						 */
						VG.vt_cmod.vt_type = CM_ILGL;
						m_free(MR_FPOLY, tsp->t_wn);
						break;
					}
					if (fpp == NULL) {
						fpp1->fp_cnt = 0;
						VG.vt_cmod.vt_pend = 1;
					}
					else {
						v_cpmem((char *)fpp, (char *)fpp1,
							VG.vt_cmod.vt_psiz * sizeof(union fpolydt));
						m_free1((char *)fpp);
					}
					VG.vt_cmod.vt_psiz += FPOLYBLK;
					fpp = fpp1;
				}
				if (VG.vt_cmod.vt_prev.p_x < 0) {

					/*
					 * Start a new polygon.
					 */
					VG.vt_cmod.vt_pbeg = VG.vt_cmod.vt_pend;
					fpp->fp_cnt++;
					fpp1 = fpp + VG.vt_cmod.vt_pbeg;
					(fpp1++)->fp_cnt = 1;
					fpp1->fp_pnt.p_x = x;
					fpp1->fp_pnt.p_y = y;
					VG.vt_cmod.vt_pend += 2;
					VG.vt_cmod.vt_prev = fpp1->fp_pnt;
				}
				else if (VG.vt_cmod.vt_prev.p_x == (pix_d)x &&
					 VG.vt_cmod.vt_prev.p_y == (pix_d)y) {

					/*
					 * Terminate the current polygon.
					 */
					if (VG.vt_cmod.vt_first.p_x != VG.vt_cmod.vt_prev.p_x ||
					    VG.vt_cmod.vt_first.p_y != VG.vt_cmod.vt_prev.p_y) {

						/*
						 * Close the polygon.
						 */
						(fpp + VG.vt_cmod.vt_pbeg)->fp_cnt++;
						(fpp + VG.vt_cmod.vt_pend++)->fp_pnt = VG.vt_cmod.vt_first;
					}
					VG.vt_cmod.vt_prev.p_x = -1;
					VG.vt_cmod.vt_first.p_x = -1;
				}
				else {

					/*
					 * Add the point to the polygon.
					 */
					VG.vt_cmod.vt_prev.p_x = x;
					VG.vt_cmod.vt_prev.p_y = y;
					(fpp + VG.vt_cmod.vt_pend++)->fp_pnt =VG.vt_cmod.vt_prev;
					(fpp + VG.vt_cmod.vt_pbeg)->fp_cnt++;
				}
				break;
			}
		}
		else {
			if (VG.vt_flags & VT_LOYR) {

				/*
				 * X high byte.
				 */
				if (VG.vt_flags & VT_HIXR) {
					VG.vt_cmod.vt_hiy = VG.vt_cmod.vt_hix;
				}
				VG.vt_cmod.vt_hix = c;
				VG.vt_flags |= VT_HIXR;
			}
			else {

				/*
				 * Y high byte.
				 */
				VG.vt_cmod.vt_hiy = c;
			}
		}
	}

	return(str);
}	/* end of vtcmod() */

#undef VG



/*
 * This function is when we are in coordinate mode and have received a
 * String Terminator sequence.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtcmend(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register union	fpolydt	*fpp;	/* pointer to start of filled polygon data */
	Register	int	tmp;	/* temporary */

	switch (VG.vt_cmod.vt_type) {
	case CM_PGON:		/* polygon */
		if (VG.vt_cmod.vt_prev.p_x >= 0 &&
		    (VG.vt_cmod.vt_prev.p_x != VG.vt_cmod.vt_first.p_x ||
		     VG.vt_cmod.vt_prev.p_y != VG.vt_cmod.vt_first.p_y)) {

			/*
			 * We must close the polygon.
			 */
			vtfixmod(tsp, VG.vt_cmod.vt_ptn, VG.vt_cmod.vt_col,
				 VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
			v_line(VG.vt_cmod.vt_prev.p_x, VG.vt_cmod.vt_prev.p_y,
			       VG.vt_cmod.vt_first.p_x, VG.vt_cmod.vt_first.p_y);
		}
		break;
	case CM_FPOL:		/* filled polygon */
	case CM_NFPOL:		/* filled polygon with border excluded */
		if ((fpp = (union fpolydt *)m_find(MR_FPOLY, tsp->t_wn)) != NULL) {
			if (VG.vt_cmod.vt_prev.p_x >= 0 &&
			    (VG.vt_cmod.vt_first.p_x != VG.vt_cmod.vt_prev.p_x ||
			     VG.vt_cmod.vt_first.p_y != VG.vt_cmod.vt_prev.p_y)) {

				/*
				 * We must close the polygon. Note that the
				 * space has been allocated in such away (see
				 * vtcmod()) that there is space to add the
				 * closing point.
				 */
				(fpp + VG.vt_cmod.vt_pend)->fp_pnt = VG.vt_cmod.vt_first;
				(fpp + VG.vt_cmod.vt_pbeg)->fp_cnt++;
			}

			/*
			 * Perform the polygon fill.
			 */
			tmp = 0;
			if (VG.vt_cmod.vt_type == CM_NFPOL) {
				tmp = 1;	/* do not include the border */
			}
			vtfixmod(tsp, VG.vt_cmod.vt_ptn, VG.vt_cmod.vt_col,
				 VG.vt_chopm, VG.vt_chcolm, PT_WHOLE);
			v_polyfill(fpp, tmp);
			m_free(MR_FPOLY, tsp->t_wn);
		}
		break;
	}

	return;
}	/* end of vtcmend() */

#undef VG



/*
 * Change to a new font in a window. If the font cannot be loaded the old
 * font is retained.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtnwfont(tsp, fn)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			fn;	/* number of the font to change to */
{
	Register struct	ichrgen	*cgenp;	/* pointer to new font data */
	Register	int	x;	/* pixel position of text cursor - x */
	Register	int	y;	/* pixel position of text cursor - y */
	Register	int	tmp;	/* temporary */

	if ((tsp->t_stat & TXTSAV) || tsp->t_font.f_font == fn ||
	    ts_ldfont(tsp, fn) != OK) {

		/*
		 * It is not a text window, the font is already the current
		 * font, or we failed to load the new font.
		 */
		return;
	}

	/*
	 * Compute the coordinate of the left side of the baseline for the
	 * current text cursor position.
	 */
	cgenp = (struct ichrgen *)m_find(MR_FONT, fn);
	x = (VG.vt_tcur.p_x - 1) * tsp->t_font.f_bsiz.s_x + VG.vt_xoffs;
	y = VG.vt_tcur.p_y * tsp->t_font.f_bsiz.s_y - tsp->t_font.f_base +
	    cgenp->ic_head.cg_bas - cgenp->ic_head.cg_yfbs + VG.vt_yoffs;

	tmp = tsp->t_virt.s_x - cgenp->ic_head.cg_xfbs;
	if (x > tmp) {
		x = tmp;
	}
	if (x < 0) {
		x = 0;
	}
	tmp = tsp->t_virt.s_y - cgenp->ic_head.cg_yfbs;
	if (y > tmp) {
		y = tmp;
	}
	if (y < 0) {
		y = 0;
	}

	/*
	 * Compute new parameters.
	 */
	VG.vt_xoffs = x % cgenp->ic_head.cg_xfbs;
	VG.vt_yoffs = y % cgenp->ic_head.cg_yfbs;
	vtsufont(tsp, fn, YES);
	if ((VG.vt_tcur.p_x = (x - VG.vt_xoffs) / tsp->t_font.f_bsiz.s_x + 1) > VG.vt_rcur) {
		VG.vt_tcur.p_x = 1;
	}
	if ((VG.vt_tcur.p_y = (y - VG.vt_yoffs) / tsp->t_font.f_bsiz.s_y + 1) > VG.vt_bcur) {
		VG.vt_tcur.p_y = 1;
	}
	VG.vt_urcur = 1;
	VG.vt_brcur = VG.vt_bcur;

	/*
	 * Tell the WDI to change font.
	 */
	v_sgchange(cgenp->ic_cgn);

	return;
}	/* end of vtnwfont() */

#undef VG



/*
 * This function loads the specified font and then initializes most of the
 * parameters depending on the size of the font.
 * ERROR is returned if the specified font cannot be loaded, otherwise OK.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

int
vtsufont(tsp, fn, flag)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			fn;	/* font number */
int			flag;	/* YES if we must exit drawing mode before loading */
{
	int	rstat;		/* ts_gfont() return status */

	if (tsp->t_font.f_font != fn) {

		/*
		 * It is a new font.
		 */
		if (flag != NO) {
			vtedraw(tsp);
		}
		rstat = ts_gfont(tsp, fn);
		if (flag != NO) {
			vtpdraw(tsp);
		}
		if (rstat != OK) {
			return(ERROR);		/* cannot load the font */
		}
		if ((VG.vt_rcur = (tsp->t_virt.s_x - VG.vt_xoffs) / tsp->t_font.f_bsiz.s_x) <= 0) {
			VG.vt_rcur = 1;
		}
		if (VG.vt_rcur > MAXCOLS) {
			VG.vt_rcur = MAXCOLS;
		}
		if ((VG.vt_bcur = (tsp->t_virt.s_y - VG.vt_yoffs) / tsp->t_font.f_bsiz.s_y) <= 0) {
			VG.vt_bcur = 1;
		}
		if ((VG.vt_glmin = tsp->t_font.f_minc) < GLMIN) {
			VG.vt_glmin = GLMIN;
		}
		if ((VG.vt_glmax = tsp->t_font.f_maxc) > GLMAX) {
			VG.vt_glmax = GLMAX;
		}
		if ((VG.vt_grmin = tsp->t_font.f_minc) < GRMIN) {
			VG.vt_grmin = GRMIN;
		}
		if ((VG.vt_grmax = tsp->t_font.f_maxc) > GRMAX) {
			VG.vt_grmax = GRMAX;
		}
	}

	return(OK);
}	/* end of vtsufont() */

#undef VG



/*
 * This function makes sure the WDI is informed of the current position of the
 * text cursor.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtsetcur(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	v_mvscur((VG.vt_tcur.p_x - 1) * tsp->t_font.f_bsiz.s_x + VG.vt_xoffs,
		 tsp->t_virt.s_y - VG.vt_tcur.p_y * tsp->t_font.f_bsiz.s_y - VG.vt_yoffs);

	return;
}	/* end of vtsetcur() */

#undef VG



/*
 * Scroll the scroll region the specified number of character lines upwards
 * (normal scroll).
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtnscrll(tsp, rows)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			rows;	/* number of character rows to scroll */
{
	Register int	hbsiz;	/* height of font box */
	Register int	tmp;	/* temporary */

	tmp = tsp->t_virt.s_y - VG.vt_yoffs;
	hbsiz = tsp->t_font.f_bsiz.s_y;
	v_scroll(tmp - VG.vt_brcur * hbsiz, tmp - (VG.vt_urcur - 1) * hbsiz - 1, hbsiz * rows);

	return;
}	/* end of vtnscrll() */

#undef VG



/*
 * Scroll the scroll region the specified number of character lines downwards
 * (reverse scroll).
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtrscrll(tsp, rows)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			rows;	/* number of character rows to scroll */
{
	Register int	hbsiz;	/* height of font box */
	Register int	tmp;	/* temporary */

	tmp = tsp->t_virt.s_y - VG.vt_yoffs;
	hbsiz = tsp->t_font.f_bsiz.s_y;
	v_scroll(tmp - VG.vt_brcur * hbsiz, tmp - (VG.vt_urcur - 1) * hbsiz - 1, -(hbsiz * rows));

	return;
}	/* end of vtrscrll() */

#undef VG



/*
 * Erase the whole or a part of the virtual screen for a window.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtescr(tsp, sel)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			sel;	/* which part to erase selector */
{
	Register int	tmp;	/* temporary */
	Register int	cend;	/* upper or lower side of area to clear */

	if (sel == 0) {
		if (VG.vt_urcur == 1 && VG.vt_brcur == VG.vt_bcur) {

			/*
			 * The scrolling region is the whole virtual screen.
			 */
			v_clrall();
		}
		else {

			/*
			 * Clear the whole scrolling region.
			 */
			v_clear(0, tsp->t_virt.s_x - 1, tsp->t_virt.s_y - VG.vt_brcur *
				tsp->t_font.f_bsiz.s_y - VG.vt_yoffs,
				tsp->t_virt.s_y - (VG.vt_urcur - 1) *
				tsp->t_font.f_bsiz.s_y - 1 - VG.vt_yoffs);
		}
	}
	else {

		/*
		 * First clear the appropriate part of the current row.
		 */
		vtelin(tsp, sel);
		tmp = tsp->t_virt.s_y - VG.vt_tcur.p_y * tsp->t_font.f_bsiz.s_y - VG.vt_yoffs - 1;

		if (sel > 0) {
			if (VG.vt_tcur.p_y != VG.vt_brcur && VG.vt_tcur.p_y != VG.vt_bcur) {

				/*
				 * There is something below to clear.
				 * Clear to the end of the virtual screen.
				 */
				if (VG.vt_tcur.p_y > VG.vt_brcur || VG.vt_brcur == VG.vt_bcur) {
					cend = 0;
				}
				else {
					cend = tsp->t_virt.s_y - VG.vt_brcur *
					       tsp->t_font.f_bsiz.s_y - VG.vt_yoffs;
				}
				v_clear(0, tsp->t_virt.s_x - 1, cend, tmp);
			}
		}
		else {
			if (VG.vt_tcur.p_y != VG.vt_urcur && VG.vt_tcur.p_y != 1) {

				/*
				 * There is something above to clear.
				 * Clear from the start of the virtual screen.
				 */
				if (VG.vt_tcur.p_y < VG.vt_urcur || VG.vt_urcur == 1) {
					cend = tsp->t_virt.s_y - 1;
				}
				else {
					cend = tsp->t_virt.s_y - 1 - (VG.vt_urcur - 1) *
					       tsp->t_font.f_bsiz.s_y - VG.vt_yoffs;
				}
				v_clear(0, tsp->t_virt.s_x - 1,
					tmp + tsp->t_font.f_bsiz.s_y + 1, cend);
			}
		}
	}

	return;
}	/* end of vtescr() */

#undef VG



/*
 * Erase the whole or a part of the current character row for a window.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtelin(tsp, sel)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			sel;	/* which part to erase selector */
{
	Register int	down;	/* lower side of area to clear */
	Register int	up;	/* upper side of area to clear */

	down = tsp->t_virt.s_y - VG.vt_tcur.p_y * tsp->t_font.f_bsiz.s_y - VG.vt_yoffs;
	up = down + tsp->t_font.f_bsiz.s_y - 1;

	if (sel == 0) {

		/*
		 * Clear the whole row.
		 */
		v_clear(0, tsp->t_virt.s_x - 1, down, up);
	}
	else if (sel > 0) {

		/*
		 * Erase the the end of the row.
		 */
		v_clear((VG.vt_tcur.p_x - 1) * tsp->t_font.f_bsiz.s_x +
			VG.vt_xoffs, tsp->t_virt.s_x - 1, down, up);
	}
	else {

		/*
		 * Erase from the beginning of the row.
		 */
		v_clear(0, VG.vt_tcur.p_x * tsp->t_font.f_bsiz.s_x - 1 + VG.vt_xoffs, down, up);
	}

	return;
}	/* end of vtelin() */

#undef VG



/*
 * This function is used to reset a window to its initial state (used by
 * the RIS escape sequence).
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtreset(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	Register byte	*bp;	/* used to reset the tab stops */
	Register int	cnt;	/* counter */

	VG.vt_tcur.p_x = VG.vt_tcur.p_y = 1;
	VG.vt_gcur.p_x = VG.vt_gcur.p_y = 0;
	VG.vt_gorig.p_x = VG.vt_gorig.p_y = 0;
	VG.vt_xoffs = VG.vt_yoffs = 0;
	VG.vt_esc = VTE_NO;
	VG.vt_dcs = DCS_NO;
	VG.vt_flags = VT_MCHNG | VT_MBCHNG;
	VG.vt_tflgs = TD_WRAP;
	if (tsp->t_ttyp == T_VG100) {
		VG.vt_tfl2 = 0;
	}
	else {
		VG.vt_tfl2 = TD2_VT200;
	}
	vtsufont(tsp, VG.vt_ifont, YES);
	v_sgchange(((struct ichrgen *)m_find(MR_FONT, VG.vt_ifont))->ic_cgn);
	VG.vt_urcur = 1;
	VG.vt_brcur = VG.vt_bcur;

	/*
	 * Free everything concerning user defined keys.
	 */
	m_free(MR_UDK, tsp->t_wn);
	m_free(MR_UDKTMP, tsp->t_wn);

	/*
	 * Free everything concerning coordinate mode.
	 */
	m_free(MR_FPOLY, tsp->t_wn);

	v_scon();	/* turn on the cursor */
	v_onscbl();	/* turn on symbol cursor blink */
	v_uloff();	/* turn off underline symbol attribute */

	/*
	 * Restore to the original colours.
	 */
	v_scolrs(VG.vt_ibcol, VG.vt_ifcol);
	tsp->t_bcol = VG.vt_cbcol = VG.vt_bfcol = VG.vt_ibcol;
	tsp->t_fcol = VG.vt_cfcol = VG.vt_bbcol = VG.vt_ifcol;
	vtsymcol(tsp);

	/*
	 * Set to replace graphic operation mode.
	 */
	VG.vt_chopm = WD_ORPL;

	/*
	 * Set to replace colour mode.
	 */
	VG.vt_chcolm = WD_C01;

	/*
	 * Enable writing to all bitplanes.
	 */
	v_bplanes(~0);

	/*
	 * Reset the tab stops.
	 */
	bp = &VG.vt_tstop[0];
	cnt = TSTOPSZ;
	do {
		*bp++ = 1;
	} while (--cnt > 0);

	/*
	 * Restore the patterns to their initial values.
	 */
	initpatt(tsp);

	/*
	 * Set the clipping area to the whole virtual screen.
	 */
	v_scarea(0, 0, 0, 0);

	/*
	 * Disable hair cross cursor.
	 */
	v_hcross(0, 0, 0, 0);

	/*
	 * Make mouse pointer visible.
	 */
	v_onmp();

	/*
	 * Set the keyboard to initial state.
	 */
	kb_init(tsp);

	/*
	 * Clear the whole virtual screen.
	 */
	v_clrall();

	return;
}	/* end of vtreset() */

#undef VG



/*
 * This function sets up the symbol colours according to the graphic rendition
 * flags.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtsymcol(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register col_t	bcol;	/* symbol background colour */
	Register col_t	fcol;	/* symbol foreground colour */

	if (VG.vt_tflgs & (TD_REVERSE | TD_BLINK)) {
		if (VG.vt_tflgs & TD_BOLD) {
			bcol = VG.vt_bfcol;
			fcol = VG.vt_bbcol;
		}
		else {
			bcol = VG.vt_cfcol;
			fcol = VG.vt_cbcol;
		}
	}
	else {
		if (VG.vt_tflgs & TD_BOLD) {
			bcol = VG.vt_bbcol;
			fcol = VG.vt_bfcol;
		}
		else {
			bcol = VG.vt_cbcol;
			fcol = VG.vt_cfcol;
		}
	}

	v_symcol(bcol, fcol);

	return;
}	/* end of vtsymcol() */

#undef VG



/*
 * Set up the patterns for a window to the default (initial) values.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

static
initpatt(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register const	struct	pattern	*pp;	/* pointer to default pattern table */
	Register		word	*wp;	/* pointer to generated patterns */
	Register		int	cnt;	/* counter */
	static	 const	struct	pattern	patt[MAXPATT] = {	/* the differnt default patterns */
		{ 0xffff, 0xffff, 0, 0 },
		{ 0xaaaa, 0xffff, 1, 1 },
		{ 0xff00, 0xff00, 0, 2 },
		{ 0x0001, 0x8888, 3, 3 },
		{ 0x5050, 0xf0f0, 2, 4 },
		{ 0x5050, 0x6666, 14, 5 },
		{ 0x0001, 0xffff, 1, 6 },
		{ 0x0101, 0xffff, 4, 7 },
		{ 0x1111, 0xffff, 2, 0 },
		{ 0x6666, 0xf0f0, 2, 0 },
		{ 0x6666, 0xf0f0, 1, 7 },
		{ 0xf7f7, 0xff00, 1, 6 },
		{ 0xf7f7, 0xff00, 15, 5 },
		{ 0x7070, 0xff00, 1, 4 },
		{ 0x7070, 0xf0f0, 1, 2 },
		{ 0xff00, 0x1111, 0, 0 }
	};

	pp = &patt[0];
	wp = &VG.vt_patt[0];
	cnt = MAXPATT;
	do {
		vtmkpatt(pp->p_hmsk, pp->p_vmsk, pp->p_shft, pp->p_op, wp);
		pp++;
		wp += 16;
	} while (--cnt > 0);

	return;
}	/* end of initpatt() */

#undef VG



/*
 * This function tries to make a 16x16 pixels pattern, which approximates the
 * pattern on the ABC1600, from the ABC1600 define pattern escape sequence
 * parameters.
 */

vtmkpatt(hmask, vmask, shift, oprtn, pattp)
word		hmask;		/* horizontal mask */
Register word	vmask;		/* vertical mask */
Register int	shift;		/* shift count */
int		oprtn;		/* operation */
Register word	*pattp;		/* pointer to pattern area to fill */
{
	Register int	hshft;	/* current horizontal shift */
	Register dword	h2mask;	/* long word containing 2 horizontal masks */
	Register word	vmm;	/* vertical mask mask */
	Register int	cnt;	/* counter */

	hshft = 0;
	vmm = 1;
	h2mask = (hmask << 16) | hmask;
	pattp += 16 - 1;
	cnt = 16;
	do {
		if (vmask & vmm) {
			*pattp = h2mask >> hshft;
			hshft += shift;
		}
		else {
			switch (oprtn & 3) {

			case 0:		/* clear line (approx. with leave line as it is) */
			case 3:		/* leave line as it is */
				*pattp = 0;
				break;

			case 1:		/* set the line */
				*pattp = ~0;
				break;

			case 2:		/* use mask but complemented */
				*pattp = ~(h2mask >> hshft);
				break;
			}
			if ((oprtn & 4) == 0) {
				hshft += shift;
			}
		}
		hshft &= 0x0f;
		if ((vmm <<= 1) == 0) {
			vmm = 1;
		}
		pattp--;
	} while (--cnt > 0);

	return;
}	/* end of vtmkpatt() */



/*
 * This function makes sure that the WDI is correctly set up for the next
 * graphic operation.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtfixmod(tsp, pno, cno, opm, colm, ptyp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register	int	pno;	/* pattern number */
Register	int	cno;	/* colour number */
int			opm;	/* operation mode */
int			colm;	/* colour mode */
Register	int	ptyp;	/* pattern type */
{
	static	const	word	set = 0xffff;

	if (cno != VG.vt_curcol) {
		v_sfcolr(cno);
		VG.vt_curcol = cno;
	}
	if (opm != VG.vt_opm || colm != VG.vt_colm) {
		v_smodes(opm, colm);
		VG.vt_opm = opm;
		VG.vt_colm = colm;
	}
	if (ptyp != VG.vt_ptyp) {
		switch (ptyp) {

		case PT_WHOLE:
			v_pattern(0, WD_YPSIZ, &VG.vt_patt[WD_YPSIZ*pno]);
			v_sparea(0, 0, WD_XPSIZ - 1, WD_YPSIZ - 1);
			VG.vt_curpatt = pno;
			break;

		case PT_FIRST:
			v_pattern(0, 1, &VG.vt_patt[WD_YPSIZ*pno]);
			v_sparea(0, 0, WD_XPSIZ - 1, 0);
			VG.vt_curpatt = pno;
			break;

		case PT_SET:
			v_pattern(0, 1, &set);
			v_sparea(0, 0, WD_XPSIZ - 1, 0);
			break;
		}
		VG.vt_ptyp = ptyp;
	}
	else if (pno != VG.vt_curpatt) {
		if (ptyp == PT_WHOLE) {
			v_pattern(0, WD_YPSIZ, &VG.vt_patt[WD_YPSIZ*pno]);
			VG.vt_curpatt = pno;
		}
		else if (ptyp == PT_FIRST) {
			v_pattern(0, 1, &VG.vt_patt[WD_YPSIZ*pno]);
			VG.vt_curpatt = pno;
		}
	}

	return;
}	/* end of vtfixmod() */

#undef VG



/*
 * This function is used to send a report when we are in drawing mode.
 * In order not to destroy the parameters of a possible escape sequence being
 * handled, echo is disabled. This is OK since the report escape sequences
 * does not have any meaning for the terminal emulator.
 */

vtsndrep(tsp, cp, len)
Register struct	wtermin	*tsp;		/* pointer to terminal window status */
unsigned	char	*cp;		/* pointer to report sequence */
int		 	len;		/* length of report sequence */
{
	Register unsigned short	lflag;	/* save of flags */

	lflag = tsp->t_ttyd.t_lflag;
	tsp->t_ttyd.t_lflag &= ~ECHO;
	vtedraw(tsp);
	ts_putchrs(tsp, cp, len);
	vtpdraw(tsp);
	tsp->t_ttyd.t_lflag = lflag;

	return;
}	/* end of vtsndrep() */



/*
 * This function is called to initialaze the status for the VG100 terminal.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtitrm(tsp, winp, fn)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
struct		windat	*winp;	/* pointer to obtained window data */
int			fn;	/* font number */
{
	Register int	cnt;		/* counter */
	Register byte	*bp;		/* used to init tab stops */

	VG.vt_tcur.p_x = 1;
	VG.vt_tcur.p_y = 1;
	VG.vt_gcur.p_x = 0;
	VG.vt_gcur.p_y = 0;
	VG.vt_gorig.p_x = 0;
	VG.vt_gorig.p_y = 0;
	VG.vt_xoffs = 0;
	VG.vt_yoffs = 0;
	VG.vt_ifont = fn;		/* initial font */
	vtsufont(tsp, fn, NO);
	VG.vt_urcur = 1;
	VG.vt_brcur = VG.vt_bcur;
	VG.vt_tflgs = TD_WRAP;
	if (tsp->t_ttyp == T_VG100) {
		VG.vt_tfl2 = 0;
	}
	else {
		VG.vt_tfl2 = TD2_VT200;
	}
	VG.vt_esc = VTE_NO;
	VG.vt_dcs = DCS_NO;
	VG.vt_flags = VT_MCHNG | VT_MBCHNG;
	VG.vt_ibcol = VG.vt_cbcol = VG.vt_bfcol = winp->wd_wbcol;
	VG.vt_ifcol = VG.vt_cfcol = VG.vt_bbcol = winp->wd_wfcol;
	VG.vt_chopm = WD_ORPL;
	VG.vt_chcolm = WD_C01;

	/*
	 * Initialize the tab stops.
	 */
	bp = &VG.vt_tstop[0];
	cnt = TSTOPSZ;
	do {
		*bp++ = 1;
	} while (--cnt > 0);

	/*
	 * Initialize the patterns and colour modes.
	 */
	initpatt(tsp);
	VG.vt_curcol = tsp->t_fcol;
	VG.vt_opm = WD_ORPL;
	VG.vt_colm = WD_C01;
	VG.vt_ptyp = PT_NOT;

	return;
}	/* end of vtitrm() */

#undef VG



/*
 * This is the function to be called when there has been something entered
 * from the keyboard for a VG100 window.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtkbrd(tsp, cp, len, kflg)
Register struct	  wtermin *tsp;	/* pointer to window terminal status */
Register unsigned char	  *cp;	/* pointer to characters */
Register	  int 	  len;	/* length of string */
int			  kflg;	/* keyboard type flag (NO = DIAB keyboard, YES = other) */
{
	Register		 int	 tmp;		/* temporary */
	Register	unsigned char	 *cp2;		/* used to convert keyboard input */
	Register	struct	 udkhead *uhp;		/* pointer to user defined keys */
	unsigned		 char	 *fkp;		/* programmed function key string */
	int				 flen;		/* length of function key string */
	struct			 ilpair  *pp;		/* pointer to key index and length */
	unsigned		 char	 buf[128];	/* used to convert keyboard input */
	static	 const	unsigned char	 kpnum[] = {	/* keypad numeric mode codes */
		'0', '1', '2', '3', '4', '5', '6', '7',
		'8', '9', '.', ',', '-', C_CR
	};
	static	const	unsigned char	 kpappl[] = {	/* keypad application mode codes */
		'p', 'q', 'r', 's', 't', 'u', 'v', 'w',
		'x', 'y', 'n', 'l', 'm', 'M', 'P', 'Q',
		'R', 'S'
	};
	static	const	unsigned char	 curctl[] = {	/* cursor control codes */
		'A', 'B', 'C', 'D'
	};
	static	const	unsigned char	 edkey[] = {	/* edit key codes */
		'1', '2', '3', '4', '5', '6'
	};
	static	const	unsigned char	 fncod1[] = {	/* function key codes 1 */
		'1', '1', '1', '2', '2', '2', '2', '2',
		'2', '2', '2', '3', '3', '3', '3'
	};
	static	const	unsigned char	 fncod2[] = {	/* function key codes 2 */
		'7', '8', '9', '0', '1', '3', '4', '5',
		'6', '8', '9', '1', '2', '3', '4'
	};
	unsigned		 char	 *ts_fnkey();

	if ((VG.vt_tfl2 & TD2_LOCK) == 0) {

		/*
		 * The keyboard is not locked.
		 */
		while (len > 0) {
			cp2 = &buf[0];
			while (len > 0 && cp2 < &buf[128-8]) {
				if (kflg != NO || *cp <= KB_MAXSTD) {
					if ((tsp->t_kbcmd & KC_CAPLK) &&
					    *cp >= G_kbd.kt_minlk && *cp <= G_kbd.kt_maxlk) {
						*cp += 'A' - 'a';
					}
					*cp2++ = *cp;
					if (*cp == C_CR && (VG.vt_tflgs & TD_NL)) {
						*cp2++ = C_LF;
					}
				}
				else if (*cp <= KB_MAXPAD) {
					if ((VG.vt_tfl2 & TD2_KAPPL) == 0 && *cp < KB_MINPF) {
						*cp2 = kpnum[*cp-KB_MINPAD];
						if (*cp2 == C_CR && (VG.vt_tflgs & TD_NL)) {
							*++cp2 = C_LF;
						}
						cp2++;
					}
					else {
						if (VG.vt_tfl2 & TD2_8BIT) {
							*cp2 = C_SS3;
						}
						else {
							*cp2++ = C_ESC;
							*cp2 = 'O';
						}
						*(cp2 + 1) = kpappl[*cp-KB_MINPAD];
						cp2 += 2;
					}
				}
				else if (*cp <= KB_MAXCUR) {
					if (VG.vt_tfl2 & TD2_8BIT) {
						if (VG.vt_tfl2 & TD2_CAPPL) {
							*cp2 = C_SS3;
						}
						else {
							*cp2 = C_CSI;
						}
					}
					else {
						*cp2++ = C_ESC;
						if (VG.vt_tfl2 & TD2_CAPPL) {
							*cp2 = 'O';
						}
						else {
							*cp2 = '[';
						}
					}
					*(cp2 + 1) = curctl[*cp-KB_MINCUR];
					cp2 += 2;
				}
				else if (*cp <= KB_MAXED) {
					if (VG.vt_tfl2 & TD2_VT200) {
						if (VG.vt_tfl2 & TD2_8BIT) {
							*cp2 = C_CSI;
						}
						else {
							*cp2++ = C_ESC;
							*cp2 = '[';
						}
						*(cp2 + 1) = edkey[*cp-KB_MINED];
						*(cp2 + 2) = '~';
						cp2 += 3;
					}
				}
				else if (*cp >= KB_MINFN && *cp <= KB_MAXFN &&
					 (fkp = ts_fnkey(tsp, *cp, &flen)) != NULL) {
					if ((tmp = cp2 - &buf[0]) > 0) {
						cp2 = &buf[0];
						putkeys(tsp, cp2, tmp);
					}
					putkeys(tsp, fkp, flen);
				}
				else if (*cp >= KB_F6 && *cp <= KB_MAXFN) {
					if ((VG.vt_tfl2 & TD2_VT200) == 0) {
						switch (*cp & ~(KB_FSHFT | KB_FCTRL)) {
						case KB_F11:
							*cp2++ = C_ESC;
							break;
						case KB_F12:
							*cp2++ = C_BS;
							break;
						case KB_F13:
							*cp2++ = C_LF;
							break;
						}
					}
					else if ((*cp & KB_FSHFT) == 0) {
						if (VG.vt_tfl2 & TD2_8BIT) {
							*cp2 = C_CSI;
						}
						else {
							*cp2++ = C_ESC;
							*cp2 = '[';
						}
						tmp = (*cp - KB_F6) / 4;
						*(cp2 + 1) = fncod1[tmp];
						*(cp2 + 2) = fncod2[tmp];
						*(cp2 + 3) = '~';
						cp2 += 4;
					}
					else if ((uhp = (struct udkhead *)m_find(MR_UDK,
						 tsp->t_wn)) != NULL) {
						pp = &uhp->uh_pos[(*cp-KB_F6)/4];
						if (pp->ilp_len > 0) {
							if ((tmp = cp2 - &buf[0]) > 0) {
								cp2 = &buf[0];
								putkeys(tsp, cp2, tmp);
							}
							putkeys(tsp, (unsigned char *)((char *)uhp +
								pp->ilp_ind), pp->ilp_len);
						}
					}
				}
				else if (*cp == KB_CAPLK) {
					kb_tcap(tsp);	/* toggle CAPs lock */
				}
				else if ((*cp & ~(KB_FSHFT | KB_FCTRL)) == KB_F1) {

					/*
					 * Hold Screen key.
					 */
					kb_thscr(tsp);
					if (tsp->t_kbcmd & KC_HOLD) {
						*cp2 = C_DC3;		/* XOFF */
					}
					else {
						*cp2 = C_DC1;		/* XON */
					}
					cp2++;
				}
				cp++;
				len--;
			}
			if ((tmp = cp2 - &buf[0]) > 0) {
				putkeys(tsp, &buf[0], tmp);
			}
		}
	}

	return;
}	/* end of vtkbrd() */

#undef VG



/*
 * This function is used by vtkbrd() to tell the TTY device driver emulator
 * that characters has been received from the keyboard. It also handles local
 * echo.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

static
putkeys(tsp, cp, len)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
unsigned	char	*cp;	/* pointers to string */
int			len;	/* length of string */
{
	if (VG.vt_tfl2 & TD2_ECHO) {
		VG.vt_flags |= VT_KYBRD;
		vtpdraw(tsp);
		vt100_out(tsp, cp, len);
		vtedraw(tsp);
		VG.vt_flags &= ~VT_KYBRD;
	}
	ts_putchrs(tsp, cp, len);

	return;
}	/* end of putkeys() */

#undef VG



/*
 * Prepare for drawing in a terminal window.
 */

vtpdraw(tsp)
struct	wtermin	*tsp;	/* pointer to terminal window status */
{

	/*
	 * Set up a pointer to the colour map table for the window.
	 */
	if ((G_ccmtp = (struct colmap *)m_find(MR_COLMAP, tsp->t_lu)) == NULL) {
		G_ccmtp = &G_cmt;	/* use global colour map table */
	}
	v_pdraw(tsp->t_wn);

	return;
}	/* end of vtpdraw() */



/*
 * Restore the foreground colour for the terminal window and then end drawing.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtedraw(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	if (VG.vt_curcol != tsp->t_fcol) {
		v_sfcolr(tsp->t_fcol);
		VG.vt_curcol = tsp->t_fcol;
	}
	v_edraw();

	return;
}	/* end of vtedraw() */

#undef VG



/*
 * This function is called when there is a mouse change to report.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vtmrep(tsp, x, y, type)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			x;	/* x coordinate of mouse position */
int			y;	/* y coordinate of mouse position */
int			type;	/* mouse change type */
{
	Register	  char	*cp;		/* pointer into report string */
	Register unsigned short	lflag;		/* save of flags */
	char			repbuf[22];	/* report buffer */
	char			*itoa();

	VG.vt_flags |= VT_MCHNG;
	if (type != M_MOVE) {
		VG.vt_flags |= VT_MBCHNG;
	}
	if ((VG.vt_flags & (VT_MCHNG | VT_MREP)) == (VT_MCHNG | VT_MREP) ||
	    (type != M_MOVE && (VG.vt_flags & (VT_MBCHNG | VT_MBREP)) == (VT_MBCHNG | VT_MBREP))) {

		/*
		 * The mouse change shall be reported.
		 */
		cp = &repbuf[0];
		*cp = C_ESC;
		*(cp + 1) = ':';
		cp = itoa(x, cp + 2);
		*cp++ = ';';
		cp = itoa(y, cp);
		*cp++ = ';';
		*cp = '0';
		if (G_mstat.ms_but & MS_LPRESS) {
			*cp |= 1;
		}
		if (G_mstat.ms_but & MS_MPRESS) {
			*cp |= 2;
		}
		*(cp + 1) = MPR;

		/*
		 * Ignore echo before sending the sequence (see vtsndrep()).
		 */
		lflag = tsp->t_ttyd.t_lflag;
		tsp->t_ttyd.t_lflag &= ~ECHO;
		ts_putchrs(tsp, &repbuf[0], cp - &repbuf[0] + 2);
		tsp->t_ttyd.t_lflag = lflag;
		VG.vt_flags &= ~(VT_MREP | VT_MBREP | VT_MCHNG | VT_MBCHNG);
	}

	return;
}	/* end of vtmrep() */

#undef VG



/*
 * Function to be called when a VG100 emulating window is being closed.
 */

vtclose(tsp)
struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	m_free(MR_UDK, tsp->t_wn);
	m_free(MR_UDKTMP, tsp->t_wn);
	m_free(MR_FPOLY, tsp->t_wn);

	return;
}	/* end of vtclose() */
