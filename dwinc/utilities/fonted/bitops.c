/* bitops.c */

/*
 * This file contains functions to manipulate the symbol bitmaps.
 */

/* 1986-10-30, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	crffile()
 *	mksymbm()
 *	mvleft()
 *	mvright()
 *	mvdown()
 *	mvup()
 *	bitzoom()
 *	dlfill()
 *	ulfill()
 *	urfill()
 *	drfill()
 *	bitcwrot()
 *	bitccwrot()
 *	bittst()
 *	bitclr()
 *	bitset()
 *	allocsym()
 *	bittst2()
 *	bitset2()
 */

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<mmr.h>
#include	<dwinc.h>
#include	<vg100io.h>
#include	"fonted_defs.h"
#include	"fonted_type.h"
#include	"fonted_glbl.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function creates a font file in memory using the current symbols in
 * the work area. A pointer to a font file header structure followed by space
 * to hold the bitmaps for the symbols must be supplied.
 *
 */

crffile(cghp)
Register struct	chargen	*cghp;	/* character generator header pointer */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	word	*wp;	/* used to create symbol bitmaps */
	Register	int	code;	/* symbol code */
	word			*mksymbm();

	glblp = &Glbl;
	cghp->cg_magic = CG_MAGIC;
	cghp->cg_xfbs = glblp->xredsz;
	cghp->cg_yfbs = glblp->yredsz;
	cghp->cg_bas = glblp->baseline;
	cghp->cg_min = glblp->mincode;
	cghp->cg_max = glblp->maxcode;
	cghp->cg_dscr[0] = '\0';
	wp = (word *)(cghp + 1);
	code = cghp->cg_min;
	while (code <= cghp->cg_max) {
		wp = mksymbm((struct syminfo *)m_find(MR_SYMB, code++), wp);
	}

	return;
}	/* end of crffile() */



/*
 * This function creates the bitmap for a symbol on the format used when we
 * want to write a number of symbols to file. A pointer beyond the symbol
 * bitmap is returned.
 */

word *
mksymbm(sip, wp)
Register struct	syminfo	*sip;	/* pointer to symbol info */
word			*wp;	/* where to put the symbol bitmap */
{
	Register word	*wp1;	/* pointer into symbol bitmap */
	Register int	x;	/* x symbol coordinate */
	Register int	y;	/* y symbol coordinate */
	Register int	xoffs;	/* x coordinate relative left side of word */
	Register word	mask;	/* mask used to set bits */
	Register int	height;	/* height of symbol */
	Register int	tmp;	/* temporary */
	int		wwidth;	/* width in units of words of symbol */

	/*
	 * Clear the bitmap for the symbol.
	 */
	wwidth = (Glbl.xredsz + WORDBITS - 1) / WORDBITS;
	height = Glbl.yredsz;
	x = wwidth * height;
	wp1 = wp;
	while (--x >= 0) {
		*wp1++ = 0;
	}
	if (sip != NULL) {

		/*
		 * This symbol has been created.
		 */
		wp1 = wp;
		x = 0;
		while (--wwidth >= 0) {
			y = 0;
			while (y < height) {
				xoffs = 0;
				mask = 1;
				tmp = Glbl.xredsz - x;
				if (tmp > WORDBITS) {
					tmp = WORDBITS;
				}
				while (--tmp >= 0) {
					if (bittst(sip, x + xoffs, y) != 0) {
						*wp1 |= mask;
					}
					mask <<= 1;
					xoffs++;
				}
				y++;
				wp1++;
			}
			x += WORDBITS;
		}
	}

	return(wp1);
}	/* end of mksymbm() */



/*
 * This function moves a symbol left in the symbol box.
 */

mvleft(sip)
struct	syminfo	*sip;	/* pointer to symbol bitmap header */
{
	sip->si_org.p_x++;
	return;
}	/* end of mvleft() */



/*
 * This function moves a symbol right in the symbol box.
 */

mvright(sip)
struct	syminfo	*sip;	/* pointer to symbol bitmap header */
{
	sip->si_org.p_x--;
	return;
}	/* end of mvright() */



/*
 * This function moves a symbol down in the symbol box.
 */

mvdown(sip)
struct	syminfo	*sip;	/* pointer to symbol bitmap header */
{
	sip->si_org.p_y++;
	return;
}	/* end of mvdown() */



/*
 * This function moves a symbol up in the symbol box.
 */

mvup(sip)
struct	syminfo	*sip;	/* pointer to symbol bitmap header */
{
	sip->si_org.p_y--;
	return;
}	/* end of mvup() */



/*
 * This function enlarges a symbol bitmap the specified number times.
 * A pointer to the symbol info for the enlarged symbol is returned (the old
 * symbol is not destroyed) or a null pointer if we failed to allocate memory
 * for the enlarged symbol.
 */

struct syminfo *
bitzoom(sip, xmul, ymul)
Register struct	syminfo	*sip;	/* pointer to symbol info for symbol to enlarge */
Register	int	xmul;	/* enlarging factor in the x direction */
Register	int	ymul;	/* enlarging factor in the y direction */
{
	Register struct	syminfo	*sipnew;	/* pointer to enlarged symbol */
	Register	int	x;		/* x symbol bitmap coordinate */
	Register	int	y;		/* y symbol bitmap coordinate */
	int			xnew;		/* x coordinate in enlarged symbol */
	int			ynew;		/* y coordinate in enlarged symbol */
	Register	int	xtmp;		/* temporary x coordinate */
	Register	int	ytmp;		/* temporary y coordinate */
	int			xmax;		/* max x coordinate */
	int			ymax;		/* max y coordinate */
	struct		syminfo	*allocsym();

	x = sip->si_bmsz.s_x * xmul;
	y = sip->si_bmsz.s_y * ymul;
	if ((sipnew = allocsym(sip->si_code, x * y)) != NULL) {

		/*
		 * Initialize the symbol info structure.
		 */
		sipnew->si_org.p_x = sip->si_org.p_x * xmul;
		sipnew->si_org.p_y = sip->si_org.p_y * ymul;
		sipnew->si_bmsz.s_x = x;
		sipnew->si_bmsz.s_y = y;
		sipnew->si_code = sip->si_code;

		/*
		 * Now we are ready to create an enlarged symbol.
		 */
		xmax = sip->si_bmsz.s_x - 1;
		ymax = sip->si_bmsz.s_y - 1;
		ynew = 0;
		for (y = 0 ; y <= ymax ; y++) {
			xnew = 0;
			for (x = 0 ; x <= xmax ; x++) {
				if (bittst2(sip, x, y) != 0) {

					/*
					 * Make an "enlarged pixel".
					 */
					ytmp = ymul;
					while (--ytmp >= 0) {
						xtmp = xmul;
						while (--xtmp >= 0) {
							bitset2(sipnew, xnew + xtmp, ynew + ytmp);
						}
					}

					/*
					 * If appropriate set some extra bits
					 * in order to make the symbol look
					 * better.
					 */
					if (y < ymax) {
						if (x > 0 &&
						    bittst2(sip, x - 1, y + 1) != 0 &&
						    bittst2(sip, x - 1, y) == 0 &&
						    bittst2(sip, x, y + 1) == 0) {
							dlfill(sipnew, xnew - 1, ynew + ymul - 1,
							       xmul, ymul);
							urfill(sipnew, xnew, ynew + ymul,
							       xmul, ymul);
						}
						if (x < xmax &&
						    bittst2(sip, x + 1, y + 1) != 0 &&
						    bittst2(sip, x + 1, y) == 0 &&
						    bittst2(sip, x, y + 1) == 0) {
							drfill(sipnew, xnew + xmul, ynew + ymul - 1,
							       xmul, ymul);
							ulfill(sipnew, xnew + xmul - 1, ynew + ymul,
							       xmul, ymul);
						}
					}
				}
				xnew += xmul;
			}
			ynew += ymul;
		}
	}

	return(sipnew);
}	/* end of bitzoom() */



/*
 * This function is used by bitzoom(). It fills the area with the upper right
 * corner at x,y and of size xsz/2,ysz/2. It also recursively calls itself two
 * times in order to fill two new rectangles. This continues until xsz/2 or
 * ysz/2 becomes zero.
 */

static
dlfill(sip, x, y, xsz, ysz)
Register struct	syminfo	*sip;	/* pointer to symbol info */
Register unsigned int	 x;	/* x coord. of upper right corner of rectangle */
Register unsigned int	 y;	/* y coord. of upper right corner of rectangle */
Register unsigned int	 xsz;	/* width of rectangle */
Register unsigned int	 ysz;	/* height of rectangle */
{
	Register int	xsztmp;	/* temporary width */
	Register int	xtmp;	/* temporary x coordinate */

	if ((xsz /= 2) > 0 && (ysz /= 2) > 0) {
		dlfill(sip, x - xsz, y, xsz, ysz);
		dlfill(sip, x, y - ysz, xsz, ysz);
		do {
			xtmp = x;
			xsztmp = xsz;
			do {
				bitset2(sip, xtmp, (int)y);
				xtmp--;
			} while (--xsztmp != 0);
			y--;
		} while (--ysz != 0);
	}

	return;
}	/* end of dlfill() */



/*
 * This function is used by bitzoom(). It fills the area with the lower right
 * corner at x,y and of size xsz/2,ysz/2. It also recursively calls itself two
 * times in order to fill two new rectangles. This continues until xsz/2 or
 * ysz/2 becomes zero.
 */

static
ulfill(sip, x, y, xsz, ysz)
Register struct	syminfo	*sip;	/* pointer to symbol info */
Register unsigned int	 x;	/* x coord. of lower right corner of rectangle */
Register unsigned int	 y;	/* y coord. of lower right corner of rectangle */
Register unsigned int	 xsz;	/* width of rectangle */
Register unsigned int	 ysz;	/* height of rectangle */
{
	Register int	xsztmp;	/* temporary width */
	Register int	xtmp;	/* temporary x coordinate */

	if ((xsz /= 2) > 0 && (ysz /= 2) > 0) {
		ulfill(sip, x - xsz, y, xsz, ysz);
		ulfill(sip, x, y + ysz, xsz, ysz);
		do {
			xtmp = x;
			xsztmp = xsz;
			do {
				bitset2(sip, xtmp, (int)y);
				xtmp--;
			} while (--xsztmp != 0);
			y++;
		} while (--ysz != 0);
	}

	return;
}	/* end of ulfill() */



/*
 * This function is used by bitzoom(). It fills the area with the lower left
 * corner at x,y and of size xsz/2,ysz/2. It also recursively calls itself two
 * times in order to fill two new rectangles. This continues until xsz/2 or
 * ysz/2 becomes zero.
 */

static
urfill(sip, x, y, xsz, ysz)
Register struct	syminfo	*sip;	/* pointer to symbol info */
Register unsigned int	 x;	/* x coord. of lower left corner of rectangle */
Register unsigned int	 y;	/* y coord. of lower left corner of rectangle */
Register unsigned int	 xsz;	/* width of rectangle */
Register unsigned int	 ysz;	/* height of rectangle */
{
	Register int	xsztmp;	/* temporary width */
	Register int	xtmp;	/* temporary x coordinate */

	if ((xsz /= 2) > 0 && (ysz /= 2) > 0) {
		urfill(sip, x + xsz, y, xsz, ysz);
		urfill(sip, x, y + ysz, xsz, ysz);
		do {
			xtmp = x;
			xsztmp = xsz;
			do {
				bitset2(sip, xtmp, (int)y);
				xtmp++;
			} while (--xsztmp != 0);
			y++;
		} while (--ysz != 0);
	}

	return;
}	/* end of urfill() */



/*
 * This function is used by bitzoom(). It fills the area with the upper left
 * corner at x,y and of size xsz/2,ysz/2. It also recursively calls itself two
 * times in order to fill two new rectangles. This continues until xsz/2 or
 * ysz/2 becomes zero.
 */

static
drfill(sip, x, y, xsz, ysz)
Register struct	syminfo	*sip;	/* pointer to symbol info */
Register unsigned int	 x;	/* x coord. of upper left corner of rectangle */
Register unsigned int	 y;	/* y coord. of upper left corner of rectangle */
Register unsigned int	 xsz;	/* width of rectangle */
Register unsigned int	 ysz;	/* height of rectangle */
{
	Register int	xsztmp;	/* temporary width */
	Register int	xtmp;	/* temporary x coordinate */

	if ((xsz /= 2) > 0 && (ysz /= 2) > 0) {
		drfill(sip, x + xsz, y, xsz, ysz);
		drfill(sip, x, y - ysz, xsz, ysz);
		do {
			xtmp = x;
			xsztmp = xsz;
			do {
				bitset2(sip, xtmp, (int)y);
				xtmp++;
			} while (--xsztmp != 0);
			y--;
		} while (--ysz != 0);
	}

	return;
}	/* end of drfill() */



/*
 * This function rotates a symbol bitmap 90 degrees clockwise.
 * The former lower right corner becomes the new lower left corner.
 * A pointer to the symbol info for the rotated symbol is returned (the old
 * symbol is not destroyed) or a null pointer if we failed to allocate memory
 * for the rotated symbol.
 */

struct syminfo *
bitcwrot(sip)
Register struct	syminfo	*sip;	/* pointer to symbol to rotate */
{
	Register struct	syminfo	*sipnew;	/* pointer to rotated symbol */
	Register	int	x;		/* x symbol coordinate */
	Register	int	y;		/* y symbol coordinate */
	struct		syminfo	*allocsym();

	/*
	 * Allocate memory for the rotated symbol.
	 */
	x = (sip->si_bmsz.s_y + WORDBITS - 1) / WORDBITS;
	if ((sipnew = allocsym(sip->si_code, x * sip->si_bmsz.s_x)) != NULL) {
		sipnew->si_bmsz.s_x = x * WORDBITS;
		sipnew->si_bmsz.s_y = sip->si_bmsz.s_x;
		sipnew->si_org.p_x = sip->si_org.p_y;
		sipnew->si_org.p_y = sipnew->si_bmsz.s_x - (Glbl.xredsz + sip->si_org.p_x);
		sipnew->si_code = sip->si_code;

		/*
		 * Create the rotated symbol bitmap.
		 */
		for (y = 0 ; (pix_d)y < sip->si_bmsz.s_y ; y++) {
			for (x = 0 ; (pix_d)x < sip->si_bmsz.s_x ; x++) {
				if (bittst2(sip, x, y) != 0) {
					bitset2(sipnew, y, sip->si_bmsz.s_x - 1 - x);
				}
			}
		}
	}

	return(sipnew);
}	/* end of bitcwrot() */



/*
 * This function rotates a symbol bitmap 90 degrees counter-clockwise.
 * The former upper left corner becomes the new lower left corner.
 * A pointer to the symbol info for the rotated symbol is returned (the old
 * symbol is not destroyed) or a null pointer if we failed to allocate memory
 * for the rotated symbol.
 */

struct syminfo *
bitccwrot(sip)
Register struct	syminfo	*sip;	/* pointer to symbol to rotate */
{
	Register struct	syminfo	*sipnew;	/* pointer to rotated symbol */
	Register	int	x;		/* x symbol coordinate */
	Register	int	y;		/* y symbol coordinate */
	struct		syminfo	*allocsym();

	/*
	 * Allocate memory for the rotated symbol.
	 */
	x = (sip->si_bmsz.s_y + WORDBITS - 1) / WORDBITS;
	if ((sipnew = allocsym(sip->si_code, x * sip->si_bmsz.s_x)) != NULL) {
		sipnew->si_bmsz.s_x = x * WORDBITS;
		sipnew->si_bmsz.s_y = sip->si_bmsz.s_x;
		sipnew->si_org.p_x = sip->si_bmsz.s_y - (Glbl.yredsz + sip->si_org.p_y);
		sipnew->si_org.p_y = sip->si_org.p_x;
		sipnew->si_code = sip->si_code;

		/*
		 * Create the rotated symbol bitmap.
		 */
		for (y = 0 ; (pix_d)y < sip->si_bmsz.s_y ; y++) {
			for (x = 0 ; (pix_d)x < sip->si_bmsz.s_x ; x++) {
				if (bittst2(sip, x, y) != 0) {
					bitset2(sipnew, sip->si_bmsz.s_y - 1 - y, x);
				}
			}
		}
	}

	return(sipnew);
}	/* end of bitccwrot() */



/*
 * This function tests if the specified bit is set in a symbol bitmap.
 * If it is set 1 is returned, otherwise 0.
 */

int
bittst(sip, x, y)
Register struct	syminfo	*sip;	/* pointer to symbol bitmap header */
Register	pix_d	x;	/* x coordinate of bit to test */
Register	pix_d	y;	/* y coordinate of bit to test */
{
	Register pix_d	tmp;	/* temporary */

	x += sip->si_org.p_x;
	y += sip->si_org.p_y;
	if (x >= 0 && x < sip->si_bmsz.s_x && y >= 0 && y < sip->si_bmsz.s_y) {

		/*
		 * The pixel is inside the bitmap so it may be set.
		 */
		tmp = x / WORDBITS;
		if (*((word *)(sip + 1) + tmp * sip->si_bmsz.s_y + y) & (1 << (x % WORDBITS))) {
			return(1);	/* the bit is set */
		}
	}

	return(0);
}	/* end of bittst() */



/*
 * This function clears the specified bit in a symbol bitmap.
 */

bitclr(sip, x, y)
Register struct	syminfo	*sip;	/* pointer to symbol bitmap header */
Register	pix_d	x;	/* x coordinate of bit to clear */
Register	pix_d	y;	/* y coordinate of bit to clear */
{
	Register pix_d	tmp;	/* temporary */

	x += sip->si_org.p_x;
	y += sip->si_org.p_y;
	if (x >= 0 && x < sip->si_bmsz.s_x && y >= 0 && y < sip->si_bmsz.s_y) {

		/*
		 * The bit is inside the bitmap.
		 */
		tmp = x / WORDBITS;
		*((word *)(sip + 1) + tmp * sip->si_bmsz.s_y + y) &= ~(1 << (x % WORDBITS));
	}

	return;
}	/* end bitclr() */



/*
 * This function sets the specified bit in a symbol bitmap.
 * If the specified bit is outside the bitmap, a new bitmap is allocated and
 * the old one copied to the new bitmap.
 * A pointer to the newly allocated bitmap is returned or a pointer to the
 * supplied bitmap if no allocation has to be done. If the allocation fails,
 * a null pointer is returned.
 * Note that the old bitmap is left unchanged if we had to allocate a new one.
 */

struct syminfo *
bitset(sip, x, y)
Register struct	syminfo	*sip;	/* pointer to symbol header */
pix_d			x;	/* x coordinate of bit to be set */
pix_d			y;	/* y coordinate of bit to be set */
{
	Register struct	syminfo	*sipnew;	/* pointer to modified bitmap */
	Register	word	*dwp;		/* destination bitmap pointer */
	Register	word	*swp;		/* source bitmap pointer */
	word			*dwpsav;	/* save of 'dwp' */
	Register	pix_d	xtmp;		/* x coordinate of bit */
	Register	pix_d	ytmp;		/* y coordinate of bit */
	Register	int	xextra;		/* extra words to add to the width */
	Register	int	yextra;		/* extra words to add to the height */
	Register	int	coloffs;	/* extra words added to the left */
	Register	int	rowoffs;	/* extra words added at the bottom */
	pix_d			tmp;		/* temporary */
	struct		syminfo	*allocsym();

	xtmp = x + sip->si_org.p_x;
	ytmp = y + sip->si_org.p_y;
	coloffs = 0;
	xextra = 0;
	if (xtmp < 0) {
		xextra = coloffs = (WORDBITS - 1 - xtmp) / WORDBITS;
	}
	else if (xtmp >= sip->si_bmsz.s_x) {
		xextra = (xtmp - sip->si_bmsz.s_x + 1 + WORDBITS - 1) / WORDBITS;
	}
	rowoffs = 0;
	yextra = 0;
	if (ytmp < 0) {
		yextra = rowoffs = -ytmp;
	}
	else if (ytmp >= sip->si_bmsz.s_y) {
		yextra = ytmp - sip->si_bmsz.s_y + 1;
	}

	sipnew = sip;
	if (xextra > 0 || yextra > 0) {

		/*
		 * We have to allocate a new bitmap for the symbol.
		 */
		xextra += sip->si_bmsz.s_x / WORDBITS;
		yextra += sip->si_bmsz.s_y;
		if ((sipnew = allocsym(sip->si_code, xextra * yextra)) == NULL) {
			return(NULL);
		}
		sipnew->si_org.p_x = sip->si_org.p_x + coloffs * WORDBITS;
		sipnew->si_org.p_y = sip->si_org.p_y + rowoffs;
		sipnew->si_bmsz.s_x = xextra * WORDBITS;
		sipnew->si_bmsz.s_y = yextra;
		sipnew->si_code = sip->si_code;

		/*
		 * Copy the old bitmap to the new bitmap.
		 */
		swp = (word *)(sip + 1);
		dwpsav = dwp = (word *)(sipnew + 1) + coloffs * sipnew->si_bmsz.s_y + rowoffs;
		xtmp = sip->si_bmsz.s_x / WORDBITS;
		while (--xtmp >= 0) {
			ytmp = sip->si_bmsz.s_y;
			while (--ytmp >= 0) {
				*dwp++ = *swp++;
			}
			dwp = dwpsav += sipnew->si_bmsz.s_y;
		}
		xtmp = x + sipnew->si_org.p_x;
		ytmp = y + sipnew->si_org.p_y;
	}

	/*
	 * Now we are ready to set the bit.
	 */
	tmp = xtmp / WORDBITS;
	*((word *)(sipnew + 1) + tmp * sipnew->si_bmsz.s_y + ytmp) |= 1 << (xtmp % WORDBITS);

	return(sipnew);
}	/* end of bitset() */



/*
 * Allocate space for a symbol (header + symbol) and clear the symbol bitmap.
 * A pointer to the symbol header is returned or a null pointer if we failed
 * to allocate to space.
 */

struct syminfo *
allocsym(code, size)
int		code;		/* code for symbol to allocate memory for */
Register int	size;		/* size in units of words for symbol bitmap */
{
	Register struct	syminfo	*sip;	/* pointer to allocated header */
	Register	word	*wp;	/* used to clear bitmap */

	if ((sip = (struct syminfo *)m_alloc((long)(sizeof(struct syminfo) + size * sizeof(word)),
	    MR_SYMB, code)) == NULL) {
	    	return(NULL);
	}
	wp = (word *)(sip + 1);
	while (--size >= 0) {
		*wp++ = 0;
	}

	return(sip);
}	/* end of allocsym() */



/*
 * This function tests if a bit in a symbol bitmap is set. The bit to test
 * shall be given relative the lower left corner of the allocated bitmap.
 * One is returned if the bit is set, otherwise zero.
 */

int
bittst2(sip, x, y)
struct	 syminfo *sip;	/* pointer to symbol info */
unsigned short	 x;	/* x coordinate of bit to test */
unsigned short	 y;	/* y coordinate of bit to test */
{
	Register unsigned short	tmp;	/* temporary */

	tmp = x / WORDBITS;
	if (*((word *)(sip + 1) + tmp * sip->si_bmsz.s_y + y) & (1 << (x % WORDBITS))) {
		return(1);
	}

	return(0);
}	/* end of bittst2() */



/*
 * This function sets a bit in a symbol bitmap. The bit to set shall be given
 * relative the lower left corner of the allocated bitmap and it is supposed
 * that it is inside the bitmap.
 */

bitset2(sip, x, y)
struct	 syminfo *sip;	/* pointer to symbol info */
unsigned short	 x;	/* x coordinate of bit to set */
unsigned short	 y;	/* y coordinate of bit to set */
{
	Register unsigned short	tmp;	/* temporary */

	tmp = x / WORDBITS;
	*((word *)(sip + 1) + tmp * sip->si_bmsz.s_y + y) |= 1 << (x % WORDBITS);

	return;
}	/* end of bitset2() */
