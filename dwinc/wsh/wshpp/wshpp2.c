/* wshpp2.c */

/*
 * This file contains the code to decode the data for the different items in
 * the window shell preprocessor - wshpp.
 */

/* 1986-08-21, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	windecod()
 *	altdecod()
 *	flgdecod()
 *	headdecod()
 *	icondecod()
 *	pntdecod()
 *	bgdecod()
 *	cmapdecod()
 *	fmapdecod()
 *	paldecod()
 *	strdecod()
 *	dirdecod()
 *	cmddecod()
 *	initdecod()
 *	menudecod()
 *	chodecod()
 *	actdecod()
 *	termdecod()
 *	envdecod()
 *	sleepdecod()
 *	fmskdecod()
 *	igndecod()
 *	ptydecod()
 *	errdecod()
 *	constdecod()
 */

#include	<dwinc.h>
#include	<adm3a.h>
#include	"../h/language.h"
#include	"../h/wsh.h"
#include	"wshpp_defs.h"
#include	"wshpp_type.h"
#include	"wshpp_glbl.h"

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * Decode data for a window (the winitm structure).
 */

windecod()
{
	Register	char	*cp;
	Register	word	flags;		/* window flags */
	Register	word	boxes;		/* border boxes flags */
	Register	word	tflags;		/* terminal flags */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	winlst	*wlp;		/* pointer to window data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();
	long			ngetsval();
	unsigned	long	ngetuval();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {

		/*
		 * Illegal or missing window label.
		 */
		dsperr(M_IMWN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the 'winlst' structure.
	 */
	wlp = (struct winlst *)allocmem(sizeof(struct winlst));
	if (glblp->wdstart == NULL) {
		glblp->wdstart = wlp;
	}
	else {
		glblp->wdcur->wl_next = wlp;
	}
	glblp->wdcur = wlp;
	wlp->wl_no = glblp->inumber;
	wlp->wl_dat.wi_fd = -1;
	wlp->wl_dat.wi_file = -1;
	flags = 0;
	boxes = 0;
	tflags = 0;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_win++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, WD_VXORG) == HIT) {
			wlp->wl_dat.wi_win.wd_vxorg = ngetsval();
		}
		else if (kwcmp(cp, WD_VYORG) == HIT) {
			wlp->wl_dat.wi_win.wd_vyorg = ngetsval();
		}
		else if (kwcmp(cp, WD_VXSZ) == HIT) {
			wlp->wl_dat.wi_win.wd_vxsz = ngetsval();
		}
		else if (kwcmp(cp, WD_VYSZ) == HIT) {
			wlp->wl_dat.wi_win.wd_vysz = ngetsval();
		}
		else if (kwcmp(cp, WD_WXORG) == HIT) {
			wlp->wl_dat.wi_win.wd_wxorg = ngetsval();
		}
		else if (kwcmp(cp, WD_WYORG) == HIT) {
			wlp->wl_dat.wi_win.wd_wyorg = ngetsval();
		}
		else if (kwcmp(cp, WD_WXSZ) == HIT) {
			wlp->wl_dat.wi_win.wd_wxsz = ngetsval();
		}
		else if (kwcmp(cp, WD_WYSZ) == HIT) {
			wlp->wl_dat.wi_win.wd_wysz = ngetsval();
		}
		else if (kwcmp(cp, WD_BBCOL) == HIT) {
			wlp->wl_dat.wi_win.wd_bbcol = ngetuval();
		}
		else if (kwcmp(cp, WD_BFCOL) == HIT) {
			wlp->wl_dat.wi_win.wd_bfcol = ngetuval();
		}
		else if (kwcmp(cp, WD_WBCOL) == HIT) {
			wlp->wl_dat.wi_win.wd_wbcol = ngetuval();
		}
		else if (kwcmp(cp, WD_WFCOL) == HIT) {
			wlp->wl_dat.wi_win.wd_wfcol = ngetuval();
		}
		else if (kwcmp(cp, WD_IMSK) == HIT) {
			wlp->wl_dat.wi_win.wd_imsk = ngetuval();
		}
		else if (kwcmp(cp, WD_BORD) == HIT) {
			wlp->wl_dat.wi_win.wd_bord = ngetsval();
		}
		else if (kwcmp(cp, WD_SYMB) == HIT) {
			wlp->wl_dat.wi_win.wd_symb = ngetsval();
		}
		else if (kwcmp(cp, WD_TTYP) == HIT) {
			wlp->wl_dat.wi_win.wd_ttyp = ngetsval();
		}
		else if (kwcmp(cp, WD_CLSIG) == HIT) {
			wlp->wl_dat.wi_win.wd_clsig = ngetsval();
		}
		else if (kwcmp(cp, WD_CHSIG) == HIT) {
			wlp->wl_dat.wi_win.wd_chsig = ngetsval();
		}
		else if (kwcmp(cp, WD_TSIG) == HIT) {
			wlp->wl_dat.wi_win.wd_tsig = ngetsval();
		}
		else if (kwcmp(cp, WD_NTSIG) == HIT) {
			wlp->wl_dat.wi_win.wd_ntsig = ngetsval();
		}
		else if (kwcmp(cp, WB_HSCR) == HIT) {
			boxes |= BX_HSCR;
		}
		else if (kwcmp(cp, WB_VSCR) == HIT) {
			boxes |= BX_VSCR;
		}
		else if (kwcmp(cp, WB_CLOS) == HIT) {
			boxes |= BX_CLOS;
		}
		else if (kwcmp(cp, WB_SIZE) == HIT) {
			boxes |= BX_SIZE;
		}
		else if (kwcmp(cp, WB_MOVE) == HIT) {
			boxes |= BX_MOVE;
		}
		else if (kwcmp(cp, WF_SBMAP) == HIT) {
			flags |= W_SBMAP;
		}
		else if (kwcmp(cp, WF_STEXT) == HIT) {
			flags |= W_STEXT;
		}
		else if (kwcmp(cp, WF_TXTSZ) == HIT) {
			flags |= W_TXTSZ;
		}
		else if (kwcmp(cp, WF_LOCK) == HIT) {
			flags |= W_LOCK;
		}
		else if (kwcmp(cp, WF_NOVER) == HIT) {
			flags |= W_NOVER;
		}
		else if (kwcmp(cp, WF_NOMOVE) == HIT) {
			flags |= W_NOMOVE;
		}
		else if (kwcmp(cp, WF_ALLSCR) == HIT) {
			flags |= W_ALLSCR;
		}
		else if (kwcmp(cp, WF_SPEC) == HIT) {
			flags |= W_SPEC;
		}
		else if (kwcmp(cp, WF_IKYBRD) == HIT) {
			flags |= W_IKYBRD;
		}
		else if (kwcmp(cp, WF_IEXBF) == HIT) {
			flags |= W_IEXBF;
		}
		else if (kwcmp(cp, WF_CURON) == HIT) {
			flags |= W_CURON;
		}
		else if (kwcmp(cp, WF_BLNKON) == HIT) {
			flags |= W_BLNKON;
		}
		else if (kwcmp(cp, A3F_FDX) == HIT) {
			tflags |= A3_FDX;
		}
		else if (kwcmp(cp, A3F_CCTL) == HIT) {
			tflags |= A3_CURCTL;
		}
		else if (kwcmp(cp, A3F_ANL) == HIT) {
			tflags |= A3_AUTONL;
		}
		else if (kwcmp(cp, A3F_BEEP) == HIT) {
			tflags |= A3_BEEP;
		}
		else if (kwcmp(cp, A3F_CLRS) == HIT) {
			tflags |= A3_CLRSCR;
		}
		else if (kwcmp(cp, A3F_ADV) == HIT) {
			tflags |= A3_ADV;
		}
		else if (kwcmp(cp, A3F_LOCK) == HIT) {
			tflags |= A3_LOCK;
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			wlp->wl_dat.wi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			wlp->wl_dat.wi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* else error */
		}
	}

	wlp->wl_dat.wi_win.wd_flags = flags;		/* save the flags */
	wlp->wl_dat.wi_win.wd_box = boxes;
	wlp->wl_dat.wi_win.wd_tflgs = tflags;

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of windecod() */



/*
 * Decode data for a window alteration (the altitm structure).
 */

altdecod()
{
	Register	char	*cp;
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	altlst	*alp;		/* pointer to window alter data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();
	long			ngetsval();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {

		/*
		 * Illegal or missing window alteration label.
		 */
		dsperr(M_IMWAL);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the 'altlst' structure.
	 */
	alp = (struct altlst *)allocmem(sizeof(struct altlst));
	if (glblp->altstart == NULL) {
		glblp->altstart = alp;
	}
	else {
		glblp->altcur->al_next = alp;
	}
	glblp->altcur = alp;
	alp->al_no = glblp->inumber;
	alp->al_dat.ai_file = -1;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_alt++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, AD_VXORG) == HIT) {
			alp->al_dat.ai_alt.ad_vxorg = ngetsval();
		}
		else if (kwcmp(cp, AD_VYORG) == HIT) {
			alp->al_dat.ai_alt.ad_vyorg = ngetsval();
		}
		else if (kwcmp(cp, AD_WXORG) == HIT) {
			alp->al_dat.ai_alt.ad_wxorg = ngetsval();
		}
		else if (kwcmp(cp, AD_WYORG) == HIT) {
			alp->al_dat.ai_alt.ad_wyorg = ngetsval();
		}
		else if (kwcmp(cp, AD_WXSZ) == HIT) {
			alp->al_dat.ai_alt.ad_wxsz = ngetsval();
		}
		else if (kwcmp(cp, AD_WYSZ) == HIT) {
			alp->al_dat.ai_alt.ad_wysz = ngetsval();
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			alp->al_dat.ai_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			alp->al_dat.ai_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* else error */
		}
	}

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of altdecod() */



/*
 * Decode data for new flags (the flagitm structure).
 */

flgdecod()
{
	Register	char	*cp;
	Register	word	flags;		/* new window flags */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	flaglst	*flp;		/* pointer to flags data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {

		/*
		 * Illegal or missing flags label.
		 */
		dsperr(M_IMFN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the 'flaglst' structure.
	 */
	flp = (struct flaglst *)allocmem(sizeof(struct flaglst));
	if (glblp->flgstart == NULL) {
		glblp->flgstart = flp;
	}
	else {
		glblp->flgcur->fl_next = flp;
	}
	glblp->flgcur = flp;
	flp->fl_no = glblp->inumber;		/* the flags number */
	flp->fl_dat.fi_file = -1;
	flags = 0;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_flg++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, FF_LOCK) == HIT) {
			flags |= W_LOCK;
		}
		else if (kwcmp(cp, FF_NOVER) == HIT) {
			flags |= W_NOVER;
		}
		else if (kwcmp(cp, FF_NOMOVE) == HIT) {
			flags |= W_NOMOVE;
		}
		else if (kwcmp(cp, FF_ALLSCR) == HIT) {
			flags |= W_ALLSCR;
		}
		else if (kwcmp(cp, FF_IKYBRD) == HIT) {
			flags |= W_IKYBRD;
		}
		else if (kwcmp(cp, FF_CURON) == HIT) {
			flags |= W_CURON;
		}
		else if (kwcmp(cp, FF_BLNKON) == HIT) {
			flags |= W_BLNKON;
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			flp->fl_dat.fi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			flp->fl_dat.fi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;
		}
	}

	flp->fl_dat.fi_flg.fl_flags = flags;		/* save the flags */

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of flgdecod() */



/*
 * Decode data for a header (the headitm structure).
 */

headdecod()
{
	Register	char	*cp;
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	headlst	*hlp;		/* pointer to header data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();
	long			ngetsval();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {

		/*
		 * Illegal or missing header label.
		 */
		dsperr(M_IMHN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the 'headlst' structure.
	 */
	hlp = (struct headlst *)allocmem(sizeof(struct headlst));
	if (glblp->hdstart == NULL) {
		glblp->hdstart = hlp;
	}
	else {
		glblp->hdcur->hl_next = hlp;
	}
	glblp->hdcur = hlp;
	hlp->hl_no = glblp->inumber;
	hlp->hl_dat.hi_file = -1;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_head++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, HD_STR) == HIT) {
			getlstr(&hlp->hl_dat.hi_hd.hd_str[0], HDRSIZE);
		}
		else if (kwcmp(cp, HD_SGN) == HIT) {
			hlp->hl_dat.hi_hd.hd_sgn = ngetsval();
		}
		else if (kwcmp(cp, HF_INVHD) == HIT) {
			hlp->hl_dat.hi_hd.hd_flags |= H_INVHD;
		}
		else if (kwcmp(cp, HF_INVTOP) == HIT) {
			hlp->hl_dat.hi_hd.hd_flags |= H_INVTOP;
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			hlp->hl_dat.hi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			hlp->hl_dat.hi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;		/* error */
		}
	}

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of headdecod() */



/*
 * Decode data for an icon (the icondat structure).
 */

icondecod()
{
	Register	char	*cp;
	Register	word	flags;		/* icon flags */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	iconlst	*ilp;		/* pointer to icon data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();
	long			ngetsval();
	unsigned	long	ngetuval();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {

		/*
		 * Illegal or missing icon label.
		 */
		dsperr(M_IMIN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the 'iconlst' structure.
	 */
	ilp = (struct iconlst *)allocmem(sizeof(struct iconlst));
	if (glblp->icstart == NULL) {
		glblp->icstart = ilp;
	}
	else {
		glblp->iccur->il_next = ilp;
	}
	glblp->iccur = ilp;
	ilp->il_no = glblp->inumber;	/* the icon number */
	ilp->il_dat.ii_file = -1;
	flags = 0;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_icon++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, ID_XORG) == HIT) {
			ilp->il_dat.ii_ic.id_xorg = ngetsval();
		}
		else if (kwcmp(cp, ID_YORG) == HIT) {
			ilp->il_dat.ii_ic.id_yorg = ngetsval();
		}
		else if (kwcmp(cp, ID_XSZ) == HIT) {
			ilp->il_dat.ii_ic.id_xsz = ngetsval();
		}
		else if (kwcmp(cp, ID_YSZ) == HIT) {
			ilp->il_dat.ii_ic.id_ysz = ngetsval();
		}
		else if (kwcmp(cp, ID_SEQ) == HIT) {
			getlstr(&ilp->il_dat.ii_ic.id_seq[0], ISEQLEN);
		}
		else if (kwcmp(cp, ID_IMSK) == HIT) {
			ilp->il_dat.ii_ic.id_imsk = ngetuval();
		}
		else if (kwcmp(cp, IF_BEGIN) == HIT) {
			flags |= I_BEGIN;
		}
		else if (kwcmp(cp, IF_END) == HIT) {
			flags |= I_END;
		}
		else if (kwcmp(cp, IF_IEXBF) == HIT) {
			flags |= I_IEXBF;
		}
		else if (kwcmp(cp, IF_ENTER) == HIT) {
			flags |= I_ENTER;
		}
		else if (kwcmp(cp, IF_LEAVE) == HIT) {
			flags |= I_LEAVE;
		}
		else if (kwcmp(cp, IF_RQST) == HIT) {
			flags |= I_RQST;
		}
		else if (kwcmp(cp, IF_SETCK) == HIT) {
			flags |= I_SETCK;
		}
		else if (kwcmp(cp, IF_LZERO) == HIT) {
			flags |= I_LZERO;
		}
		else if (kwcmp(cp, IF_TXTSZ) == HIT) {
			flags |= I_TXTSZ;
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			ilp->il_dat.ii_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			ilp->il_dat.ii_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* error */
		}
	}
	ilp->il_dat.ii_ic.id_flags = flags;		/* save the flags */

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of icondecod() */



/*
 * Decode mouse pointer data.
 */

pntdecod()
{
	Register	char	*cp;
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	pntlst	*plp;		/* pointer to mouse pointer data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();
	long			ngetsval();
	unsigned	long	ngetuval();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMPN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the 'pntlst' structure.
	 */
	plp = (struct pntlst *)allocmem(sizeof(struct pntlst));
	if (glblp->pntstart == NULL) {
		glblp->pntstart = plp;
	}
	else {
		glblp->pntcur->pl_next = plp;
	}
	glblp->pntcur = plp;
	plp->pl_no = glblp->inumber;		/* the mouse pointer number */
	plp->pl_dat.pi_file = -1;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_pnt++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, MD_XSZ) == HIT) {
			plp->pl_dat.pi_pnt.md_xsz = ngetsval();
		}
		else if (kwcmp(cp, MD_YSZ) == HIT) {
			plp->pl_dat.pi_pnt.md_ysz = ngetsval();
		}
		else if (kwcmp(cp, MD_XPNT) == HIT) {
			plp->pl_dat.pi_pnt.md_xpnt = ngetsval();
		}
		else if (kwcmp(cp, MD_YPNT) == HIT) {
			plp->pl_dat.pi_pnt.md_ypnt = ngetsval();
		}
		else if (kwcmp(cp, MD_BG) == HIT) {
			getmdword(&plp->pl_dat.pi_pnt.md_bg[0], 32);
		}
		else if (kwcmp(cp, MD_FG) == HIT) {
			getmdword(&plp->pl_dat.pi_pnt.md_fg[0], 32);
		}
		else if (kwcmp(cp, MD_BCOL) == HIT) {
			plp->pl_dat.pi_pnt.md_bcol = ngetuval();
		}
		else if (kwcmp(cp, MD_FCOL) == HIT) {
			plp->pl_dat.pi_pnt.md_fcol = ngetuval();
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			plp->pl_dat.pi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			plp->pl_dat.pi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* error */
		}
	}

	/*
	 * Check if everything is ok.
	 */
	ckifok();

	return;
}	/* end of pntdecod() */



/*
 * Decode background pattern data.
 */

bgdecod()
{
	Register	char	*cp;
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	bgndlst	*blp;		/* pointer to background data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();
	unsigned	long	ngetuval();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMBGN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the background pattern.
	 */
	blp = (struct bgndlst *)allocmem(sizeof(struct bgndlst));
	if (glblp->bgstart == NULL) {
		glblp->bgstart = blp;
	}
	else {
		glblp->bgcur->bl_next = blp;
	}
	glblp->bgcur = blp;
	blp->bl_no = glblp->inumber;
	blp->bl_dat.bi_file = -1;
	glblp->tmperr = NO;
	cp = &kwbuf[0];
	Filehead.wh_bg++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, BG_BCOL) == HIT) {
			blp->bl_dat.bi_bg.bg_bcol = ngetuval();
		}
		else if (kwcmp(cp, BG_FCOL) == HIT) {
			blp->bl_dat.bi_bg.bg_fcol = ngetuval();
		}
		else if (kwcmp(cp, BG_CCOL) == HIT) {
			blp->bl_dat.bi_bg.bg_ccol = ngetuval();
		}
		else if (kwcmp(cp, BG_PTN) == HIT) {
			getmword(&blp->bl_dat.bi_bg.bg_ptn[0], 16);
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			blp->bl_dat.bi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			blp->bl_dat.bi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* error */
		}
	}

	/*
	 * Check if everything went ok.
	 */
	ckifok();

	return;
}	/* end of bgdecod() */



/*
 * Decode colour map table data.
 */

cmapdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	cmaplst	*clp;		/* pointer to colour map table data */
	Register	char	*cp;
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMCML);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the colour map table.
	 */
	clp = (struct cmaplst *)allocmem(sizeof(struct cmaplst));
	if (glblp->cmapstart == NULL) {
		glblp->cmapstart = clp;
	}
	else {
		glblp->cmapcur->cl_next = clp;
	}
	glblp->cmapcur = clp;
	clp->cl_no = glblp->inumber;
	clp->cl_dat.ci_file = -1;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_cmap++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, CM_TBL) == HIT) {
			getmword((word *)&clp->cl_dat.ci_map.cm_tbl[0], CMAPSZ);
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			clp->cl_dat.ci_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			clp->cl_dat.ci_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* error */
		}
	}

	/*
	 * Check if everything went ok.
	 */
	ckifok();

	return;
}	/* end of cmapdecod() */



/*
 * Decode font map table data.
 */

fmapdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	fmaplst	*flp;		/* pointer to font map table data */
	Register	char	*cp;
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMFML);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the font map table.
	 */
	flp = (struct fmaplst *)allocmem(sizeof(struct fmaplst));
	if (glblp->fmapstart == NULL) {
		glblp->fmapstart = flp;
	}
	else {
		glblp->fmapcur->fl_next = flp;
	}
	glblp->fmapcur = flp;
	flp->fl_no = glblp->inumber;
	flp->fl_dat.fi_file = -1;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_fmap++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, FM_TBL) == HIT) {
			getmshort(&flp->fl_dat.fi_map.fm_tbl[0], 2 * FMAPSZ);
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			flp->fl_dat.fi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			flp->fl_dat.fi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* error */
		}
	}

	/*
	 * Check if everything went ok.
	 */
	ckifok();

	return;
}	/* end of fmapdecod() */



/*
 * Decode palette table data.
 */

paldecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	pallst	*plp;		/* pointer to palette table data */
	Register	char	*cp;
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMPALL);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the palette table.
	 */
	plp = (struct pallst *)allocmem(sizeof(struct pallst));
	if (glblp->palstart == NULL) {
		glblp->palstart = plp;
	}
	else {
		glblp->palcur->pl_next = plp;
	}
	glblp->palcur = plp;
	plp->pl_no = glblp->inumber;
	plp->pl_dat.pi_file = -1;
	cp = &kwbuf[0];
	glblp->tmperr = NO;
	Filehead.wh_pal++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(cp) == OK) {
		if (kwcmp(cp, PL_TBL) == HIT) {
			getmbyte(&plp->pl_dat.pi_tbl[0], 3 * 256);
		}
		else if (kwcmp(cp, FILEKW) == HIT) {
			plp->pl_dat.pi_file = getdfn();
		}
		else if (kwcmp(cp, IGNRKW) == HIT) {
			plp->pl_dat.pi_flags |= FD_ONLY;
		}
		else {
			glblp->tmperr = YES;	/* error */
		}
	}

	/*
	 * Check if everything went ok.
	 */
	ckifok();

	return;
}	/* end of paldecod() */



/*
 * Decode a string.
 */

strdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	strlst	*slp;		/* pointer to string data */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {

		/*
		 * Illegal or missing string label.
		 */
		dsperr(M_IMSN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the string data structure.
	 */
	slp = (struct strlst *)allocmem(sizeof(struct strlst));
	if (glblp->strstart == NULL) {
		glblp->strstart = slp;
	}
	else {
		glblp->strcur->sl_next = slp;
	}
	glblp->strcur = slp;
	slp->sl_no = glblp->inumber;		/* the string number */
	glblp->tmperr = NO;
	slp->sl_ind = getstr();

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of strdecod() */



/*
 * Decode data for a pathname.
 */

dirdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	dirlst	*dlp;		/* pointer to pathname data structure */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMDN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the pathname data structure.
	 */
	dlp = (struct dirlst *)allocmem(sizeof(struct dirlst));
	if (glblp->dirstart == NULL) {
		glblp->dirstart = dlp;
	}
	else {
		glblp->dircur->dl_next = dlp;
	}
	glblp->dircur = dlp;
	dlp->dl_no = glblp->inumber;		/* the directory number */
	glblp->tmperr = NO;
	dlp->dl_ind = getstr();

	/*
	 * Check if it is ok.
	 */
	ckifok();

	return;
}	/* end of dirdecod() */



/*
 * Decode a command.
 */

cmddecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	cmdlst	*clp;		/* pointer to command data */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMCN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the command data structure.
	 */
	clp = (struct cmdlst *)allocmem(sizeof(struct cmdlst));
	if (glblp->cmdstart == NULL) {
		glblp->cmdstart = clp;
	}
	else {
		glblp->cmdcur->cl_next = clp;
	}
	glblp->cmdcur = clp;
	clp->cl_no = glblp->inumber;		/* the command number */
	glblp->tmperr = NO;
	clp->cl_ind = getmstr();

	/*
	 * Check if ok.
	 */
	ckifok();

	return;
}	/* end of cmddecod() */



/*
 * Decode initialization data.
 */

initdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	int	act;		/* action code */
	Register	int	code;		/* code in action list */
	Register	int	menus;		/* to count menu references */
	Register	int	lastact;	/* to remember last action in list */

	glblp = &Glbl;
	if (glblp->lblflag != NO) {
		dsperr(M_INNA);
		goto error;
	}
	if (Filehead.wh_init >= 0) {
		dsperr(M_MID);
		goto error;
	}
	Filehead.wh_init = Filehead.wh_alsz;

	/*
	 * Now process the init data.
	 */
	menus = 0;
	while ((act = nextact()) != EOLN && act != EOFILE) {
		lastact = act;

		switch (act) {

		case PNT_ITM:		/* mouse pointer */
			if (glblp->lblflag != YES) {
				dsperr(M_IMPN);
				goto error;
			}
			code = AL_PNT;
			break;

		case BG_ITM:		/* background pattern */
			if (glblp->lblflag != YES) {
				dsperr(M_IMBGN);
				goto error;
			}
			code = AL_BG;
			break;

		case DIR_ITM:		/* change directory for wsh */
			if (glblp->lblflag != YES) {
				dsperr(M_IMDN);
				goto error;
			}
			code = AL_DIR;
			break;

		case TERM_ITM:		/* terminal window */
			if (glblp->lblflag != YES) {
				dsperr(M_IMTERM);
				goto error;
			}
			code = AL_TERM;
			break;

		case MENU_ITM:		/* menu */
			if (glblp->lblflag != YES) {
				dsperr(M_IMMN);
				goto error;
			}
			code = AL_MENU;
			menus++;
			break;

		case ERR_ITM:		/* error action */
			if (glblp->lblflag != YES) {
				dsperr(M_IMERRL);
				goto error;
			}
			code = AL_ERROR;
			break;

		default:		/* error */
			illsyntax();
			goto error;
		}

		/*
		 * Add the action to the action list.
		 */
		putaction(code, glblp->inumber);
	}

	/*
	 * Mark the end of the action list.
	 */
	putaction(AL_END, 0);

	if (menus == 0) {
		actwarn(INIT_ITM, M_ACT2, -1);	/* no menu specified */
		glblp->errflag = YES;
	}
	else if (menus > 1) {
		actwarn(INIT_ITM, M_ACT3, -1);	/* multiple menus specified */
	}
	else if (lastact != MENU_ITM) {
		actwarn(INIT_ITM, M_ACT1, -1);	/* not menu reference at the end */
	}

	return;

error:
	skipeoln();
	return;
}	/* end of initdecod() */



/*
 * Decode menu data.
 */

menudecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	menulst	*mlp;		/* pointer to menu data */
	Register	int	act;		/* action code */
	Register	int	choices;	/* used to count choices */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMMN);
		goto error;
	}

	/*
	 * Allocate memory for the 'menulst' structure.
	 */
	mlp = (struct menulst *)allocmem(sizeof(struct menulst));
	if (glblp->menustart == NULL) {
		glblp->menustart = mlp;
	}
	else {
		glblp->menucur->ml_next = mlp;
	}
	glblp->menucur = mlp;
	mlp->ml_no = glblp->inumber;		/* the menu number */
	mlp->ml_dat.mi_list = Filehead.wh_alsz;
	mlp->ml_dat.mi_win = -1;	/* mark as undefined */
	mlp->ml_dat.mi_hd = -1;
	mlp->ml_dat.mi_pnt = -1;
	mlp->ml_dat.mi_act = -1;
	Filehead.wh_menu++;

	/*
	 * Now process the menu data.
	 */
	choices = 0;
	while ((act = nextact()) != EOLN && act != EOFILE) {
		switch (act) {

		case WIN_ITM:		/* window */
			if (glblp->lblflag != YES) {
				dsperr(M_IMWN);
				goto error;
			}
			if (mlp->ml_dat.mi_win >= 0) {
				dsperr(M_MULWIN);
				goto error;
			}
			mlp->ml_dat.mi_win = glblp->inumber;
			break;

		case HEAD_ITM:		/* window header */
			if (glblp->lblflag != YES) {
				dsperr(M_IMHN);
				goto error;
			}
			if (mlp->ml_dat.mi_hd >= 0) {
				dsperr(M_MULHD);
				goto error;
			}
			mlp->ml_dat.mi_hd = glblp->inumber;
			break;

		case PNT_ITM:		/* mouse pointer */
			if (glblp->lblflag != YES) {
				dsperr(M_IMPN);
				goto error;
			}
			if (mlp->ml_dat.mi_pnt >= 0) {
				dsperr(M_MPNT);
				goto error;
			}
			mlp->ml_dat.mi_pnt = glblp->inumber;
			break;

		case STR_ITM:		/* a string */
			if (glblp->lblflag != YES) {
				dsperr(M_IMSN);
				goto error;
			}

			/*
			 * Save the string in the action list.
			 */
			putaction(AL_STRING, glblp->inumber);
			break;

		case ACT_ITM:		/* action list */
			if (glblp->lblflag != YES) {
				dsperr(M_IMAN);
				goto error;
			}
			if (mlp->ml_dat.mi_act >= 0) {
				dsperr(M_MULAC);
				goto error;
			}
			mlp->ml_dat.mi_act = glblp->inumber;
			break;

		case CHO_ITM:		/* a choice */
			if (glblp->lblflag != YES) {
				dsperr(M_IMCHN);
				goto error;
			}

			/*
			 * Save the choice in the action list.
			 */
			putaction(AL_CHOICE, glblp->inumber);
			choices++;
			break;

		default:		/* error */
			illsyntax();
			goto error;
		}
	}

	/*
	 * Mark the end of the strings and choices list.
	 */
	putaction(AL_END, 0);

	if (mlp->ml_dat.mi_win < 0) {
		nspecmsg(WIN_ITM, MENU_ITM, mlp->ml_no);	/* no window */
	}
	if (choices == 0 && mlp->ml_dat.mi_act < 0) {
		nspecmsg(CHO_ITM, MENU_ITM, mlp->ml_no);	/* no choice */
	}
	else if (choices > 0 && mlp->ml_dat.mi_act >= 0) {
		bcaamsg(mlp->ml_no);				/* both choices and action */
	}

	return;

error:
	skipeoln();
	return;
}	/* end of menudecod() */



/*
 * Decode choice data.
 */

chodecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	cholst	*clp;		/* pointer to choice data */
	Register	int	act;		/* action code */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMCHN);
		goto error;
	}

	/*
	 * Allocate memory for the 'cholst' structure.
	 */
	clp = (struct cholst *)allocmem(sizeof(struct cholst));
	if (glblp->chostart == NULL) {
		glblp->chostart = clp;
	}
	else {
		glblp->chocur->cl_next = clp;
	}
	glblp->chocur = clp;
	clp->cl_no = glblp->inumber;	/* the choice number */
	clp->cl_dat.ci_icon = -1;	/* mark as undefined */
	clp->cl_dat.ci_act = -1;
	Filehead.wh_cho++;

	/*
	 * Now process the choice data.
	 */
	while ((act = nextact()) != EOLN && act != EOFILE) {
		switch (act) {

		case ICON_ITM:			/* icon */
			if (glblp->lblflag != YES) {
				dsperr(M_IMIN);
				goto error;
			}
			if (clp->cl_dat.ci_icon >= 0) {
				dsperr(M_MULIC);
				goto error;
			}
			clp->cl_dat.ci_icon = glblp->inumber;
			break;

		case ACT_ITM:			/* action */
			if (glblp->lblflag != YES) {
				dsperr(M_IMAN);
				goto error;
			}
			if (clp->cl_dat.ci_act >= 0) {
				dsperr(M_MULAC);
				goto error;
			}
			clp->cl_dat.ci_act = glblp->inumber;
			break;

		default:			/* error */
			illsyntax();
			goto error;
		}
	}

	if (clp->cl_dat.ci_icon < 0) {
		nspecmsg(ICON_ITM, CHO_ITM, clp->cl_no);	/* no icon */
	}
	if (clp->cl_dat.ci_act < 0) {
		nspecmsg(ACT_ITM, CHO_ITM, clp->cl_no);		/* no choice */
	}

	return;

error:
	skipeoln();
	return;
}	/* end of chodecod() */



/*
 * Decode an action list.
 */

actdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	actlst	*alp;		/* pointer to action data */
	Register	int	act;		/* action code */
	Register	int	code;		/* code used in action list */
	Register	int	menus;		/* used to count menus */
	Register	int	lastact;	/* to remember last action */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMACTN);
		goto error;
	}

	/*
	 * Allocate memory for the actdat structure.
	 */
	alp = (struct actlst *)allocmem(sizeof(struct actlst));
	if (glblp->actstart == NULL) {
		glblp->actstart = alp;
	}
	else {
		glblp->actcur->al_next = alp;
	}
	glblp->actcur = alp;
	alp->al_no = glblp->inumber;		/* action number */
	alp->al_ind = Filehead.wh_alsz;

	/*
	 * Now process the action data.
	 */
	menus = 0;
	while ((act = nextact()) != EOLN && act != EOFILE) {
		lastact = act;

		switch (act) {

		case CLOS_ITM:		/* close window */
			if (glblp->lblflag != NO) {
				dsperr(M_CNNA);
				goto error;
			}
			code = AL_CLOSE;
			break;

		case FLG_ITM:		/* window flags */
			if (glblp->lblflag != YES) {
				dsperr(M_IMFN);
				goto error;
			}
			code = AL_FLAGS;
			break;

		case ALT_ITM:		/* alter menu window */
			if (glblp->lblflag != YES) {
				dsperr(M_IMWAL);
				goto error;
			}
			code = AL_ALTER;
			break;

		case REST_ITM:		/* restore screen */
			if (glblp->lblflag != NO) {
				dsperr(M_RNNA);
				goto error;
			}
			code = AL_RESTORE;
			break;

		case TOP_ITM:		/* move to top level */
			if (glblp->lblflag != NO) {
				dsperr(M_TOPNA);
				goto error;
			}
			code = AL_TOP;
			break;

		case PNT_ITM:		/* set up new mouse pointer */
			if (glblp->lblflag != YES) {
				dsperr(M_IMPN);
				goto error;
			}
			code = AL_PNT;
			break;

		case BG_ITM:		/* alter background pattern */
			if (glblp->lblflag != YES) {
				dsperr(M_IMBGN);
				goto error;
			}
			code = AL_BG;
			break;

		case LOUT_ITM:		/* log out */
			if (glblp->lblflag != NO) {
				dsperr(M_LOUTNA);
				goto error;
			}
			code = AL_LOGOUT;
			break;

		case DIR_ITM:		/* change directory for wsh */
			if (glblp->lblflag != YES) {
				dsperr(M_IMDN);
				goto error;
			}
			code = AL_DIR;
			break;

		case TERM_ITM:		/* terminal window */
			if (glblp->lblflag != YES) {
				dsperr(M_IMTERM);
				goto error;
			}
			code = AL_TERM;
			break;

		case MENU_ITM:
			if (glblp->lblflag != YES) {
				dsperr(M_IMMN);
				goto error;
			}
			code = AL_MENU;
			menus++;
			break;

		case SLP_ITM:		/* sleep */
			if (glblp->lblflag != YES) {
				dsperr(M_IMSLPL);
				goto error;
			}
			code = AL_SLEEP;
			break;

		case ERR_ITM:		/* error action */
			if (glblp->lblflag != YES) {
				dsperr(M_IMERRL);
				goto error;
			}
			code = AL_ERROR;
			break;

		default:		/* error */
			illsyntax();
			goto error;
		}

		/*
		 * Add the action to the action list.
		 */
		putaction(code, glblp->inumber);
	}

	/*
	 * Terminate the action list.
	 */
	putaction(AL_END, 0);

	if (menus == 0) {
		actwarn(ACT_ITM, M_ACT2, alp->al_no);	/* no menu */
		glblp->errflag = YES;
	}
	else if (menus > 1) {
		actwarn(ACT_ITM, M_ACT3, alp->al_no);	/* multiple menus */
	}
	else if (lastact != MENU_ITM) {
		actwarn(ACT_ITM, M_ACT1, alp->al_no);	/* no menu at the end */
	}

	return;

error:
	skipeoln();
	return;
}	/* end of actdecod() */



/*
 * Decode terminal data.
 */

termdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	termlst	*tlp;		/* pointer to terminal data */
	Register	int	act;		/* action code */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMTERM);
		goto error;
	}

	/*
	 * Allocate memory for the 'termlst' structure.
	 */
	tlp = (struct termlst *)allocmem(sizeof(struct termlst));
	if (glblp->termstart == NULL) {
		glblp->termstart = tlp;
	}
	else {
		glblp->termcur->tl_next = tlp;
	}
	glblp->termcur = tlp;
	tlp->tl_no = glblp->inumber;	/* the terminal window number */
	tlp->tl_dat.ti_list = Filehead.wh_alsz;
	tlp->tl_dat.ti_win = -1;	/* mark as undefined */
	tlp->tl_dat.ti_hd = -1;
	tlp->tl_dat.ti_mp = -1;
	tlp->tl_dat.ti_cmap = -1;
	tlp->tl_dat.ti_fmap = -1;
	tlp->tl_dat.ti_pal = -1;
	tlp->tl_dat.ti_dir = -1;
	tlp->tl_dat.ti_cmd = -1;
	tlp->tl_dat.ti_ign = -1;
	Filehead.wh_term++;

	/*
	 * Now process the terminal data.
	 */
	while ((act = nextact()) != EOLN && act != EOFILE) {
		switch (act) {

		case WIN_ITM:		/* window */
			if (glblp->lblflag != YES) {
				dsperr(M_IMWN);
				goto error;
			}
			if (tlp->tl_dat.ti_win >= 0) {
				dsperr(M_MULWIN);
				goto error;
			}
			tlp->tl_dat.ti_win = glblp->inumber;
			break;

		case HEAD_ITM:		/* window header */
			if (glblp->lblflag != YES) {
				dsperr(M_IMHN);
				goto error;
			}
			if (tlp->tl_dat.ti_hd >= 0) {
				dsperr(M_MULHD);
				goto error;
			}
			tlp->tl_dat.ti_hd = glblp->inumber;
			break;

		case PNT_ITM:		/* mouse pointer */
			if (glblp->lblflag != YES) {
				dsperr(M_IMPN);
				goto error;
			}
			if (tlp->tl_dat.ti_mp >= 0) {
				dsperr(M_MPNT);
				goto error;
			}
			tlp->tl_dat.ti_mp = glblp->inumber;
			break;

		case CMAP_ITM:		/* colour map table */
			if (glblp->lblflag != YES) {
				dsperr(M_IMCML);
				goto error;
			}
			if (tlp->tl_dat.ti_cmap >= 0) {
				dsperr(M_MCMT);
				goto error;
			}
			tlp->tl_dat.ti_cmap = glblp->inumber;
			break;

		case FMAP_ITM:		/* font map table */
			if (glblp->lblflag != YES) {
				dsperr(M_IMFML);
				goto error;
			}
			if (tlp->tl_dat.ti_fmap >= 0) {
				dsperr(M_MFMT);
				goto error;
			}
			tlp->tl_dat.ti_fmap = glblp->inumber;
			break;

		case PAL_ITM:		/* palette table */
			if (glblp->lblflag != YES) {
				dsperr(M_IMPALL);
				goto error;
			}
			if (tlp->tl_dat.ti_pal >= 0) {
				dsperr(M_MPAL);
				goto error;
			}
			tlp->tl_dat.ti_pal = glblp->inumber;
			break;

		case DIR_ITM:		/* a pathname */
			if (glblp->lblflag != YES) {
				dsperr(M_IMDN);
				goto error;
			}
			if (tlp->tl_dat.ti_dir >= 0) {
				dsperr(M_MULDIR);
				goto error;
			}
			tlp->tl_dat.ti_dir = glblp->inumber;
			break;

		case STR_ITM:		/* a string */
			if (glblp->lblflag != YES) {
				dsperr(M_IMSN);
				goto error;
			}

			/*
			 * Add the string to the action list.
			 */
			putaction(AL_STRING, glblp->inumber);
			break;

		case ICON_ITM:		/* an icon */
			if (glblp->lblflag != YES) {
				dsperr(M_IMIN);
				goto error;
			}

			/*
			 * Add the icon to the action list.
			 */
			putaction(AL_ICON, glblp->inumber);
			break;

		case ENV_ITM:		/* environment variables */
			if (glblp->lblflag != YES) {
				dsperr(M_IMENVN);
				goto error;
			}

			/*
			 * Add the environment variable reference to the
			 * action list.
			 */
			putaction(AL_ENV, glblp->inumber);
			break;

		case SUP_ITM:		/* super channel */
			if (glblp->lblflag != NO) {
				dsperr(M_NSUPNO);
				goto error;
			}
			tlp->tl_dat.ti_flags |= TD_SUPER;
			break;

		case WAIT_ITM:		/* wait for the command to finish */
			if (glblp->lblflag != NO) {
				dsperr(M_NWTNO);
				goto error;
			}
			tlp->tl_dat.ti_flags |= TD_WAIT;
			break;

		case CMD_ITM:		/* the command */
			if (glblp->lblflag != YES) {
				dsperr(M_IMCN);
				goto error;
			}
			if (tlp->tl_dat.ti_cmd >= 0) {
				dsperr(M_MULCMD);
				goto error;
			}
			tlp->tl_dat.ti_cmd = glblp->inumber;
			break;

		case FMSK_ITM:		/* file mask */
			if (glblp->lblflag != YES) {
				dsperr(M_IMFLML);
				goto error;
			}
			if (tlp->tl_dat.ti_flags & TD_FMSK) {
				dsperr(M_MFMSK);
				goto error;
			}
			tlp->tl_dat.ti_fmsk = glblp->inumber;
			tlp->tl_dat.ti_flags |= TD_FMSK;
			break;

		case IGN_ITM:		/* signals to ignore */
			if (glblp->lblflag != YES) {
				dsperr(M_IMIGNL);
				goto error;
			}
			if (tlp->tl_dat.ti_ign >= 0) {
				dsperr(M_MSIGN);
				goto error;
			}
			tlp->tl_dat.ti_ign = glblp->inumber;
			break;

		case PTY_ITM:		/* priority */
			if (glblp->lblflag != YES) {
				dsperr(M_IMPTYL);
				goto error;
			}
			if (tlp->tl_dat.ti_flags & TD_PTY) {
				dsperr(M_MULPTY);
				goto error;
			}
			tlp->tl_dat.ti_pty = glblp->inumber;
			tlp->tl_dat.ti_flags |= TD_PTY;
			break;

		case LOG_ITM:		/* log window */
			if (glblp->lblflag != NO) {
				dsperr(M_NLOGNO);
				goto error;
			}
			tlp->tl_dat.ti_flags |= TD_WLOG;
			break;

		default:
			illsyntax();
			goto error;
		}
	}

	/*
	 * Terminate the action list with strings, environments, and icons.
	 */
	putaction(AL_END, 0);

	if (tlp->tl_dat.ti_cmd < 0) {
		nspecmsg(CMD_ITM, TERM_ITM, tlp->tl_no);	/* no command */
	}

	return;

error:
	skipeoln();
	return;
}	/* end of termdecod() */



/*
 * Decode a list of environment variables.
 */

envdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	envlst	*elp;		/* pointer to environment data */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMENVN);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the environment data structure.
	 */
	elp = (struct envlst *)allocmem(sizeof(struct envlst));
	if (glblp->envstart == NULL) {
		glblp->envstart = elp;
	}
	else {
		glblp->envcur->el_next = elp;
	}
	glblp->envcur = elp;
	elp->el_no = glblp->inumber;
	glblp->tmperr = NO;
	elp->el_ind = getmstr();

	/*
	 * Check if ok.
	 */
	ckifok();

	return;
}	/* end of envdecod() */



/*
 * Decode a sleep data action.
 */

sleepdecod()
{
	Register struct globals	*glblp;		/* pointer to global variables */
	Register struct	slplst	*slp;		/* pointer to sleep data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMSLPL);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the sleep data structure.
	 */
	slp = (struct slplst *)allocmem(sizeof(struct slplst));
	if (glblp->slpstart == NULL) {
		glblp->slpstart = slp;
	}
	else {
		glblp->slpcur->sl_next = slp;
	}
	glblp->slpcur = slp;
	slp->sl_no = glblp->inumber;
	glblp->tmperr = NO;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(&kwbuf[0]) == OK) {
		if (kwcmp(&kwbuf[0], SL_TIME) == HIT) {
			slp->sl_time = ngetsval();
		}
		else {
			glblp->tmperr = YES;
		}
	}

	/*
	 * Check if OK.
	 */
	ckifok();

	return;
}	/* end of sleepdecod() */



/*
 * Decode a filemask data action.
 */

fmskdecod()
{
	Register struct globals	*glblp;		/* pointer to global variables */
	Register struct	fmsklst	*flp;		/* pointer to filemask data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMFLML);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the filemask data structure.
	 */
	flp = (struct fmsklst *)allocmem(sizeof(struct fmsklst));
	if (glblp->fmskstart == NULL) {
		glblp->fmskstart = flp;
	}
	else {
		glblp->fmskcur->fl_next = flp;
	}
	glblp->fmskcur = flp;
	flp->fl_no = glblp->inumber;
	glblp->tmperr = NO;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(&kwbuf[0]) == OK) {
		if (kwcmp(&kwbuf[0], FM_MASK) == HIT) {
			flp->fl_mask = ngetsval();
		}
		else {
			glblp->tmperr = YES;
		}
	}

	/*
	 * Check if OK.
	 */
	ckifok();

	return;
}	/* end of fmskdecod() */



/*
 * Decode a ignore data action.
 */

igndecod()
{
	Register struct globals	*glblp;		/* pointer to global variables */
	Register struct	ignlst	*ilp;		/* pointer to ignore data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMIGNL);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the ignore data structure.
	 */
	ilp = (struct ignlst *)allocmem(sizeof(struct ignlst));
	if (glblp->ignstart == NULL) {
		glblp->ignstart = ilp;
	}
	else {
		glblp->igncur->il_next = ilp;
	}
	glblp->igncur = ilp;
	ilp->il_no = glblp->inumber;
	glblp->tmperr = NO;
	Filehead.wh_ign++;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(&kwbuf[0]) == OK) {
		if (kwcmp(&kwbuf[0], IS_SIGN) == HIT) {
			getmshort(&ilp->il_dat.si_sigs[0], SIGCNT);
		}
		else {
			glblp->tmperr = YES;
		}
	}

	/*
	 * Check if OK.
	 */
	ckifok();

	return;
}	/* end of igndecod() */



/*
 * Decode a priority data action.
 */

ptydecod()
{
	Register struct globals	*glblp;		/* pointer to global variables */
	Register struct	ptylst	*plp;		/* pointer to priority data */
	char			kwbuf[KW_LEN];	/* buffer to hold keyword */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMPTYL);
		skipeoln();
		return;
	}

	/*
	 * Allocate memory for the priority data structure.
	 */
	plp = (struct ptylst *)allocmem(sizeof(struct ptylst));
	if (glblp->ptystart == NULL) {
		glblp->ptystart = plp;
	}
	else {
		glblp->ptycur->pl_next = plp;
	}
	glblp->ptycur = plp;
	plp->pl_no = glblp->inumber;
	glblp->tmperr = NO;

	/*
	 * Now process the keywords one by one.
	 */
	while (glblp->tmperr == NO && kwcollect(&kwbuf[0]) == OK) {
		if (kwcmp(&kwbuf[0], PR_INCR) == HIT) {
			plp->pl_incr = ngetsval();
		}
		else {
			glblp->tmperr = YES;
		}
	}

	/*
	 * Check if OK.
	 */
	ckifok();

	return;
}	/* end of ptydecod() */



/*
 * Decode error action.
 */

errdecod()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	errlst	*elp;		/* pointer to error action data */
	Register	int	act;		/* action code */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->lblflag != YES) {
		dsperr(M_IMERRL);
		goto error;
	}

	/*
	 * Allocate memory for the 'errlst' structure.
	 */
	elp = (struct errlst *)allocmem(sizeof(struct errlst));
	if (glblp->errstart == NULL) {
		glblp->errstart = elp;
	}
	else {
		glblp->errcur->el_next = elp;
	}
	glblp->errcur = elp;
	elp->el_no = glblp->inumber;	/* the choice number */
	elp->el_ind = -1;		/* mark as undefined */

	/*
	 * Now process the error action data.
	 */
	while ((act = nextact()) != EOLN && act != EOFILE) {
		switch (act) {

		case ACT_ITM:			/* action */
			if (glblp->lblflag != YES) {
				dsperr(M_IMAN);
				goto error;
			}
			if (elp->el_ind >= 0) {
				dsperr(M_MULAC);
				goto error;
			}
			elp->el_ind = glblp->inumber;
			break;

		default:			/* error */
			illsyntax();
			goto error;
		}
	}

	if (elp->el_ind < 0) {
		nspecmsg(ACT_ITM, ERR_ITM, elp->el_no);		/* no action */
	}

	return;

error:
	skipeoln();
	return;
}	/* end of errdecod() */



/*
 * Decode a constant definition.
 */

constdecod()
{
	Register int	c;	/* character read from file */
	Register int	i;	/* index */
	Register long	val;	/* value of constant */
	Register int	tmp;	/* temporary */
	Register int	size;	/* current size of constant name buffer */
	Register char	*cp1;	/* used to collect constant name */
	char		*cp2;	/* used to collect constant name */
	Register char	*cp3;	/* used to collect constant name */
	Register char	*cp4;	/* used to collect constant name */
	long		getsval();
	char		*allocmem();

	/*
	 * Collect the constant name.
	 */
	i = 0;
	size = 0;
	while (((c = creadchar()) >= 'A' && c <= 'Z') || c == '_' || (i > 0 && c >= '0' && c <= '9')) {
		if (i >= size) {
			size += CONBLOCK;
			cp2 = allocmem(size);
			if (i > 0) {
				cp4 = cp2;
				cp3 = cp1;
				tmp = i;
				do {
					*cp4++ = *cp3++;
				} while (--tmp > 0);
				free(cp1);
			}
			cp1 = cp2;
		}
		*(cp1 + i++) = c;
	}
	while (c == ' ' || c == '\t') {
		c = creadchar();
	}
	if (c == EOFILE) {
		uneof();
	}
	else if (i == 0 || c != ':') {
		illsyntax();
		backchar(c);
		skipeoln();
		if (i > 0) {
			free(cp1);
		}
	}
	else {
		*(cp1 + i) = '\0';
		while ((c = creadchar()) == ' ' || c == '\t')
			;
		if (c == '\n') {

			/*
			 * "Undefine" the constant.
			 */
			cundef(cp1);
		}
		else {
			backchar(c);

			/*
			 * Decode the expression.
			 */
			val = getsval();
			while ((c = creadchar()) == ' ' || c == '\t')
				;
			if (c != '\n') {
				illsyntax();
				skipeoln();
			}
			else {
				constadd(cp1, val);
			}
		}
	}

	return;
}	/* end of constdecod() */
