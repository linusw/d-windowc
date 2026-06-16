/* mousehand.c */

/*
 * This file contains routines to handle the mouse (or a similar device).
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_mousch()
 *	updmpos()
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



/*
 * Routine to handle mouse changes.
 */

v_mousch(type, x, y)
int	type;		/* type of change */
int	x;		/* x coordinate of mouse position */
int	y;		/* y coordinate of mouse position */
{
	if (gt_mpnt.pd_flags & PD_ON) {
#ifdef BLINK

		/*
		 * Turn of text cursor blink.
		 */
		v_offblnk();
#endif BLINK

		switch (type) {

		case M_MOVE:		/* the mouse has moved */

			updmpos(x, y);		/* update mouse pointer position */
			v_mpon();		/* display mouse pointer at new position */

		default:		/* a "command" has been given */
			u_mrep(gt_mpnt.pd_mpos.p_x, gt_mpnt.pd_mpos.p_y, type);
			break;
		}
#ifdef BLINK

		/*
		 * Enable symbol cursor blink again.
		 */
		v_onblnk();
#endif BLINK
	}

	return;
};	/* end of v_mousch() */



/*
 * Remove the mouse pointer and update the mouse position. Note that the mouse
 * pointer is not restored.
 */

static
updmpos(x, y)
Register pix_d	x;	/* x coordinate of new mouse position */
Register pix_d	y;	/* y coordinate of new mouse position */
{
	Register struct	pntstruc *pdp;	/* pointer to mouse status */

	pdp = &gt_mpnt;

	/*
	 * Limit the new mouse position to the screen.
	 */
	if (x > gt_hw.fg_scm1.s_x) {
		x = gt_hw.fg_scm1.s_x;
	}
	else if (x < 0) {
		x = 0;
	}
	if (y > gt_hw.fg_scm1.s_y) {
		y = gt_hw.fg_scm1.s_y;
	}
	else if (y < 0) {
		y = 0;
	}

	/*
	 * Update the mouse position.
	 */
	pdp->pd_mpos.p_x = x;
	pdp->pd_mpos.p_y = y;

	/*
	 * Remove mouse pointer.
	 */
	v_mpoff();

	return;
}	/* end of updmpos() */
