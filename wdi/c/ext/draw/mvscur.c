/* mvscur.c */

/* 1985-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function moves the lower left corner of the symbol cursor to the
 * given position.
 */

#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_mvscur(x, y)
Register pix_d	x;	/* x coordinate of lower left corner of cursor */
Register pix_d	y;	/* y coordinate of lower left corner of cursor */
{
	Register iwindow *wsp;	/* pointer to internal window status */
	Register pix_d	 tmp;	/* temporary */

	wsp = Gv_draw.ds_wsp;
	if (wsp->iw_flags & W_STEXT) {

		/*
		 * Round the given coordinate to multiples of the symbol
		 * box size.
		 */
		tmp = wsp->iw_scsiz.s_x + 1;
		x += (unsigned short)tmp / 2;
		x -= x % tmp;
		tmp = wsp->iw_scsiz.s_y + 1;
		y = wsp->iw_vir.r_s.s_y - y - tmp;
		y += (unsigned short)tmp / 2;
		y -= y % tmp;
		y = wsp->iw_vir.r_s.s_y - y - tmp;
	}
	if (x != wsp->iw_scur.p_x || y != wsp->iw_scur.p_y) {
		if ((Gv_draw.ds_flags & (DS_DRRDY | DS_CURON)) == DS_CURON) {
			v_drwfix();
		}
		wsp->iw_scur.p_x = x;
		wsp->iw_scur.p_y = y;
	}

	return(DRW_OK);
}	/* end of v_mvscur() */
