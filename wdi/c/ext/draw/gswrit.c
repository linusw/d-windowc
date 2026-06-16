/* gswrit.c */

/*
 * Write a string of graphic symbols into the window currently drawn in.
 */

/* 1986-05-15, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_gswrit()
 *	dspgsymb()
 *	dsppoly()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	void	dspgsymb(register pix_d *, register int, register int, int, int, int, int);
static	void	dsppoly(register word *, register int, int);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	void	dspgsymb();
static	void	dsppoly();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * The main function for writing graphic symbols in a window.
 */

int
v_gswrit(gsno, sp, len, x, y, width, height, slant)
int		gsno;	/* the number of the graphic symbol generator to use */
unsigned char	*sp;	/* pointer to symbol codes */
int		len;	/* length of symbol code string */
int		x;	/* x coordinate for start of string */
int		y;	/* y coordinate for start of string */
int		width;	/* width of one graphic symbol */
int		height;	/* height of one graphic symbol */
int		slant;	/* graphic symbol slant */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register	  gsymghd *gsgp;	/* pointer to graphic symbol generator */
	Register unsigned char	  *tmpsp;	/* pointer into graphic symbol string */
	Register	  int	  tmplen;	/* length of graphic symbol string */
	Register	  int	  cnt;		/* counter */
	Register	  int	  xo;		/* x origin of area occupied by symbols */
	Register	  int	  yo;		/* y origin of area occupied by symbols */
	Register	  int	  xs;		/* width of area occupied by symbols */
	Register	  int	  ys;		/* height of area occupied by symbols */
	int			  *cbasep;	/* symbol coordinates base pointer */

	if ((gsgp = (gsymghd *)m_find(MR_GSYMB, gsno)) == NULL || width <= 0 || height <= 0 ||
	    (slant != 0 && slant != 90 && slant != 180 && slant != 270)) {
		return(DRW_ERR);	/* illegal parameters */
	}
	wsp = Gv_draw.ds_wsp;

	/*
	 * Count the displayable graphic symbols in the string.
	 */
	tmpsp = sp;
	tmplen = len;
	cnt = 0;
	while (--tmplen >= 0) {
		if (*tmpsp >= gsgp->gsg_min && *tmpsp <= gsgp->gsg_max) {
			cnt++;
		}
		tmpsp++;
	}
	if (cnt == 0) {
		return(DRW_OK);		/* nothing to display */
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	/*
	 * Compute the area the graphic symbols will occupy.
	 */
	switch (slant) {

	case 0:			/* 0 degrees slant */
		xs = cnt * width - 1;
		ys = height - 1;
		xo = x;
		yo = y;
		break;

	case 90:		/* 90 degrees slant */
		xs = height - 1;
		ys = cnt * width - 1;
		xo = x - xs;
		yo = y;
		break;

	case 180:		/* 180 degrees slant */
		xs = cnt * width - 1;
		ys = height - 1;
		xo = x - xs;
		yo = y - ys;
		break;

	case 270:		/* 270 degrees slant */
		xs = height - 1;
		ys = cnt * width - 1;
		xo = x;
		yo = y - ys;
		break;
	}

	if (v_bmfirst(wsp, xo, xo + xs, yo, yo + ys) != NO) {

		/*
		 * We have to draw the symbols.
		 */
		cbasep = (int *)(gsgp + 1) - gsgp->gsg_min;
		do {
			tmpsp = sp;
			tmplen = len;
			xo = x + Gv_bmu.bm_offs.p_x;
			yo = y + Gv_bmu.bm_offs.p_y;
			WTWCMD(Wpr(RN_PRC0));
			WTWCMD(wsp->iw_prc0);
			do {
				if (*tmpsp >= gsgp->gsg_min && *tmpsp <= gsgp->gsg_max) {
					dspgsymb((pix_d *)(cbasep + gsgp->gsg_max + 1) + *(cbasep + *tmpsp),
						 xo, yo, width, height, slant, wsp->iw_opclr);

					switch (slant) {

					case 0:
						xo += width;
						break;

					case 90:
						yo += width;
						break;

					case 180:
						xo -= width;
						break;

					case 270:
						yo -= width;
						break;
					}
				}
				tmpsp++;
			} while (--tmplen > 0);

			/*
			 * Update the window on the screen.
			 */
			v_bmuscr(wsp);
		} while (v_bmnext(wsp) != NO);
	}

	return(DRW_OK);
}	/* end of v_gswrit() */



/*
 * This function displays one graphic symbol with the specified size and slant.
 */

static void
dspgsymb(gsp, xo, yo, width, height, slant, opcol)
Register pix_d	*gsp;	/* pointer to coordinates for graphic symbol */
Register int	xo;	/* x origin of symbol */
Register int	yo;	/* y origin of symbol */
Register int	width;	/* width of symbol */
Register int	height;	/* height of symbol */
int		slant;	/* slant (0, 90, 180, or 270) */
int		opcol;	/* operation and colour mode for the window drawn in */
{
	Register word	*bp;		/* pointer into generated coordinates buffer */
	Register int	cnt;		/* counter */
	Register int	tmp;		/* temporary */
	word		buf[2*256];	/* generated coordinates buffer */

	switch (slant) {

	case 0:			/* 0 degrees slant */
		while ((cnt = *gsp++) > 0) {
			bp = &buf[0];
			while (--cnt >= 0) {
				if (bp >= &buf[2*256]) {
					dsppoly(&buf[0], 256, opcol);
					buf[0] = buf[2*255];
					buf[1] = buf[2*255+1];
					bp = &buf[2];
				}
				tmp = *gsp * (width - 1) + GSYMBNSZ / 2;
				*bp = xo + tmp / GSYMBNSZ;
				tmp = *(gsp + 1) * (height - 1) + GSYMBNSZ / 2;
				*(bp + 1) = yo + tmp / GSYMBNSZ;
				gsp += 2;
				bp += 2;
			}
			dsppoly(&buf[0], (bp - &buf[0]) / 2, opcol);
			WTWCMD(Dot(AR_DCON, opcol, 0));
		}
		break;

	case 90:		/* 90 degrees slant */
		while ((cnt = *gsp++) > 0) {
			bp = &buf[0];
			while (--cnt >= 0) {
				if (bp >= &buf[2*256]) {
					dsppoly(&buf[0], 256, opcol);
					buf[0] = buf[2*255];
					buf[1] = buf[2*255+1];
					bp = &buf[2];
				}
				tmp = *gsp * (width - 1) + GSYMBNSZ / 2;
				*(bp + 1) = yo + tmp / GSYMBNSZ;
				tmp = *(gsp + 1) * (height - 1) + GSYMBNSZ / 2;
				*bp = xo - tmp / GSYMBNSZ;
				gsp += 2;
				bp += 2;
			}
			dsppoly(&buf[0], (bp - &buf[0]) / 2, opcol);
			WTWCMD(Dot(AR_DCON, opcol, 0));
		}
		break;

	case 180:		/* 180 degrees slant */
		while ((cnt = *gsp++) > 0) {
			bp = &buf[0];
			while (--cnt >= 0) {
				if (bp >= &buf[2*256]) {
					dsppoly(&buf[0], 256, opcol);
					buf[0] = buf[2*255];
					buf[1] = buf[2*255+1];
					bp = &buf[2];
				}
				tmp = *gsp * (width - 1) + GSYMBNSZ / 2;
				*bp = xo - tmp / GSYMBNSZ;
				tmp = *(gsp + 1) * (height - 1) + GSYMBNSZ / 2;
				*(bp + 1) = yo - tmp / GSYMBNSZ;
				gsp += 2;
				bp += 2;
			}
			dsppoly(&buf[0], (bp - &buf[0]) / 2, opcol);
			WTWCMD(Dot(AR_DCON, opcol, 0));
		}
		break;

	case 270:		/* 0 degrees slant */
		while ((cnt = *gsp++) > 0) {
			bp = &buf[0];
			while (--cnt >= 0) {
				if (bp >= &buf[2*256]) {
					dsppoly(&buf[0], 256, opcol);
					buf[0] = buf[2*255];
					buf[1] = buf[2*255+1];
					bp = &buf[2];
				}
				tmp = *gsp * (width - 1) + GSYMBNSZ / 2;
				*(bp + 1) = yo - tmp / GSYMBNSZ;
				tmp = *(gsp + 1) * (height - 1) + GSYMBNSZ / 2;
				*bp = xo + tmp / GSYMBNSZ;
				gsp += 2;
				bp += 2;
			}
			dsppoly(&buf[0], (bp - &buf[0]) / 2, opcol);
			WTWCMD(Dot(AR_DCON, opcol, 0));
		}
		break;
	}

	return;
}	/* end of dspgsymb() */



/*
 * This function displays a polyline.
 */

static void
dsppoly(cpp, cpcnt, opcol)
Register word	*cpp;	/* pointer to coordinate pairs */
Register int	cpcnt;	/* coordinate pair count */
int		opcol;	/* operation and colour mode for the window drawn in */
{
	Register volatile word	*cmdreg;	/* pointer to command register of ACRTC */
	Register volatile word	*statreg;	/* pointer to status register of ACRTC */

	cmdreg = GCADDR();
	statreg = GSADDR();
	AACCWEMPTY(statreg);
	AWTCMD(Amove(), cmdreg);
	AWTCMD(*cpp, cmdreg);
	AWTCMD(*(cpp + 1), cmdreg);
	if (--cpcnt > 0) {
		AWTCMD(Apll(AR_DCON, opcol, 0), cmdreg);
		AWTCMD(cpcnt, cmdreg);
		do {
			cpp += 2;
			AWTWCMD(*cpp, statreg, cmdreg);
			AWTWCMD(*(cpp + 1), statreg, cmdreg);
		} while (--cpcnt > 0);
	}

	return;
}	/* end of dsppoly() */
