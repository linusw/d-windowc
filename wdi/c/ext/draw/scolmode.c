/* scolmode.c */

/* 1986-04-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the colour mode for the window currently drawn into.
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
v_scolmod(colm)
int	colm;	/* colour mode */
{

	/*
	 * Check that the parameter is Ok.
	 */
	if (colm < WD_CMIN || colm > WD_CMAX) {
		return(DRW_ERR);
	}

	/*
	 * The parameter is Ok.
	 */
	Gv_draw.ds_wsp->iw_opclr &= ~(WD_CMAX << 3);
	colm <<= 3;
	Gv_draw.ds_wsp->iw_opclr |= colm;
	Gv_draw.ds_wsp->iw_andclr = WD_OAND | colm;

	return(DRW_OK);
}	/* end of v_scolmod() */
