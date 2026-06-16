/* srot.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function sets the symbol rotation for the terminal.
 * Only 0, 90, 180, and 270 degrees rotation are allowed.
 */

#include	<tvdi.h>
#include	<h/acrtc.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_srot(rot)
int	rot;		/* symbol rotation */
{
	Register trmstat *tsp;	/* pointer to internal terminal status */

	tsp = &gt_ts;

	switch (rot) {

	case 0:			/* 0 degrees rotation */
		tsp->t_sdptn = SD_RU;
		tsp->t_uxinc = 0;
		tsp->t_uyinc = PRAMHEIGHT;
		tsp->t_lxinc = PRAMWIDTH;
		tsp->t_lyinc = 0;
		tsp->t_lsso = 0;
		tsp->t_rsso = tsp->t_scsiz.s_x;
		tsp->t_dsso = 0;
		tsp->t_usso = tsp->t_scsiz.s_y;
		break;

	case 90:		/* 90 degrees rotation */
		tsp->t_sdptn = SD_UL;
		tsp->t_uxinc = -PRAMHEIGHT;
		tsp->t_uyinc = 0;
		tsp->t_lxinc = 0;
		tsp->t_lyinc = PRAMWIDTH;
		tsp->t_lsso = -tsp->t_scsiz.s_y;
		tsp->t_rsso = 0;
		tsp->t_dsso = 0;
		tsp->t_usso = tsp->t_scsiz.s_x;
		break;

	case 180:		/* 180 degrees rotation */
		tsp->t_sdptn = SD_LD;
		tsp->t_uxinc = 0;
		tsp->t_uyinc = -PRAMHEIGHT;
		tsp->t_lxinc = -PRAMWIDTH;
		tsp->t_lyinc = 0;
		tsp->t_lsso = -tsp->t_scsiz.s_x;
		tsp->t_rsso = 0;
		tsp->t_dsso = -tsp->t_scsiz.s_y;
		tsp->t_usso = 0;
		break;

	case 270:		/* 270 degrees rotation */
		tsp->t_sdptn = SD_DR;
		tsp->t_uxinc = PRAMHEIGHT;
		tsp->t_uyinc = 0;
		tsp->t_lxinc = 0;
		tsp->t_lyinc = -PRAMWIDTH;
		tsp->t_lsso = 0;
		tsp->t_rsso = tsp->t_scsiz.s_y;
		tsp->t_dsso = -tsp->t_scsiz.s_x;
		tsp->t_usso = 0;
		break;

	default:		/* illegal rotation */
		return(DRW_ERR);
	}

	return(DRW_OK);
}	/* end of v_srot() */
