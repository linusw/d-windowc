/* pan2.c */

/*
 * If necessary this function pans the visible area of the screen so the
 * specified point becomes visible.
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


gc_pan2(mx, my, edp)
int			  mx;		/* point to be visible - x */
int			  my;		/* point to be visible - y */
Register struct	  extdata *edp;		/* pointer to external parameters */
{
	Register struct	  gcaddr *gcp;	/* pointer to addresses */
	Register unsigned short	 x;	/* x origin of visible area */
	Register unsigned short	 y;	/* y origin of visible area */
	Register unsigned short	 vright;/* right side of visible area */
	Register unsigned short	 vdown;	/* lower side of visible area */
	Register	  long	 tmp;

	gcp = &Gg_addr;

	/*
	 * Limit the specified point to a legal position.
	 */
	if (mx < 0) {
		x = 0;
	}
	else if ((x = mx) >= VWIDTH) {
		x = VWIDTH - 1;
	}
	if (my < 0) {
		y = 0;
	}
	else if ((y = my) >= VHEIGHT) {
		y = VHEIGHT - 1;
	}

	/*
	 * Now we are ready to check if we have to pan the screen.
	 */
	vright = edp->ed_xorg + edp->ed_xsiz;
	vdown = edp->ed_yorg + edp->ed_ysiz;
	if (x < edp->ed_xorg || y < edp->ed_yorg || x >= vright || y >= vdown) {

		/*
		 * We must pan the screen.
		 */
		if (x < edp->ed_xorg) {
			edp->ed_xorg = x & ~(PIXWORD - 1);
		}
		else if (x >= vright) {
			edp->ed_xorg = (x - edp->ed_xsiz + PIXWORD) & ~(PIXWORD - 1);
		}
		if (y < edp->ed_yorg) {
			edp->ed_yorg = y;
		}
		else if (y >= vdown) {
			edp->ed_yorg = y - edp->ed_ysiz + 1;
		}

		/*
		 * Compute a 20 bit value to write to the start adrress
		 * register of the ACRTC.
		 */
		tmp = MEMWIDTH * edp->ed_yorg + edp->ed_xorg / PIXWORD;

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
}	/* end of gc_pan2() */
