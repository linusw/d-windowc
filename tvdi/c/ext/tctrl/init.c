/* init.c */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function initializes all necessary things for the TVDI.
 * This function supposes that the global data is initialized.
 */

#define		MAIN	/* */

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

v_init(uhwdp)
config	*uhwdp;		/* hardware dependent data supplied by the user */
{
	Register struct	iconfig	*hwdp;	/* pointer to internal hardware dependent data */
	Register	trmstat	*tsp;	/* pointer to internal terminal status */
	Register	word	*wp;	/* used to initialize pattern */
	Register	int	i;	/* counter */
	col_t			v_trc1();
	col_t			v_trc2();
	col_t			v_trc4();
	col_t			v_trc8();
	col_t			v_trc16();

	hwdp = &gt_hw;

	/*
	 * Copy the structure to an internal area.
	 */
	v_cpmem((char *)uhwdp, (char *)&hwdp->fg_usr, sizeof(config));

	/*
	 * Compute additional things.
	 */
	/* hwdp->fg_orm = 0; */
	switch (hwdp->fg_usr.cf_bppix) {

	case 1:		/* one bit per pixel */
		hwdp->fg_wwmsk = ~0x0f;
		gt_trcol = v_trc1;
		break;

	case 2:		/* two bits per pixel */
		hwdp->fg_wwmsk = ~0x07;
		gt_trcol = v_trc2;
		switch (hwdp->fg_usr.cf_colrs) {
		case 2:		/* 2 colours */
			hwdp->fg_orm = 0x0002;
			break;
		case 4:		/* 4 colours */
			/* hwdp->fg_orm = 0x0000; */
			break;
		}
		break;

	case 4:		/* four bits per pixel */
		hwdp->fg_wwmsk = ~0x03;
		gt_trcol = v_trc4;
		switch (hwdp->fg_usr.cf_colrs) {
		case 2:		/* 2 colours */
			hwdp->fg_orm = 0x000e;
			break;
		case 4:		/* 4 colours */
			hwdp->fg_orm = 0x000c;
			break;
		case 8:		/* 8 colours */
			hwdp->fg_orm = 0x0008;
			break;
		case 16:	/* 16 colours */
			/* hwdp->fg_orm = 0x0000; */
			break;
		}
		break;

	case 8:		/* eight bits per pixel */
		hwdp->fg_wwmsk = ~0x01;
		gt_trcol = v_trc8;
		switch (hwdp->fg_usr.cf_colrs) {
		case 2:		/* 2 colours */
			hwdp->fg_orm = 0x00fe;
			break;
		case 4:		/* 4 colours */
			hwdp->fg_orm = 0x00fc;
			break;
		case 8:		/* 8 colours */
			hwdp->fg_orm = 0x00f8;
			break;
		case 16:	/* 16 colours */
			hwdp->fg_orm = 0x00f0;
			break;
		case 32:	/* 32 colours */
			hwdp->fg_orm = 0x00e0;
			break;
		case 64:	/* 64 colours */
			hwdp->fg_orm = 0x00c0;
			break;
		case 128:	/* 128 colours */
			hwdp->fg_orm = 0x0080;
			break;
		case 256:	/* 256 colours */
			/* hwdp->fg_orm = 0x0000; */
			break;
		}
		break;

	case 16:	/* sixteen bits per pixel */
		hwdp->fg_wwmsk = ~0x00;
		gt_trcol = v_trc16;
		switch (hwdp->fg_usr.cf_colrs) {
		case 2:		/* 2 colours */
			hwdp->fg_orm = 0xfffe;
			break;
		case 4:		/* 4 colours */
			hwdp->fg_orm = 0xfffc;
			break;
		case 8:		/* 8 colours */
			hwdp->fg_orm = 0xfff8;
			break;
		case 16:	/* 16 colours */
			hwdp->fg_orm = 0xfff0;
			break;
		case 32:	/* 32 colours */
			hwdp->fg_orm = 0xffe0;
			break;
		case 64:	/* 64 colours */
			hwdp->fg_orm = 0xffc0;
			break;
		case 128:	/* 128 colours */
			hwdp->fg_orm = 0xff80;
			break;
		case 256:	/* 256 colours */
			hwdp->fg_orm = 0xff00;
			break;
		case 512:	/* 512 colours */
			hwdp->fg_orm = 0xfe00;
			break;
		case 1024:	/* 1024 colours */
			hwdp->fg_orm = 0xfc00;
			break;
		case 2048:	/* 2048 colours */
			hwdp->fg_orm = 0xf800;
			break;
		case 4096:	/* 4096 colours */
			hwdp->fg_orm = 0xf000;
			break;
		case 8192:	/* 8192 colours */
			hwdp->fg_orm = 0xe000;
			break;
		case 16384:	/* 16384 colours */
			hwdp->fg_orm = 0xc000;
			break;
		case 32768:	/* 32768 colours */
			hwdp->fg_orm = 0x8000;
			break;
		case 65536:	/* 65536 colours */
			/* hwdp->fg_orm = 0x0000; */
			break;
		}
		break;
	}

	hwdp->fg_ppw = (BYTEBITS * sizeof(word)) / hwdp->fg_usr.cf_bppix;
	hwdp->fg_scm1.s_x = hwdp->fg_usr.cf_scsz.s_x - 1;
	hwdp->fg_scm1.s_y = hwdp->fg_usr.cf_scsz.s_y - 1;
	hwdp->fg_wrkm1.s_x = hwdp->fg_usr.cf_wrk.r_s.s_x - 1;
	hwdp->fg_wrkm1.s_y = hwdp->fg_usr.cf_wrk.r_s.s_y - 1;

	gt_mpnt.pd_mpos.p_x = hwdp->fg_usr.cf_mpos.p_x;
	gt_mpnt.pd_mpos.p_y = hwdp->fg_usr.cf_mpos.p_y;

	/*
	 * Initialize the internal terminal status structure.
	 */
	tsp = &gt_ts;
	tsp->t_scur.p_x = 0;
	tsp->t_scur.p_y = 0;
	tsp->t_scsiz.s_x = 0;
	tsp->t_scsiz.s_y = 0;
	tsp->t_tbcol = 0;
	tsp->t_tfcol = (*gt_trcol)(1);
	tsp->t_sbcol = 0;
	tsp->t_sfcol = (*gt_trcol)(1);
	tsp->t_mtbcol = 0;
	tsp->t_mtfcol = (*gt_trcol)(1);
	tsp->t_msbcol = 0;
	tsp->t_msfcol = (*gt_trcol)(1);
	tsp->t_invmsk = (*gt_trcol)(1);
	tsp->t_bmask = ~0;
	tsp->t_ibmask = 0;
	tsp->t_ccmp = 0;
	tsp->t_clar.r_o.p_x = 0;
	tsp->t_clar.r_c.p_x = hwdp->fg_scm1.s_x;
	tsp->t_clar.r_o.p_y = 0;
	tsp->t_clar.r_c.p_y = hwdp->fg_scm1.s_y;
	tsp->t_opm = OPM_RPL;
	tsp->t_opclr = OPM_RPL | COL_01;
	tsp->t_andclr = OPM_AND | COL_01;
	tsp->t_psp.p_x = 0;
	tsp->t_psp.p_y = 0;
	tsp->t_pep.p_x = PRAMWIDTH - 1;
	tsp->t_pep.p_y = PRAMHEIGHT - 1;
	tsp->t_cpp.p_x = 0;
	tsp->t_cpp.p_y = 0;
	tsp->t_prc0 = Ptncoord(0, 0);
	tsp->t_prc1 = Ptncoord(0, 0);
	tsp->t_prc2 = Ptncoord(PRAMWIDTH - 1, PRAMHEIGHT - 1);
	tsp->t_sdptn = SD_RU;
	tsp->t_stat = NOSYMB;
	i = PRAMHEIGHT;
	wp = &tsp->t_pattrn[0];
	do {
		*wp++ = ~0;
	} while (--i > 0);

	return;
}	/* end of v_init() */
