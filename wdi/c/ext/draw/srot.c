/* srot.c */

/* 1986-07-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function sets the symbol rotation for the window currently drawn into.
 * Only 0, 90, 180, and 270 degrees rotation are allowed.
 */

#include	<wdi.h>
#include	<wdidraw.h>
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
	Register iwindow *wsp;	/* pointer to internal window status */

	wsp = Gv_draw.ds_wsp;
	if (wsp->iw_flags & W_STEXT) {
		return(DRW_ERR);	/* illegal in text window */
	}

	switch (rot) {

	case 0:			/* 0 degrees rotation */
		wsp->iw_sdptn = SD_RU;
		wsp->iw_uxinc = 0;
		wsp->iw_uyinc = PRAMHEIGHT;
		wsp->iw_lxinc = PRAMWIDTH;
		wsp->iw_lyinc = 0;
		wsp->iw_lsso = 0;
		wsp->iw_rsso = wsp->iw_scsiz.s_x;
		wsp->iw_dsso = 0;
		wsp->iw_usso = wsp->iw_scsiz.s_y;
		wsp->iw_ulin.s_x = wsp->iw_scsiz.s_x + 1;
		wsp->iw_ulin.s_y = 0;
		break;

	case 90:		/* 90 degrees rotation */
		wsp->iw_sdptn = SD_UL;
		wsp->iw_uxinc = -PRAMHEIGHT;
		wsp->iw_uyinc = 0;
		wsp->iw_lxinc = 0;
		wsp->iw_lyinc = PRAMWIDTH;
		wsp->iw_lsso = -wsp->iw_scsiz.s_y;
		wsp->iw_rsso = 0;
		wsp->iw_dsso = 0;
		wsp->iw_usso = wsp->iw_scsiz.s_x;
		wsp->iw_ulin.s_x = 0;
		wsp->iw_ulin.s_y = wsp->iw_scsiz.s_x + 1;
		break;

	case 180:		/* 180 degrees rotation */
		wsp->iw_sdptn = SD_LD;
		wsp->iw_uxinc = 0;
		wsp->iw_uyinc = -PRAMHEIGHT;
		wsp->iw_lxinc = -PRAMWIDTH;
		wsp->iw_lyinc = 0;
		wsp->iw_lsso = -wsp->iw_scsiz.s_x;
		wsp->iw_rsso = 0;
		wsp->iw_dsso = -wsp->iw_scsiz.s_y;
		wsp->iw_usso = 0;
		wsp->iw_ulin.s_x = -(wsp->iw_scsiz.s_x + 1);
		wsp->iw_ulin.s_y = 0;
		break;

	case 270:		/* 270 degrees rotation */
		wsp->iw_sdptn = SD_DR;
		wsp->iw_uxinc = PRAMHEIGHT;
		wsp->iw_uyinc = 0;
		wsp->iw_lxinc = 0;
		wsp->iw_lyinc = -PRAMWIDTH;
		wsp->iw_lsso = 0;
		wsp->iw_rsso = wsp->iw_scsiz.s_y;
		wsp->iw_dsso = -wsp->iw_scsiz.s_x;
		wsp->iw_usso = 0;
		wsp->iw_ulin.s_x = 0;
		wsp->iw_ulin.s_y = -(wsp->iw_scsiz.s_x + 1);
		break;

	default:		/* illegal rotation */
		return(DRW_ERR);
	}

	return(DRW_OK);
}	/* end of v_srot() */
