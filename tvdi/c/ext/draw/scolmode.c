/* scolmode.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set the colour mode for the terminal.
 */

#include	<tvdi.h>
#include	<tvdidraw.h>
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
	gt_ts.t_opclr &= ~(WD_CMAX << 3);
	colm <<= 3;
	gt_ts.t_opclr |= colm;
	gt_ts.t_andclr = WD_OAND | colm;

	return(DRW_OK);
}	/* end of v_scolmod() */
