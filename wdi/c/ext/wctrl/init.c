/* init.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function initializes all necessary things for the WDI.
 * This function supposes that the global data is initialized.
 * If the global data areas are not initialized, use the v_pinit() function
 * instead.
 * If the data user parameters shall be checked, use the v_ckinit() function.
 */

#define		MAIN	/* */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_init(uhwdp)
config	*uhwdp;		/* hardware dependent data supplied by the user */
{
	Register struct	iconfig	*hwdp;	/* pointer to internal hardware dependent data */
	Register	char	*p;	/* pointer to various things */
	Register	int	tmp;	/* temporary */
	Register	int	lbsz;	/* width of long box */
	Register	int	sbsz;	/* width of short box */
	Register	int	bxoffs;	/* offset frm outer side to box */
	Register	int	tmp1;	/* temporary */
	Register	int	tmp2;	/* temporary */

	hwdp = &Gv_hw;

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
		Gv_trcol = v_trc1;
		break;

	case 2:		/* two bits per pixel */
		hwdp->fg_wwmsk = ~0x07;
		Gv_trcol = v_trc2;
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
		Gv_trcol = v_trc4;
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
		Gv_trcol = v_trc8;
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
		Gv_trcol = v_trc16;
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
	tmp = hwdp->fg_usr.cf_brdw + (DOUTBLINE + 1) + (DINBLINE + 1);
	hwdp->fg_2dlbw = 2 * tmp;
	hwdp->fg_dinbln = tmp - (DINBLINE + 1);
	hwdp->fg_bxoffs = (hwdp->fg_usr.cf_brdw - hwdp->fg_usr.cf_sbsz) / 2 + (DOUTBLINE + 1);

	/*
	 * Now do all the necessary initializations of the global data areas.
	 */
	Gv_rcnt[MAXWINS] = Gv_rtot = 1;
	p = (char *)&Gv_wp[0];
	((winpart *)p)->wp_b.r_o.p_x = 0;
	((winpart *)p)->wp_b.r_o.p_y = 0;
	((winpart *)p)->wp_b.r_c.p_x = hwdp->fg_scm1.s_x;
	((winpart *)p)->wp_b.r_c.p_y = hwdp->fg_scm1.s_y;
	Gv_wpp[MAXWINS] = (winpart *)p;
	Gv_ltow[0] = MAXWINS;
	/* Gv_wtol[MAXWINS] = 0; */

	/*
	 * Initialize the double lines border width in the 'Gv_bordat[]' array.
	 * 'tmp' contains the double lines border width here.
	 */
	p = (char *)&Gv_bordat[2];
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_right = tmp;
	((struct borddst *)p)->bd_up = tmp;
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_right = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_up = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_right = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_up = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_right = tmp;
	((struct borddst *)p)->bd_up = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_right = tmp;
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_up = tmp;
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_right = tmp;
	((struct borddst *)p)->bd_up = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_right = tmp;
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_left = tmp;
	((struct borddst *)p)->bd_up = tmp;
	((struct borddst *)p)->bd_down = tmp;
	p += sizeof(struct borddst);
	((struct borddst *)p)->bd_right = tmp;
	((struct borddst *)p)->bd_up = tmp;
	((struct borddst *)p)->bd_down = tmp;

	/*
	 * Initialize the 'Gv_boxdat[]' array (source and destination areas and
	 * sizes for the border boxes).
	 * Note that 'tmp' contains the double lines border width here.
	 */
	sbsz = hwdp->fg_usr.cf_sbsz;	/* short box width */
	lbsz = hwdp->fg_usr.cf_lbsz;	/* long box width */
	bxoffs = hwdp->fg_bxoffs;	/* offset from outer side to box */
	tmp1 = -(bxoffs + sbsz - 1);	/* offset from outer side to inner side of box */
	tmp2 = -(tmp + lbsz - 1);	/* offset from outer side to inner side of long box */
	p = (char *)&Gv_boxdat[0];

	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_clos;
	((struct boxactd *)p)->ba_size.s_x = sbsz;
	((struct boxactd *)p)->ba_size.s_y = sbsz;
	((struct boxactd *)p)->ba_offs.p_x = bxoffs;
	((struct boxactd *)p)->ba_offs.p_y = tmp1;
	p += sizeof(struct boxactd);
	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_move;
	((struct boxactd *)p)->ba_size.s_x = sbsz;
	((struct boxactd *)p)->ba_size.s_y = sbsz;
	((struct boxactd *)p)->ba_offs.p_x = tmp1;
	((struct boxactd *)p)->ba_offs.p_y = tmp1;
	p += sizeof(struct boxactd);
	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_size;
	((struct boxactd *)p)->ba_size.s_x = sbsz;
	((struct boxactd *)p)->ba_size.s_y = sbsz;
	((struct boxactd *)p)->ba_offs.p_x = tmp1;
	((struct boxactd *)p)->ba_offs.p_y = bxoffs;
	p += sizeof(struct boxactd);
	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_uscr;
	((struct boxactd *)p)->ba_size.s_x = sbsz;
	((struct boxactd *)p)->ba_size.s_y = lbsz;
	((struct boxactd *)p)->ba_offs.p_x = tmp1;
	((struct boxactd *)p)->ba_offs.p_y = tmp2;
	p += sizeof(struct boxactd);
	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_dscr;
	((struct boxactd *)p)->ba_size.s_x = sbsz;
	((struct boxactd *)p)->ba_size.s_y = lbsz;
	((struct boxactd *)p)->ba_offs.p_x = tmp1;
	((struct boxactd *)p)->ba_offs.p_y = tmp;
	p += sizeof(struct boxactd);
	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_lscr;
	((struct boxactd *)p)->ba_size.s_x = lbsz;
	((struct boxactd *)p)->ba_size.s_y = sbsz;
	((struct boxactd *)p)->ba_offs.p_x = tmp;
	((struct boxactd *)p)->ba_offs.p_y = bxoffs;
	p += sizeof(struct boxactd);
	((struct boxactd *)p)->ba_srcp = hwdp->fg_usr.cf_bxs.cf_rscr;
	((struct boxactd *)p)->ba_size.s_x = lbsz;
	((struct boxactd *)p)->ba_size.s_y = sbsz;
	((struct boxactd *)p)->ba_offs.p_x = tmp2;
	((struct boxactd *)p)->ba_offs.p_y = bxoffs;

	Gv_bgd.bd_fcol = Gv_mpd.im_fcol = (*Gv_trcol)((col_t)1);
	Gv_mpnt.pd_mpos = hwdp->fg_usr.cf_mpos;

	return;
}	/* end of v_init() */
