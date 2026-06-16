/* cksize.c */

/* 1985-09-06, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Function used to check if a window fits on the physical screen and is
 * inside the virtual screen.
 * Zero is returned if it fits, otherwise an error code.
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_cksize(virtp, windp, bdp)
Register	srect	*virtp;	/* size and location of virtual screen */
Register	srect	*windp;	/* size and location of window */
Register struct	borddst	*bdp;	/* pointer to border data */
{
	Register int	tmp;	/* temporary */

	/*
	 * Check if the left side of the window including the border is
	 * inside the physical screen.
	 */
	if ((tmp = virtp->r_o.p_x + windp->r_o.p_x - bdp->bd_left) < 0 ||

	/*
	 * Check if the right side of the window including the border is
	 * inside the physical screen.
	 */
	    tmp + windp->r_s.s_x + bdp->bd_left + bdp->bd_right > Gv_hw.fg_usr.cf_scsz.s_x ||

	/*
	 * Check if the lower side of the window including the border is
	 * inside the physical screen.
	 */
	    (tmp = virtp->r_o.p_y + windp->r_o.p_y - bdp->bd_down) < 0 ||

	/*
	 * Check if the upper side of the window including the border is
	 * inside the physical screen.
	 */
	    tmp + windp->r_s.s_y + bdp->bd_down + bdp->bd_up > Gv_hw.fg_usr.cf_scsz.s_y ||

	/*
	 * Check if the window fits inside the virtual screen.
	 */
	    windp->r_o.p_x + windp->r_s.s_x > virtp->r_s.s_x ||
	    windp->r_o.p_y + windp->r_s.s_y > virtp->r_s.s_y) {
		return(V_ILPARA);	/* does not fit */
	}

	return(0);	/* Ok */
}	/* end of v_cksize() */
