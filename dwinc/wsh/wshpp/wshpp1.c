/* wshpp1.c */

/*
 * This file contains the source code for the window shell preprocessor -
 * wshpp.
 */

/* 1986-08-21, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	main()
 *	fixdata()
 *	outdata()
 *	errexit()
 *	uneof()
 *	illsyntax()
 *	dsperr()
 *	errname()
 *	msgname()
 *	multerr()
 *	itmundef()
 *	errmsg()
 *	notdefmsg()
 *	nspecmsg()
 *	bcaamsg()
 *	actwarn()
 *	redefine()
 *	itmnotonm()
 *	lblnotonm()
 *	ckifok()
 *	allocmem()
 *	nextitem()
 *	nextact()
 *	nexttoken()
 *	labelno()
 *	kwcollect()
 *	kwcmp()
 *	getmbyte()
 *	getmshort()
 *	getmword()
 *	getmdword()
 *	ngetsval()
 *	ngetuval()
 *	getlstr()
 *	getdfn()
 *	getmstr()
 *	getstr()
 *	esccnv()
 *	putchr()
 *	putindex()
 *	putaction()
 *	getsval()
 *	getuval()
 *	getdec()
 *	getoct()
 *	gethex()
 *	getbin()
 *	ltoa()
 *	ipower()
 *	uipower()
 */

#define		MAIN	/* */

#include	<stdio.h>
#include	<signal.h>
#include	<dwinc.h>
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
 * The main function.
 */

main(argc, argv)
int	argc;		/* argument count */
char	**argv;		/* argument list */
{
	Register	char	*s;		/* various uses */
	Register struct	globals	*glblp;		/* global variables */
	Register struct	pconst	*pcp;		/* pointer to predefined constants */
	Register	int	item;		/* type of item */
	char			*allocmem();	/* memory allocator */
	char			*getenv();

	/*
	 * The fact that all global variables are initialized to zero is used.
	 */
	glblp = &Glbl;
	if ((glblp->cmdname = *argv) == NULL) {
		glblp->cmdname = "wshpp";
	}
	glblp->lineno = 1;
	Filehead.wh_magic = MAGIC;
	Filehead.wh_init = -1;		/* mark as not defined */

	/*
	 * Determine which language to use.
	 */
	if ((s = getenv("LANGUAGE")) != NULL && strcmp(s, "swedish") == 0) {
		glblp->language = SWEDISH;
	}
	else {
		glblp->language = ENGLISH;
	}

	/*
	 * Decode the arguments.
	 */
	if (argc > 1) {
		scanargs(argv);
	}
	if (glblp->outfile == NULL && glblp->xstart == NULL) {
		glblp->outfile = DFLTFILE;	/* use the default output file */
	}

	/*
	 * Install the predefined constants.
	 */
	pcp = &Prcon[0];
	while (pcp->pc_name != NULL) {
		constadd(pcp->pc_name, pcp->pc_val);
		pcp++;
	}

	/*
	 * Open the input file.
	 */
	if (glblp->infile != NULL) {
		if ((glblp->inputfd = open(glblp->infile, 0)) < 0) {
			errexit(M_FOIF);	/* failed to open input file */
		}
	}

	/*
	 * Process the input file.
	 */
	while ((item = nextitem()) != EOFILE) {
		switch (item) {
		case WIN_ITM:		/* window data */
			windecod();
			break;

		case ALT_ITM:		/* window alter data */
			altdecod();
			break;

		case FLG_ITM:		/* flags data */
			flgdecod();
			break;

		case HEAD_ITM:		/* window header data */
			headdecod();
			break;

		case ICON_ITM:		/* icon data */
			icondecod();
			break;

		case PNT_ITM:		/* mouse pointer data */
			pntdecod();
			break;

		case BG_ITM:		/* background data */
			bgdecod();
			break;

		case CMAP_ITM:		/* colour map table data */
			cmapdecod();
			break;

		case FMAP_ITM:		/* font map table data */
			fmapdecod();
			break;

		case PAL_ITM:		/* palette table data */
			paldecod();
			break;

		case STR_ITM:		/* a string */
			strdecod();
			break;

		case DIR_ITM:		/* a pathname */
			dirdecod();
			break;

		case CMD_ITM:		/* a command */
			cmddecod();
			break;

		case INIT_ITM:		/* actions on initializations */
			initdecod();
			break;

		case MENU_ITM:		/* a menu description */
			menudecod();
			break;

		case CHO_ITM:		/* a choice description */
			chodecod();
			break;

		case ACT_ITM:		/* an action description */
			actdecod();
			break;

		case TERM_ITM:		/* a terminal window description */
			termdecod();
			break;

		case ENV_ITM:		/* environment variables */
			envdecod();
			break;

		case SLP_ITM:		/* sleep action */
			sleepdecod();
			break;

		case FMSK_ITM:		/* filemask data */
			fmskdecod();
			break;

		case IGN_ITM:		/* ignore data */
			igndecod();
			break;

		case PTY_ITM:		/* priority data */
			ptydecod();
			break;

		case ERR_ITM:		/* error action */
			errdecod();
			break;

		case CNST_ITM:		/* constant definition */
			constdecod();
			break;

		default:		/* error */
			illsyntax();
			skipeoln();
			break;
		}
	}
	if (glblp->errflag != NO) {
		exit(1);
	}

	/*
	 * Output single structures.
	 */
	if (glblp->nopt == NO) {
		xoutput();
	}

	/*
	 * Check that all refered things does exist.
	 */
	if (glblp->outfile != NULL) {
		referchk();
	}
	if (glblp->errflag != NO) {
		exit(1);
	}
	if (glblp->nopt != NO) {
		exit(0);
	}

	if (glblp->outfile != NULL) {
		if (*(glblp->outfile) == '-' && *(glblp->outfile + 1) == '\0') {
			item = STDOUT;		/* send to standard output */
		}
		else if ((item = creat(glblp->outfile, PERMISSION)) < 0) {
			errname(M_FTCF, glblp->outfile);	/* failed to create */
		}
		if (item >= 0) {

			/*
			 * Do some adjustments.
			 */
			fixdata();

			/*
			 * Write the data to the output file.
			 */
			if (outdata(item) != OK) {
				if (item != STDOUT) {
					close(item);
					unlink(glblp->outfile);
				}
				errname(M_FTWF, glblp->outfile);	/* failed to write */
			}
			else if (item != STDOUT && glblp->qopt == NO) {
				msgname(M_SAVFIL, glblp->outfile);	/* info that file saved */
			}
		}
	}

	exit(0);
}	/* end of main() */



/*
 * This function makes some adjustments and computations before the output
 * data is written to the output file.
 */

fixdata()
{
	Register struct	actlist	*alp;	/* pointer into action list */
	Register struct	menulst	*mlp;	/* pointer to menu items */
	Register struct	cholst	*clp;	/* pointer to choice items */
	Register struct	termlst	*tlp;	/* pointer to terminal items */
	Register struct	actblk	*abp;	/* pointer to action block */
	Register	int	cnt;	/* counter */
	Register	int	cnt2;	/* counter */
	struct		actlst	*actfind();
	struct		dirlst	*dirfind();
	struct		cmdlst	*cmdfind();
	struct		fmsklst	*fmskfind();
	struct		ptylst	*ptyfind();
	struct		strlst	*strfind();
	struct		envlst	*envfind();
	struct		slplst	*slpfind();
	struct		errlst	*errfind();

	/*
	 * Compute the total size of the file excluding the file header.
	 */
	Filehead.wh_size = Filehead.wh_win * sizeof(struct winitm) +
			   Filehead.wh_alt * sizeof(struct altitm) +
			   Filehead.wh_flg * sizeof(struct flagitm) +
			   Filehead.wh_head * sizeof(struct headitm) +
			   Filehead.wh_icon * sizeof(struct iconitm) +
			   Filehead.wh_pnt * sizeof(struct pntitm) +
			   Filehead.wh_bg * sizeof(struct bgnditm) +
			   Filehead.wh_cmap * sizeof(struct cmapitm) +
			   Filehead.wh_fmap * sizeof(struct fmapitm) +
			   Filehead.wh_pal * sizeof(struct palitm) +
			   Filehead.wh_ign * sizeof(struct signitm) +
			   Filehead.wh_menu * sizeof(struct menuitm) +
			   Filehead.wh_cho * sizeof(struct choitm) +
			   Filehead.wh_term * sizeof(struct termitm) +
			   Filehead.wh_alsz * sizeof(struct actlist) +
			   Filehead.wh_cisz * sizeof(int) +
			   Filehead.wh_cssz * sizeof(char);

	/*
	 * Go through all menu items and replace the action numbers with
	 * indices into the action list.
	 */
	mlp = Glbl.menustart;
	while (mlp != NULL) {
		if (mlp->ml_dat.mi_act >= 0) {
			mlp->ml_dat.mi_act = actfind(mlp->ml_dat.mi_act)->al_ind;
		}
		mlp = mlp->ml_next;
	}

	/*
	 * Go through all choice items and replace the action numbers with
	 * indices into the action list.
	 */
	clp = Glbl.chostart;
	while (clp != NULL) {
		if (clp->cl_dat.ci_act >= 0) {
			clp->cl_dat.ci_act = actfind(clp->cl_dat.ci_act)->al_ind;
		}
		clp = clp->cl_next;
	}

	/*
	 * Go through all the terminal items and replace the directory numbers
	 * with indices into the string area, the command numbers with indices
	 * into the string indices area, the filemask numbers with the mask
	 * value, and the priority numbers with the priority increment.
	 */
	tlp = Glbl.termstart;
	while (tlp != NULL) {
		if (tlp->tl_dat.ti_dir >= 0) {
			tlp->tl_dat.ti_dir = dirfind(tlp->tl_dat.ti_dir)->dl_ind;
		}
		if (tlp->tl_dat.ti_cmd >= 0) {
			tlp->tl_dat.ti_cmd = cmdfind(tlp->tl_dat.ti_cmd)->cl_ind;
		}
		if (tlp->tl_dat.ti_flags & TD_FMSK) {
			tlp->tl_dat.ti_fmsk = fmskfind(tlp->tl_dat.ti_fmsk)->fl_mask;
		}
		if (tlp->tl_dat.ti_flags & TD_PTY) {
			tlp->tl_dat.ti_pty = ptyfind(tlp->tl_dat.ti_pty)->pl_incr;
		}
		tlp = tlp->tl_next;
	}

	/*
	 * Go through the action list and make the following changes:
	 * - Replace string numbers with indices into the string area.
	 * - Replace directory numbers with indices into the string area.
	 * - Replace environment numbers with indices into the string indices
	 *   area.
	 * - Replace error numbers with indices into the action list.
	 * - Replace sleep numbers with the sleep times.
	 */
	cnt = Filehead.wh_alsz;
	abp = Glbl.ablkfirst;
	cnt2 = ACTBLK;
	alp = &abp->ab_blk[0];
	while (--cnt >= 0) {

		switch (alp->al_code) {

		case AL_STRING:		/* string reference */
			alp->al_par = strfind(alp->al_par)->sl_ind;
			break;

		case AL_DIR:		/* directory reference */
			alp->al_par = dirfind(alp->al_par)->dl_ind;
			break;

		case AL_ENV:		/* environment reference */
			alp->al_par = envfind(alp->al_par)->el_ind;
			break;

		case AL_SLEEP:		/* sleep action */
			alp->al_par = slpfind(alp->al_par)->sl_time;
			break;

		case AL_ERROR:		/* error action */
			alp->al_par = actfind(errfind(alp->al_par)->el_ind)->al_ind;
			break;
		}
		alp++;
		if (--cnt2 <= 0) {

			/*
			 * Move to the nect action block.
			 */
			if ((abp = abp->ab_next) != NULL) {
				alp = &abp->ab_blk[0];
			}
			cnt2 = ACTBLK;
		}
	}

	return;
}	/* end of fixdata() */



/*
 * This function writes all the data to the output file.
 * ERROR is returned if any failure, otherwise OK.
 */

int
outdata(fd)
Register int	fd;	/* file descriptor of output file */
{
	Register struct	wshhead	*fhp;	/* pointer to file header */
	Register struct	actblk	*abp;	/* pointer to action list block */
	Register struct	siblk	*ibp;	/* pointer to string indices block */
	Register struct	strblk	*sbp;	/* pointer to string block */
	Register	int	i;	/* loop index */
	Register	int	cnt;	/* counter */
	struct		winlst	*winfind();
	struct		altlst	*altfind();
	struct		flaglst	*flagfind();
	struct		headlst	*headfind();
	struct		iconlst	*iconfind();
	struct		pntlst	*pntfind();
	struct		bgndlst	*bgndfind();
	struct		cmaplst	*cmapfind();
	struct		fmaplst	*fmapfind();
	struct		pallst	*palfind();
	struct		ignlst	*ignfind();
	struct		menulst	*menufind();
	struct		cholst	*chofind();
	struct		termlst	*termfind();

	fhp = &Filehead;

	/*
	 * Write the file header.
	 */
	if (write(fd, (char *)fhp, sizeof(struct wshhead)) != sizeof(struct wshhead)) {
		return(ERROR);
	}

	/*
	 * Write the window data items.
	 */
	for (i = 0 ; i < fhp->wh_win ; i++) {
		if (write(fd, (char *)&winfind(i)->wl_dat,
		    sizeof(struct winitm)) != sizeof(struct winitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the window alter data items.
	 */
	for (i = 0 ; i < fhp->wh_alt ; i++) {
		if (write(fd, (char *)&altfind(i)->al_dat,
		    sizeof(struct altitm)) != sizeof(struct altitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the window flags data items.
	 */
	for (i = 0 ; i < fhp->wh_flg ; i++) {
		if (write(fd, (char *)&flagfind(i)->fl_dat,
		    sizeof(struct flagitm)) != sizeof(struct flagitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the header data items.
	 */
	for (i = 0 ; i < fhp->wh_head ; i++) {
		if (write(fd, (char *)&headfind(i)->hl_dat,
		    sizeof(struct headitm)) != sizeof(struct headitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the icon data items.
	 */
	for (i = 0 ; i < fhp->wh_icon ; i++) {
		if (write(fd, (char *)&iconfind(i)->il_dat,
		    sizeof(struct iconitm)) != sizeof(struct iconitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the mouse pointer data items.
	 */
	for (i = 0 ; i < fhp->wh_pnt ; i++) {
		if (write(fd, (char *)&pntfind(i)->pl_dat,
		    sizeof(struct pntitm)) != sizeof(struct pntitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the background data items.
	 */
	for (i = 0 ; i < fhp->wh_bg ; i++) {
		if (write(fd, (char *)&bgndfind(i)->bl_dat,
		    sizeof(struct bgnditm)) != sizeof(struct bgnditm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the colour map table data items.
	 */
	for (i = 0 ; i < fhp->wh_cmap ; i++) {
		if (write(fd, (char *)&cmapfind(i)->cl_dat,
		    sizeof(struct cmapitm)) != sizeof(struct cmapitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the font map table data items.
	 */
	for (i = 0 ; i < fhp->wh_fmap ; i++) {
		if (write(fd, (char *)&fmapfind(i)->fl_dat,
		    sizeof(struct fmapitm)) != sizeof(struct fmapitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the palette table data items.
	 */
	for (i = 0 ; i < fhp->wh_pal ; i++) {
		if (write(fd, (char *)&palfind(i)->pl_dat,
		    sizeof(struct palitm)) != sizeof(struct palitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the signal ignore data items.
	 */
	for (i = 0 ; i < fhp->wh_ign ; i++) {
		if (write(fd, (char *)&ignfind(i)->il_dat,
		    sizeof(struct signitm)) != sizeof(struct signitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the menu data items.
	 */
	for (i = 0 ; i < fhp->wh_menu ; i++) {
		if (write(fd, (char *)&menufind(i)->ml_dat,
		    sizeof(struct menuitm)) != sizeof(struct menuitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the choice data items.
	 */
	for (i = 0 ; i < fhp->wh_cho ; i++) {
		if (write(fd, (char *)&chofind(i)->cl_dat,
		    sizeof(struct choitm)) != sizeof(struct choitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the terminal data items.
	 */
	for (i = 0 ; i < fhp->wh_term ; i++) {
		if (write(fd, (char *)&termfind(i)->tl_dat,
		    sizeof(struct termitm)) != sizeof(struct termitm)) {
			return(ERROR);
		}
	}

	/*
	 * Write the action list.
	 */
	abp = Glbl.ablkfirst;
	cnt = fhp->wh_alsz;
	while (cnt > 0) {
		i = ACTBLK;
		if (i > cnt) {
			i = cnt;
		}
		cnt -= i;
		i *= sizeof(struct actlist);
		if (write(fd, (char *)&abp->ab_blk[0], i) != i) {
			return(ERROR);
		}
		abp = abp->ab_next;
	}

	/*
	 * Write the string indices.
	 */
	ibp = Glbl.siblkfirst;
	cnt = fhp->wh_cisz;
	while (cnt > 0) {
		i = INDBLK;
		if (i > cnt) {
			i = cnt;
		}
		cnt -= i;
		i *= sizeof(int);
		if (write(fd, (char *)&ibp->ib_blk[0], i) != i) {
			return(ERROR);
		}
		ibp = ibp->ib_next;
	}

	/*
	 * Write the strings.
	 */
	sbp = Glbl.sblkfirst;
	cnt = fhp->wh_cssz;
	while (cnt > 0) {
		i = STRBLK;
		if (i > cnt) {
			i = cnt;
		}
		cnt -= i;
		i *= sizeof(char);
		if (write(fd, (char *)&sbp->sb_blk[0], i) != i) {
			return(ERROR);
		}
		sbp = sbp->sb_next;
	}

	return(OK);
}	/* end of outdata() */



/*
 * Display an error on the standard error output and then exit with false
 * status.
 */

errexit(code)
int	code;		/* code for the error message to display */
{
	fprintf(stderr, "%s: %s\n", Glbl.cmdname, Msg[LNGCNT*code+Glbl.language]);

	exit(1);
}	/* end of errexit() */



/*
 * Display an error message concerning an unexpected end of file.
 */

uneof()
{
	dsperr(M_UEOF);

	return;
}	/* end of uneof() */



/*
 * Display an error message concerning illegal syntax in the input file.
 */

illsyntax()
{
	dsperr(M_ILLSX);

	return;
}	/* end of illsyntax() */



/*
 * Display a string indicating an error in the input file preceded by the
 * name of the input file and followed by the line number where the error
 * occured.
 */

dsperr(code)
int	code;		/* code for the error message to display */
{
	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf(stderr, "%s, %s %d\n", Msg[LNGCNT*code+Glbl.language],
		Msg[LNGCNT*M_LINE+Glbl.language], Glbl.lineno);
	Glbl.errflag = YES;		/* set error flag */

	return;
}	/* end of dsperr() */



/*
 * Display the name of the preprocessor followed by a message and a filename
 * on the standard error output.
 */

errname(code, name)
int	code;		/* code of the error message */
char	*name;		/* the filename */
{
	fprintf(stderr, "%s: %s %s\n", Glbl.cmdname, Msg[LNGCNT*code+Glbl.language], name);

	return;
}	/* end of errname() */



/*
 * Display a message followed by a filename on the standard error output.
 */

msgname(code, name)
int	code;		/* code of the message */
char	*name;		/* the filename */
{
	fprintf(stderr, "%s '%s'\n", Msg[LNGCNT*code+Glbl.language], name);

	return;
}	/* end of msgname() */



/*
 * Display a message indicating that an item has been multiple defined.
 * Also set the global error flag - errflag.
 */

multerr(itemcode, lp)
int	itemcode;	/* code of multiple defined item */
char	*lp;		/* pointer to item label */
{
	char	*itmnotonm();

	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf(stderr, "'%s%s' %s\n", itmnotonm(itemcode), lp, Msg[LNGCNT*M_MULDEF+Glbl.language]);
	Glbl.errflag = YES;

	return;
}	/* end of multerr() */



/*
 * Display an error message on the standard error output consisting of the
 * input file name followed by a data item name and label and finished with
 * a message telling that the data item is undefined.
 */

itmundef(itemcode, lno)
int	itemcode;	/* item code */
int	lno;		/* label number */
{
	char	*itmnotonm();
	char	*lblnotonm();

	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf(stderr, "'%s%s' %s\n", itmnotonm(itemcode), lblnotonm(lno, itemcode),
		Msg[LNGCNT*M_UNDEF+Glbl.language]);

	return;
}	/* end of itmundef() */



/*
 * Display the input file name followed by an error message. Also set the
 * global error flag - errflag.
 */

errmsg(code)
int	code;		/* code of the message to display */
{
	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf(stderr, "%s\n", Msg[LNGCNT*code+Glbl.language]);
	Glbl.errflag = YES;

	return;
}	/* end of errmsg() */



/*
 * Display the input file name followed by a message saying that an item
 * is refered but not defined. Also set the global error flag - errflag.
 */

notdefmsg(itemcode, lp)
int	itemcode;	/* code of item type */
char	*lp;		/* pointer to undefined label */
{
	char	*itmnotonm();

	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf(stderr, "'%s%s' %s\n", itmnotonm(itemcode), lp, Msg[LNGCNT*M_UNDEF+Glbl.language]);
	Glbl.errflag = YES;

	return;
}	/* end of notdefmsg() */



/*
 * Display an error message indicating that a certain item is not present
 * in another item. Also set the global error flag - errflag.
 */

nspecmsg(mcode, code, lno)
int	mcode;		/* code of missing item */
int	code;		/* code for item where error */
int	lno;		/* label number */
{
	char	*itmnotonm();
	char	*lblnotonm();

	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf(stderr, "'%s' %s '%s'\n", itmnotonm(mcode), Msg[LNGCNT*M_NSPEC+Glbl.language],
		itmnotonm(code), lblnotonm(lno, code));
	Glbl.errflag = YES;

	return;
}	/* end of nspecmsg() */



/*
 * Display a warning that a menu description contains both choices and an
 * action.
 */

bcaamsg(lno)
int	lno;	/* label number for the menu */
{
	char	*lblnotonm();

	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	fprintf("%s%s'\n", Msg[LNGCNT*M_BACMU+Glbl.language], lblnotonm(lno, MENU_ITM));

	return;
}	/* end of bcaamsg() */



/*
 * Display a warning message indicating that something is wrong in an
 * action or init description. The global error flag is NOT set.
 */

actwarn(code, mind, lno)
int	code;		/* item code */
int	mind;		/* index of the message */
int	lno;		/* label number or -1 */
{
	char	*cp;
	char	*itmnotonm();
	char	*lblnotonm();

	if (Glbl.infile != NULL) {
		fprintf(stderr, "%s: ", Glbl.infile);
	}
	if (lno < 0) {
		cp = "";
	}
	else {
		cp = lblnotonm(code, lno);
	}
	fprintf(stderr, "%s '%s%s'\n", Msg[LNGCNT*mind+Glbl.language], itmnotonm(code), cp);

	return;
}	/* end of actwarn() */



/*
 * This function displays a warning message indicating that a constant has
 * been redefined.
 */

redefine(cnp)
char	*cnp;	/* pointer to constant name */
{
	Register struct	globals	*glblp;	/* pointer to global variables */

	glblp = &Glbl;
	if (glblp->infile != NULL) {
		fprintf(stderr, "%s: ", glblp->infile);
	}
	fprintf(stderr, "%s %s %s\n", Msg[LNGCNT*M_WARN+glblp->language], cnp,
		Msg[LNGCNT*M_REDEF+glblp->language]);

	return;
}	/* end of redefine() */



/*
 * Given the code for an item name, this function returns a pointer to the
 * name of the item.
 */

char *
itmnotonm(itemcode)
int	itemcode;	/* item code */
{
	Register struct	itemlst	*ilp;	/* pointer into list of item names */

	ilp = &Items[0];
	while (ilp->il_code != itemcode) {
		ilp++;
	}

	return(&ilp->il_name[0]);
}	/* end of itmnotonm() */



/*
 * Given a label number and an item code, this function returns a pointer to
 * the label name.
 */

char *
lblnotonm(lno, itemcode)
int	lno;		/* label number */
int	itemcode;	/* item code */
{
	Register struct	labeldt	*ldp;	/* pointer to label data */
	Register	int	no;	/* to keep track of label number */

	ldp = Glbl.lblstart;
	no = 0;
	for ( ; ; ) {
		if (ldp->lb_code == itemcode) {
			if (no == lno) {
				break;
			}
			no++;
		}
		ldp = ldp->lb_next;
	}

	return(ldp->lb_strp);
}	/* end of lblnotonm() */
			


/*
 * Check if everything is ok when an item has been processed.
 */

ckifok()
{
	int	c;		/* read character */

	c = creadchar();
	backchar(c);
	if (c == EOFILE) {
		uneof();	/* unexpected end of file */
	}
	else if (Glbl.tmperr != NO || c != '\n') {
		illsyntax();
		skipeoln();
	}

	return;
}	/* end of ckifok() */



/*
 * Allocate memory. The allocated memory is cleared.
 * A pointer to the allocated memory is returned.
 */

char *
allocmem(size)
int	size;		/* number of bytes to allocate */
{
	Register char	*p;		/* pointer */
	Register char	*p2;		/* used to clear memory */
	Register int	cnt;		/* counter */
	char		*malloc();

	cnt = size;
	if ((p2 = p = malloc(cnt)) == NULL) {
		errexit(M_FAM);
	}
	while (--cnt >= 0) {
		*p2++ = 0;
	}

	return(p);
}	/* end of allocmem() */



/*
 * Find the next item to decode from the input file. A code corresponding to
 * the item, ERROR, or EOFILE is returned.
 * If EOFILE is returned, an appropriate error message has already been
 * displayed.
 */

int
nextitem()
{
	Register int	c;	/* read character */
	Register int	item;	/* item code */

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t' || c == '\n')
		;
	backchar(c);

	item = nexttoken(L_DEFINE);
	if (item >= MIN_DITM && item <= MAX_DITM) {

		/*
		 * Skip beyond the ':'.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;
		if (c == EOFILE) {
			uneof();
			return(EOFILE);
		}
		if (c != ':') {
			backchar(c);
			return(ERROR);
		}
	}

	return(item);
}	/* end of nextitem() */



/*
 * Find the next action in an item from the input file. Otherwise similar to
 * nextitem(), but when EOLN is reached EOLN is returned.
 */

int
nextact()
{
	Register int	c;		/* read character */

	/*
	 * Skip leading blanks and colons.
	 */
	while ((c = creadchar()) == ' ' || c == '\t' || c == ':')
		;
	backchar(c);
	if (c == '\n') {
		return(EOLN);
	}
	if (c == EOFILE) {
		uneof();
		return(EOFILE);
	}

	return(nexttoken(L_REFER));
}	/* end of nextact() */



/*
 * Find the next token in the input file. A code corresponding to the token,
 * ERROR, or EOFILE is returned.
 * If EOFILE is returned, an appropriate error message has already been
 * displayed.
 */

int
nexttoken(flag)
int	flag;		/* flag indicating if it is a definition or a reference */
{
	Register	int	c;			/* read character */
	Register	int	i;			/* index */
	Register	int	tmp;			/* temporary */
	Register	int	size;			/* current size of label buffer */
	Register struct	itemlst	*ilp;			/* pointer into list of item names */
	Register	char	*cp1;			/* used to collect label name */
	char			*cp2;			/* used to collect label name */
	Register	char	*cp3;			/* used to collect label name */
	Register	char	*cp4;			/* used to collect label name */
	char			collect[MAXITEMLEN+1];	/* to collect from file */
	char			*allocmem();

	/*
	 * Collect an item name.
	 */
	i = 0;
	while (i < MAXITEMLEN && (c = creadchar()) >= 'a' && c <= 'z') {
		collect[i++] = c;
	}
	collect[i] = '\0';
	if (c == EOFILE) {
		if (i > 0) {
			uneof();	/* unexpected end of file */
		}
		return(EOFILE);
	}
	backchar(c);

	/*
	 * Determine which item it is.
	 */
	ilp = &Items[0];
	while (strcmp(&collect[0], ilp->il_name) != 0) {
		if ((++ilp)->il_name == NULL) {
			return(ERROR);
		}
	}

	/*
	 * Skip blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;
	backchar(c);

	if (ilp->il_code != CNST_ITM) {

		/*
		 * Collect a possible label.
	 	 */
		size = 0;
		i = 0;
		while (((c = creadchar()) >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || c == '_') {
			if (i >= size) {
				size += LBLBLOCK;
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
		if (c == EOFILE) {
			uneof();	/* unexpected end of file */
			return(EOFILE);
		}
		backchar(c);

		Glbl.lblflag = NO;
		if (i > 0) {
			Glbl.lblflag = YES;
			*(cp1 + i) = '\0';

			/*
			 * Install the label in the label table and save a
			 * number corresponding to the label.
			 */
			Glbl.inumber = labelno(cp1, ilp->il_code, flag);
		}
	}

	return(ilp->il_code);
}	/* end of nexttoken() */



/*
 * This function converts a label to a number. If the label is not in the
 * label table, it is added.
 * The number representing the label is returned.
 */

int
labelno(lp, code, flag)
Register char	*lp;		/* pointer to label name */
Register short	code;		/* label type name (WIN_ITM, ALT_ITM, etc.) */
short		flag;		/* defined or refered flag */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	labeldt	*ldp;	/* pointer to label description */
	Register	int	no;	/* label number */
	char			*allocmem();

	glblp = &Glbl;

	/*
	 * First try to find the label in the label table.
	 */
	no = 0;
	ldp = glblp->lblstart;
	while (ldp != NULL) {
		if (code == ldp->lb_code) {
			if (strcmp(lp, ldp->lb_strp) == 0) {

				/*
				 * The label were already in the table.
				 */
				if (ldp->lb_flgs & flag & L_DEFINE) {

					/*
					 * Multiple defined.
					 */
					multerr(code, ldp->lb_strp);
				}
				ldp->lb_flgs |= flag;

				/*
				 * When flag is zero, the pointer points into
				 * a command line argument (the '-x' option)
				 * and in such a case we can not release any
				 * memory.
				 */
				if (flag != 0) {
					free(lp);
				}
				return(no);
			}
			no++;
		}
		ldp = ldp->lb_next;
	}

	/*
	 * It is a new label. Allocate space for it.
	 */
	ldp = (struct labeldt *)allocmem(sizeof(struct labeldt));
	if (glblp->lblstart == NULL) {
		glblp->lblstart = ldp;
	}
	else {
		glblp->lblcur->lb_next = ldp;
	}
	glblp->lblcur = ldp;

	ldp->lb_strp = lp;
	ldp->lb_code = code;
	ldp->lb_flgs = flag;

	return(no);
}	/* end of labelno() */



/*
 * Collect a keyword (consisting of the characters a - z) of length KW_LEN.
 * Returns ERROR if error, otherwise OK.
 * Note that ERROR doesn't automatically mean an error, this also happens when
 * the end of the line is reached.
 */

int
kwcollect(cbuf)
Register char	*cbuf;		/* buffer to receive the keyword */
{
	Register int	c;	/* read character */
	Register int	i;	/* counter */

	while ((c = creadchar()) == ' ' || c == '\t' || c == ':')
		;
	i = KW_LEN;
	backchar(c);
	while (i-- != 0 && (c = creadchar()) >= 'a' && c <= 'z') {
		*cbuf++ = c;
	}
	if (i >= 0) {
		backchar(c);
		return(ERROR);
	}

	return(OK);
}	/* end of kwcollect() */



/*
 * Compare two strings of length KW_LEN. Returns HIT if they are equal,
 * else NOTHIT.
 */

int
kwcmp(s1, s2)
Register char	*s1;
Register char	*s2;
{
	Register int	i;	/* counter */

	i = KW_LEN;
	while (i-- != 0) {
		if (*s1++ != *s2++) {
			return(NOTHIT);
		}
	}

	return(HIT);
}	/* end of kwcmp() */



/*
 * Get an array of values of byte type from the input file. The elements are
 * separated by commas and continuing until end of line or a ':' occurs.
 */

getmbyte(bp, lim)
Register unsigned char *bp;		/* pointer to array to fill */
Register	  int	lim;		/* max # of elements in array */
{
	Register int	c;		/* read character */
	unsigned long	getuval();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is a number sign.
	 */
	if (c != '#') {
		backchar(c);
		Glbl.tmperr = YES;
		return;
	}

	do {
		if (lim-- == 0) {
			Glbl.tmperr = YES;	/* error, to many elements */
			return;
		}

		/*
		 * Skip blanks.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;
		backchar(c);

		if (c == ',' || c == ':' || c == '\n') {
			bp++;	/* empty field, i.e. value is zero */
		}
		else {
			*bp++ = (unsigned char)getuval();
		}

		/*
		 * Skip blanks again.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;

	} while (c == ',');
	backchar(c);

	return;
}	/* end of getmbyte() */



/*
 * Get an array of values of short type from the input file. The elements are
 * separated by commas and continuing until end of line or a ':' occurs.
 */

getmshort(sp, lim)
Register short	*sp;		/* pointer to array to fill */
Register int	lim;		/* max # of elements in array */
{
	Register int	c;		/* read character */
	long		getsval();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is a number sign.
	 */
	if (c != '#') {
		backchar(c);
		Glbl.tmperr = YES;
		return;
	}

	do {
		if (lim-- == 0) {
			Glbl.tmperr = YES;	/* error, to many elements */
			return;
		}

		/*
		 * Skip blanks.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;
		backchar(c);

		if (c == ',' || c == ':' || c == '\n') {
			sp++;	/* empty field, i.e. value is zero */
		}
		else {
			*sp++ = (short)getsval();
		}

		/*
		 * Skip blanks again.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;

	} while (c == ',');
	backchar(c);

	return;
}	/* end of getmshort() */



/*
 * Get an array of values of word type from the input file. The elements are
 * separated by commas and continuing until end of line or a ':' occurs.
 */

getmword(wp, lim)
Register word	*wp;		/* pointer to array to fill */
Register int	lim;		/* max # of elements in array */
{
	Register int	c;		/* read character */
	unsigned long	getuval();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is a number sign.
	 */
	if (c != '#') {
		backchar(c);
		Glbl.tmperr = YES;
		return;
	}

	do {
		if (lim-- == 0) {
			Glbl.tmperr = YES;	/* error, to many elements */
			return;
		}

		/*
		 * Skip blanks.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;
		backchar(c);

		if (c == ',' || c == ':' || c == '\n') {
			wp++;	/* empty field, i.e. value is zero */
		}
		else {
			*wp++ = (word)getuval();
		}

		/*
		 * Skip blanks again.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;

	} while (c == ',');
	backchar(c);

	return;
}	/* end of getmword() */



/*
 * Get an array of values of dword type from the input file. The elements are
 * separated by commas and continuing until end of line or a ':' occurs.
 */

getmdword(dwp, lim)
Register dword	*dwp;		/* pointer to array to fill */
Register int	lim;		/* max # of elements in array */
{
	Register int	c;		/* read character */
	unsigned long	getuval();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is a number sign.
	 */
	if (c != '#') {
		backchar(c);
		Glbl.tmperr = YES;
		return;
	}

	do {
		if (lim-- == 0) {
			Glbl.tmperr = YES;	/* error, to many elements */
			return;
		}

		/*
		 * Skip blanks.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;
		backchar(c);
		if (c == ',' || c == ':' || c == '\n') {
			dwp++;		/* empty field, i.e. zero value */
		}
		else {
			*dwp++ = (dword)getuval();
		}

		/*
		 * Skip blanks again.
		 */
		while ((c = creadchar()) == ' ' || c == '\t')
			;

	} while (c == ',');
	backchar(c);

	return;
}	/* end of getmdword() */



/*
 * Get a value corresponding to a keyword from the input file. Except for
 * blanks, it must start with a number sign followed by a signed expression.
 * The value of the expression is returned. If an error occurs, the global
 * flag 'tmperr' will be set to YES and the returned value is of no
 * significance.
 */

long
ngetsval()
{
	Register int	c;		/* read character */
	long		getsval();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is a number sign.
	 */
	if (c != '#') {
		backchar(c);
		Glbl.tmperr = YES;
		return((long)0);
	}

	/*
	 * Skip blanks again.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;
	backchar(c);

	/*
	 * Evaluate the expression and return.
	 */
	return(getsval());
}	/* end of ngetsval() */



/*
 * Get a value corresponding to a keyword from the input file. Except for
 * blanks, it must start with a number sign followed by an unsigned expression.
 * The value of the expression is returned. If an error occurs, the global
 * flag 'tmperr' will be set to YES and the returned value is of no
 * significance.
 */

unsigned long
ngetuval()
{
	Register int	c;		/* read character */
	unsigned long	getuval();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is a number sign.
	 */
	if (c != '#') {
		backchar(c);
		Glbl.tmperr = YES;
		return((unsigned long)0);
	}

	/*
	 * Skip blanks again.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;
	backchar(c);

	/*
	 * Evaluate the expression and return.
	 */
	return(getuval());
}	/* end of ngetuval() */



/*
 * Get a string of limited length from the input file.
 * If the string is of maximal length, no terminating null character is
 * inserted.
 * If an error occurs, the global flag tmperr will be set to YES.
 */

getlstr(cp, lim)
Register char	*cp;		/* area to copy string to */
Register int	lim;		/* limiting length of string */
{
	Register int	c;	/* read character */
	Register char	*ncp;	/* pointer to converted expression */
	long		getsval();
	char		*ltoa();

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' || c == '\t')
		;

	/*
	 * Check that the next character is the '=' character.
	 */
	if (c != '=') {
		Glbl.tmperr = YES;
	}
	else {

		/*
		 * Now collect the string.
		 */
		while ((c = creadchar()) != EOFILE && c != ':' && c != '\n') {
			if (c != '#') {
				if (c == '\\') {
					c = esccnv();
				}
				if (lim > 0) {
					*cp++ = c;
					lim--;
				}
			}
			else {
				ncp = ltoa(getsval());
				while (*ncp != '\0') {
					if (lim > 0) {
						*cp++ = *ncp++;
						lim--;
					}
				}
				if ((c = creadchar()) != '#') {
					Glbl.tmperr = YES;
					break;
				}
			}
		}
	}
	backchar(c);

	return;
}	/* end of getlstr() */



/*
 * Get a string terminated by a newline or a colon from the input file.
 * An index to the string is returned.
 * This function is used to collect the optional data filename for a data
 * item.
 */

int
getdfn()
{
	Register int	start;		/* index to string */
	Register int	c;		/* read character */
	Register char	*cp;		/* pointer to converted expression */
	long		getsval();
	char		*ltoa();

	start = Filehead.wh_cssz;	/* save index to string */

	/*
	 * Skip leading blanks.
	 */
	while ((c = creadchar()) == ' ' && c == '\t')
		;

	/*
	 * Make sure that the next character is an '='.
	 */
	if (c != '=') {
		backchar(c);
		Glbl.tmperr = YES;
	}
	else {

		/*
		 * Collect the string.
		 */
		while ((c = creadchar()) != EOFILE && c != ':' && c != '\n') {
			if (c != '#') {
				if (c == '\\') {
					c = esccnv();
				}
				putchr(c);
			}
			else {
				cp = ltoa(getsval());
				while (*cp != '\0') {
					putchr(*cp++);
				}
				if ((c = creadchar()) != '#') {
					Glbl.tmperr = YES;
					break;
				}
			}
		}
		backchar(c);
		putchr('\0');
	}

	return(start);
}	/* end of getdfn() */



/*
 * Collect one or more strings separated by non-escaped commas from the input
 * file. Proceed until the end of the line is reached.
 * An index to an array of character string indices to the strings is returned.
 * The last element in the array is negative to indicate the end of the array.
 */

int
getmstr()
{
	Register int	start;		/* index to start of array */
	Register int	start1;		/* index to start of string */
	Register int	c;		/* character */
	Register char	*cp;		/* pointer to converted expression */
	long		getsval();
	char		*ltoa();

	start = Filehead.wh_cisz;		/* save start of index array */
	do {
		start1 = Filehead.wh_cssz;	/* save start of string */
		while ((c = creadchar()) != EOFILE && c != ',' && c != '\n') {
			if (c != '#') {
				if (c == '\\') {
					c = esccnv();
				}
				putchr(c);
			}
			else {
				cp = ltoa(getsval());
				while (*cp != '\0') {
					putchr(*cp++);
				}
				if ((c = creadchar()) != '#') {
					Glbl.tmperr = YES;
					goto error;
				}
			}
		}
		putchr('\0');		/* terminate the string */
		putindex(start1);
	} while (c != EOFILE && c != '\n');
error:
	backchar(c);
	putindex(-1);

	return(start);
}	/* end of getmstr() */



/*
 * Collect a string from the input file until the end of the current line.
 * An index to the string is returned and the string will be terminated
 * by a null character.
 */

int
getstr()
{
	Register int	start;		/* index to start of string */
	Register int	c;		/* character */
	Register char	*cp;		/* pointer to converted expression value */
	long		getsval();
	char		*ltoa();

	start = Filehead.wh_cssz;	/* save start of string */
	while ((c = creadchar()) != EOFILE && c != '\n') {
		if (c != '#') {
			if (c == '\\') {
				c = esccnv();
			}
			putchr(c);
		}
		else {
			cp = ltoa(getsval());
			while (*cp != '\0') {
				putchr(*cp++);
			}
			if ((c = creadchar()) != '#') {
				Glbl.tmperr = YES;
				break;
			}
		}
	}
	backchar(c);
	putchr('\0');

	return(start);
}	/* end of getstr() */



/*
 * Convert an escaped character (or an octal number) to the corresponding
 * character code. The escape character '\' is supposed to has been skipped.
 * The character code is returned.
 */

int
esccnv()
{
	Register int	c;	/* read character */
	Register int	n;	/* returned code */
	Register int	i;	/* counter */

	n = c = creadchar();
	if (c >= '0' && c <= '9') {

		/*
		 * It is an octal number.
		 */
		n = 0;
		i = 3;		/* max number of digits */
		do {
			n = 8 * n + c - '0';
		} while ((c = creadchar()) >= '0' && c <= '9' && --i > 0);
		backchar(c);
	}
	else {
		switch (c) {

		case 'n':		/* newline */
			n = '\n';
			break;

		case 't':		/* tab */
			n = '\t';
			break;

		case 'b':		/* backspace */
			n = '\b';
			break;

		case 'r':		/* carriage return */
			n = '\r';
			break;

		case 'f':		/* formfeed */
			n = '\f';
			break;

		case 'e':		/* escape */
			n = '\033';
			break;
		}
	}

	return(n);
}	/* end of esccnv() */



/*
 * This function adds a character to the string area.
 */

putchr(c)
int	c;		/* character to add */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	strblk	*sbp;		/* pointer to string block */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->sblkleft <= 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		sbp = (struct strblk *)allocmem(sizeof(struct strblk));
		if (glblp->sblkfirst == NULL) {
			glblp->sblkfirst = sbp;
		}
		else {
			glblp->sblkcur->sb_next = sbp;
		}
		glblp->sblkcur = sbp;
		glblp->sblknxt = &sbp->sb_blk[0];
		glblp->sblkleft = STRBLK;
	}

	/*
	 * Add the character.
	 */
	*(glblp->sblknxt)++ = c;
	Filehead.wh_cssz++;
	glblp->sblkleft--;

	return;
}	/* end of putchr() */



/*
 * This function adds a character string index to the index area.
 */

putindex(ind)
int	ind;		/* index to add */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	siblk	*ibp;		/* pointer to index block */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->siblkleft <= 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		ibp = (struct siblk *)allocmem(sizeof(struct siblk));
		if (glblp->siblkfirst == NULL) {
			glblp->siblkfirst = ibp;
		}
		else {
			glblp->siblkcur->ib_next = ibp;
		}
		glblp->siblkcur = ibp;
		glblp->siblknxt = &ibp->ib_blk[0];
		glblp->siblkleft = INDBLK;
	}

	/*
	 * Add the index.
	 */
	*(glblp->siblknxt)++ = ind;
	Filehead.wh_cisz++;
	glblp->siblkleft--;

	return;
}	/* end of putindex() */



/*
 * This function adds an action to the action area.
 */

putaction(code, par)
int	code;		/* action code */
int	par;		/* action parameter */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	actblk	*abp;		/* pointer to action block */
	char			*allocmem();

	glblp = &Glbl;
	if (glblp->ablkleft <= 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		abp = (struct actblk *)allocmem(sizeof(struct actblk));
		if (glblp->ablkfirst == NULL) {
			glblp->ablkfirst = abp;
		}
		else {
			glblp->ablkcur->ab_next = abp;
		}
		glblp->ablkcur = abp;
		glblp->ablknxt = &abp->ab_blk[0];
		glblp->ablkleft = ACTBLK;
	}

	/*
	 * Add the action.
	 */
	glblp->ablknxt->al_code = code;
	((glblp->ablknxt)++)->al_par = par;
	Filehead.wh_alsz++;
	glblp->ablkleft--;

	return;
}	/* end of putaction() */



/*
 * Get the value of a signed expression from the input file.
 */

long
getsval()
{
	Register struct	globals	*glblp;	/* pointer to global variables */

	glblp = &Glbl;
	glblp->experr = NO;
	glblp->udeferr = NO;
	glblp->diverr = NO;
	glblp->exptype = SIGNED;
	if (yyparse() != 0 || glblp->experr != NO) {
		dsperr(M_EXPERR);
	}
	else if (glblp->udeferr != NO) {
		dsperr(M_UNCON);
	}
	else if (glblp->diverr != NO) {
		dsperr(M_ZDIV);
	}

	return(glblp->resexpr);
}	/* end of getsval() */



/*
 * Get the value of an unsigned expression from the input file.
 */

unsigned long
getuval()
{
	Register struct	globals	*glblp;	/* pointer to global variables */

	glblp = &Glbl;
	glblp->experr = NO;
	glblp->udeferr = NO;
	glblp->diverr = NO;
	glblp->exptype = UNSIGNED;
	if (yyparse() != 0 || glblp->experr != NO) {
		dsperr(M_EXPERR);
	}
	else if (glblp->udeferr != NO) {
		dsperr(M_UNCON);
	}
	else if (glblp->diverr != NO) {
		dsperr(M_ZDIV);
	}

	return((unsigned long)glblp->resexpr);
}	/* end of getuval() */



/*
 * Get a decimal number from the input file.
 * On entry we know that the next character in the file is a decimal digit.
 */

long
getdec()
{
	Register long	n;		/* value */
	Register int	c;		/* read character */

	n = 0;
	while ((c = creadchar()) >= '0' && c <= '9') {
		n = 10 * n + c - '0';
	}
	backchar(c);

	return(n);
}	/* end of getdec() */



/*
 * Get an octal number from the input file.
 * On entry we know that the next character in the file is an octal digit.
 */

long
getoct()
{
	Register long	n;		/* value */
	Register int	c;		/* read character */

	n = 0;
	while ((c = creadchar()) >= '0' && c <= '9') {
		n = 8 * n + c - '0';
	}
	backchar(c);

	return(n);
}	/* end of getoct() */



/*
 * Get a hexadecimal number from the input file.
 */

long
gethex()
{
	Register long	n;		/* value */
	Register int	c;		/* read character */
	Register int	c1;		/* read character */

	n = 0;
	c1 = c = creadchar();
	if (c >= 'A' && c <= 'F') {
		c += 'a' - 'A';
	}
	if ((c < '0' || c > '9') && (c < 'a' || c > 'f')) {
		Glbl.experr = YES;		/* error */
	}
	else {
		do {
			if (c >= 'a') {
				c -= 'a' - 10;
			}
			else {
				c -= '0';
			}
			n = 16 * n + c;
			c1 = c = creadchar();
			if (c >= 'A' && c <= 'F') {
				c += 'a' - 'A';
			}
		} while ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'));
	}
	backchar(c1);

	return(n);
}	/* end of gethex() */



/*
 * Get a binary number from the input file.
 */

long
getbin()
{
	Register long	n;	/* value */
	Register int	c;	/* read character */

	n = 0;
	c = creadchar();
	if (c != '0' && c != '1') {
		Glbl.experr = YES;
	}
	else {
		do {
			n <<= 1;
			if (c == '1') {
				n |= 1;
			}
		} while ((c = creadchar()) == '0' || c == '1');
	}
	backchar(c);

	return(n);
}	/* end of getbin() */



/*
 * This function converts a long to an ASCII string. A pointer to the ASCII
 * string is returned.
 */

char *
ltoa(val)
Register long	val;
{
	Register int	minus;		/* negative value flag */
	Register char	*cp;		/* pointer into conversion buffer */
	static	 char	buf[32];	/* conversion buffer */

	cp = &buf[32-1];
	*cp = '\0';
	minus = NO;
	if (val < 0) {
		val = -val;
		minus = YES;
	}
	do {
		*--cp = val % 10 + '0';
	} while ((val /= 10) > 0);
	if (minus != NO) {
		*--cp = '-';
	}

	return(cp);
}	/* end of ltoa() */



/*
 * This function computes the value of a long to the power of an other long.
 */

long
ipower(a, b)
Register long	a;	/* mantissa */
Register long	b;	/* exponent */
{
	Register long	val;	/* resulting value */

	if (b < 0) {
		val = 0;
	}
	else {
		val = 1;
		if (b > 0) {
			do {
				val *= a;
			} while (--b > 0);
		}
	}

	return(val);
}	/* end of ipower() */



/*
 * This function computes the value of an unsigned long to the power of an
 * other unsigned long.
 */

unsigned long
uipower(a, b)
Register unsigned long	a;	/* mantissa */
Register unsigned long	b;	/* exponent */
{
	Register unsigned long	val;	/* resulting value */

	val = 1;
	if (b > 0) {
		do {
			val *= a;
		} while (--b > 0);
	}

	return(val);
}	/* end of uipower() */
