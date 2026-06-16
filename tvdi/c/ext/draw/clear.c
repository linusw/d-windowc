/* clear.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function clears the specified rectangle on the terminal using the
 * current background colour.
 */

#include	<tvdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_clear(left, right, down, up)
Register pix_d	left;		/* left side of the area to clear */
Register pix_d	right;		/* right side of the area to clear */
Register pix_d	down;		/* lower side of the area to clear */
Register pix_d	up;		/* upper side of the area to clear */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;

	/*
	 * Limit the rectangle to the clipping area.
	 */
	if (left < tsp->t_clar.r_o.p_x) {
		left = tsp->t_clar.r_o.p_x;
	}
	if (down < tsp->t_clar.r_o.p_y) {
		down = tsp->t_clar.r_o.p_y;
	}
	if (right > tsp->t_clar.r_c.p_x) {
		right = tsp->t_clar.r_c.p_x;
	}
	if (up > tsp->t_clar.r_c.p_y) {
		up = tsp->t_clar.r_c.p_y;
	}

	if (left > right || down > up) {
		return(DRW_ERR);	/* illegal parameters */
	}

	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}

	/*
	 * Clear the area.
	 */
	v_afrct(left, right, down, up, (word)tsp->t_mtbcol, (word)tsp->t_bmask);

	return(DRW_OK);
}	/* end of v_clear() */
