/* language.h */

/*
 * This file contains definitions of strings used in a language to describe
 * windows, etc. for the Window Shell.
 */

/* 1986-08-20, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Names of different main data items.
 */
#define		D_WINDOW	"window"	/* window data */
#define		D_ALTER		"alter"		/* alter window data */
#define		D_FLAGS		"flags"		/* window flags */
#define		D_HEADER	"header"	/* window header data */
#define		D_ICON		"icon"		/* icon data */
#define		D_POINTER	"pointer"	/* mouse pointer data */
#define		D_BGROUND	"background"	/* background data */
#define		D_COLMAP	"colormap"	/* colour map table */
#define		D_FONTMAP	"fontmap"	/* font map table */
#define		D_PAL		"palette"	/* palette table */
#define		D_STRING	"string"	/* string */
#define		D_DIR		"directory"	/* directory pathname */
#define		D_CMD		"command"	/* command, file and args */
#define		D_INIT		"init"		/* on init */
#define		D_MENU		"menu"		/* menu window description */
#define		D_CHOICE	"choice"	/* icon and action */
#define		D_ACTION	"action"	/* action */
#define		D_TERM		"terminal"	/* description of a terminal */
#define		D_ENVIRON	"environ"	/* environment variables */
#define		D_SLEEP		"sleep"		/* sleep data */
#define		D_FMASK		"filemask"	/* filemask data */
#define		D_IGNORE	"ignore"	/* ignore data */
#define		D_PRIOR		"priority"	/* priority data */
#define		D_ERROR		"error"		/* error action */

/*
 * Names of different special actions.
 */
#define		A_CLOSE		"close"		/* close menu window */
#define		A_RESTORE	"restore"	/* restore screen */
#define		A_LOGOUT	"logout"	/* log out */
#define		A_SUPER		"super"		/* super channel */
#define		A_TOP		"top"		/* move to top level */
#define		A_WAIT		"wait"		/* wait for process to finish */
#define		A_LOG		"logging"	/* enable window as "log window" */

/*
 * Names of "pseudo" items.
 */
#define		P_CONST		"constant"	/* constant definition */

/*
 * Keyword used to specify the name of the file containing data.
 */
#define		FILEKW		"file"

/*
 * Keyword used to indicate that data shall be ignored if it cannot be read
 * from the specified file.
 */
#define		IGNRKW		"ignr"

/*
 * Keywords used to describe a window (the windat structure).
 */
#define		WD_VXORG	"vxor"		/* wd_vxorg */
#define		WD_VYORG	"vyor"		/* wd_vyorg */
#define		WD_VXSZ		"vxsz"		/* wd_vxsz */
#define		WD_VYSZ		"vysz"		/* wd_vysz */
#define		WD_WXORG	"wxor"		/* wd_wxorg */
#define		WD_WYORG	"wyor"		/* wd_wyorg */
#define		WD_WXSZ		"wxsz"		/* wd_wxsz */
#define		WD_WYSZ		"wysz"		/* wd_wysz */
#define		WD_BBCOL	"bbcl"		/* wd_bbcol */
#define		WD_BFCOL	"bfcl"		/* wd_bfcol */
#define		WD_WBCOL	"wbcl"		/* wd_wbcol */
#define		WD_WFCOL	"wfcl"		/* wd_wfcol */
#define		WD_IMSK		"imsk"		/* wd_imsk */
#define		WD_BORD		"bord"		/* wd_bord */
#define		WD_SYMB		"symb"		/* wd_symb */
#define		WD_TTYP		"ttyp"		/* wd_ttyp */
#define		WD_CLSIG	"clsg"		/* wd_clsig */
#define		WD_CHSIG	"chsg"		/* wd_chsig */
#define		WD_TSIG		"tpsg"		/* wd_tsig */
#define		WD_NTSIG	"ntsg"		/* wd_ntsig */

/*
 * Border box flags (the wd_box member of the structure windat).
 */
#define		WB_HSCR		"hscr"		/* BX_HSCR */
#define		WB_VSCR		"vscr"		/* BX_VSCR */
#define		WB_CLOS		"clbx"		/* BX_CLOS */
#define		WB_SIZE		"szbx"		/* BX_SIZE */
#define		WB_MOVE		"mvbx"		/* BX_MOVE */

/*
 * Window flags (the wd_flags member of the structure windat).
 */
#define		WF_SBMAP	"sbmp"		/* W_SBMAP */
#define		WF_STEXT	"stxt"		/* W_STEXT */
#define		WF_TXTSZ	"tsiz"		/* W_TXTSZ */
#define		WF_LOCK		"lock"		/* W_LOCK */
#define		WF_NOVER	"novr"		/* W_NOVER */
#define		WF_NOMOVE	"nmov"		/* W_NOMOVE */
#define		WF_ALLSCR	"alls"		/* W_ALLSCR */
#define		WF_SPEC		"spec"		/* W_SPEC */
#define		WF_IKYBRD	"ikbd"		/* W_IKYBRD */
#define		WF_IEXBF	"exbf"		/* W_IEXBF */
#define		WF_CURON	"curo"		/* W_CURON */
#define		WF_BLNKON	"blon"		/* W_BLNKON */

/*
 * ADM3-A terminal flags.
 */
#define		A3F_FDX		"afdx"		/* A3_FDX */
#define		A3F_CCTL	"acur"		/* A3_CURCTL */
#define		A3F_ANL		"aanl"		/* A3_AUTONL */
#define		A3F_BEEP	"abep"		/* A3_BEEP */
#define		A3F_CLRS	"aclr"		/* A3_CLRSCR */
#define		A3F_ADV		"aadv"		/* A3_ADV */
#define		A3F_LOCK	"alck"		/* A3_LOCK */

/*
 * Keywords used to describe a window alteration (the waltdat structure).
 */
#define		AD_VXORG	"vxor"		/* ad_vxorg */
#define		AD_VYORG	"vyor"		/* ad_vyorg */
#define		AD_WXORG	"wxor"		/* ad_wxorg */
#define		AD_WYORG	"wyor"		/* ad_wyorg */
#define		AD_WXSZ		"wxsz"		/* ad_wxsz */
#define		AD_WYSZ		"wysz"		/* ad_wysz */

/*
 * Keywords used to describe a window header (the headata structure).
 */
#define		HD_STR		"hstr"		/* hd_str[] */
#define		HD_SGN		"symb"		/* hd_sgn */

/*
 * Window Header flags (the hd_flags member of the headata structure).
 */
#define		HF_INVHD	"invh"		/* H_INVHD */
#define		HF_INVTOP	"invt"		/* H_INVTOP */

/*
 * Keywords used to describe an icon (the icondat structure).
 */
#define		ID_XORG		"xorg"		/* id_xorg */
#define		ID_YORG		"yorg"		/* id_yorg */
#define		ID_XSZ		"xsiz"		/* id_xsz */
#define		ID_YSZ		"ysiz"		/* id_ysz */
#define		ID_SEQ		"iseq"		/* id_seq[] */
#define		ID_IMSK		"imsk"		/* id_imsk */

/*
 * Icon flags (the id_flags member of the icondat structure).
 */
#define		IF_BEGIN	"mbeg"		/* I_BEGIN */
#define		IF_END		"mend"		/* I_END */
#define		IF_IEXBF	"exbf"		/* I_IEXBF */
#define		IF_ENTER	"entr"		/* I_ENTER */
#define		IF_LEAVE	"leav"		/* I_LEAVE */
#define		IF_RQST		"rqst"		/* I_RQST */
#define		IF_SETCK	"stck"		/* I_SETCK */
#define		IF_LZERO	"lzer"		/* I_LZERO */
#define		IF_TXTSZ	"tsiz"		/* I_TXTSZ */

/*
 * Window flags which are possible to change (the fl_flags member of the
 * flgdata structure).
 */
#define		FF_LOCK		WF_LOCK		/* W_LOCK */
#define		FF_NOVER	WF_NOVER	/* W_NOVER */
#define		FF_NOMOVE	WF_NOMOVE	/* W_NOMOVE */
#define		FF_ALLSCR	WF_ALLSCR	/* W_ALLSCR */
#define		FF_IKYBRD	WF_IKYBRD	/* W_IKYBRD */
#define		FF_CURON	WF_CURON	/* W_CURON */
#define		FF_BLNKON	WF_BLNKON	/* W_BLNKON */

/*
 * Keywords used to describe a mouse pointer (the mousdat structure).
 */
#define		MD_XSZ		"xsiz"		/* md_xsz */
#define		MD_YSZ		"ysiz"		/* md_ysz */
#define		MD_XPNT		"xpnt"		/* md_xpnt */
#define		MD_YPNT		"ypnt"		/* md_ypnt */
#define		MD_BG		"bgnd"		/* md_bg[] */
#define		MD_FG		"fgnd"		/* md_fg[] */
#define		MD_BCOL		"bcol"		/* md_bcol */
#define		MD_FCOL		"fcol"		/* md_fcol */

/*
 * Keywords used to describe a background pattern (the bgdata structure).
 */
#define		BG_BCOL		"bcol"		/* bg_bcol */
#define		BG_FCOL		"fcol"		/* bg_fcol */
#define		BG_CCOL		"ccol"		/* bg_ccol */
#define		BG_PTN		"ptrn"		/* bg_ptn[] */

/*
 * Keywords used to describe a colour map table (the colmap structure).
 */
#define		CM_TBL		"cmap"		/* cm_tbl[] */

/*
 * Keywords used to describe a font map table (the fontmap structure).
 */
#define		FM_TBL		"fmap"		/* fm_tbl[] */

/*
 * Keywords used to describe a palette data table.
 */
#define		PL_TBL		"ptbl"

/*
 * Keywords used to describe a sleep data action.
 */
#define		SL_TIME		"time"		/* sleep time */

/*
 * Keywords used to describe a filemask data item.
 */
#define		FM_MASK		"mask"		/* file mask */

/*
 * Keywords used to describe a ignore data item.
 */
#define		IS_SIGN		"sign"		/* signals to ignore */

/*
 * Keywords used to describe a priority data item.
 */
#define		PR_INCR		"incr"		/* priority increment */
