/* pan1.c */

/*
 * This function pans the screen so the upper left corner of the visible area
 * becomes the specified point.
 */

#include	<grphcard.h>
#include	"../h/defs.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

extern	struct	gcaddr	Gg_addr;


gc_pan1(xo, yo, edp)
int			  xo;		/* upper left corner - x */
int			  yo;		/* upper left corner - y */
Register struct	  extdata *edp;		/* pointer to external parameters */
{
	Register struct	  gcaddr *gcp;	/* pointer to addresses */
	Register unsigned short	 x;	/* x origin of visible area */
	Register unsigned short	 y;	/* y origin of visible area */
	Register	  long	 tmp;

	gcp = &Gg_addr;

	/*
	 * Round the x coordinate to a possible one.
	 */
	x = xo & ~(PIXWORD - 1);
	y = yo;

	/*
	 * Now we are ready to check if we have to pan the screen.
	 */
	if (x != edp->ed_xorg || y != edp->ed_yorg) {

		/*
		 * We must pan the screen.
		 */
		edp->ed_xorg = x;
		edp->ed_yorg = y;
		tmp = MEMWIDTH * y + x / PIXWORD;

		/*
		 * Wait for the next blanking period.
		 */
		do {
			x = INW(gcp->p_stat);
		} while ((x & S_VSYNC) == 0);
		do {
			x = INW(gcp->p_stat);
		} while (x & S_VSYNC);

		/*
		 * Change the start address register.
		 */
		OUTW(SAR1, gcp->p_areg);
		OUTW((tmp >> 16) & 0x07, gcp->p_cwreg);
		OUTW(tmp, gcp->p_cwreg);
		OUTW(FE, gcp->p_areg);
	}

	return;
}	/* end of gc_pan1() */
