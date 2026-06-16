/* wshpp3.c */

/*
 * This file contains source code for the window shell preprocessor - wshpp.
 */

/* 1986-08-21, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	winfind()
 *	altfind()
 *	flagfind()
 *	headfind()
 *	iconfind()
 *	pntfind()
 *	bgndfind()
 *	cmapfind()
 *	fmapfind()
 *	palfind()
 *	strfind()
 *	dirfind()
 *	cmdfind()
 *	envfind()
 *	menufind()
 *	chofind()
 *	actfind()
 *	termfind()
 *	slpfind()
 *	fmskfind()
 *	ignfind()
 *	ptyfind()
 *	errfind()
 *	scanargs()
 *	getdtype()
 *	xoutput()
 *	referchk()
 *	constadd()
 *	getconst()
 *	cundef()
 */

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
 * Find a window data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct winlst *
winfind(n)
int	n;		/* number of window to find */
{
	Register struct	winlst	*wlp;	/* pointer to window data */

	wlp = Glbl.wdstart;
	while (wlp != NULL) {
		if (wlp->wl_no == n) {
			break;		/* found window */
		}
		wlp = wlp->wl_next;
	}

	return(wlp);
}	/* end of winfind() */



/*
 * Find a window alter data structure, given the number. Returns a pointer to
 * the structure or NULL if the structure is not present.
 */

struct altlst *
altfind(n)
int	n;		/* number of window alter data to find */
{
	Register struct	altlst	*alp;	/* pointer to window alter data */

	alp = Glbl.altstart;
	while (alp != NULL) {
		if (alp->al_no == n) {
			break;		/* found window */
		}
		alp = alp->al_next;
	}

	return(alp);
}	/* end of altfind() */



/*
 * Find a flags data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct flaglst *
flagfind(n)
int	n;		/* number of the flags to find */
{
	Register struct	flaglst	*flp;	/* pointer to flags data */

	flp = Glbl.flgstart;
	while (flp != NULL) {
		if (flp->fl_no == n) {
			break;		/* found flags */
		}
		flp = flp->fl_next;
	}

	return(flp);
}	/* end of flagfind() */



/*
 * Find a header data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct headlst *
headfind(n)
int	n;		/* number of the header to find */
{
	Register struct	headlst	*hlp;	/* pointer to header data */

	hlp = Glbl.hdstart;
	while (hlp != NULL) {
		if (hlp->hl_no == n) {
			break;		/* found header */
		}
		hlp = hlp->hl_next;
	}

	return(hlp);
}	/* end of headfind() */



/*
 * Find an icon data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct iconlst *
iconfind(n)
int	n;		/* number of the icon to find */
{
	Register struct	iconlst	*ilp;	/* pointer to icon data */

	ilp = Glbl.icstart;
	while (ilp != NULL) {
		if (ilp->il_no == n) {
			break;		/* found icon */
		}
		ilp = ilp->il_next;
	}

	return(ilp);
}	/* end of iconfind() */



/*
 * Find a mouse pointer data structure, given the number. Returns a pointer to
 * the structure or NULL if the structure is not present.
 */

struct pntlst *
pntfind(n)
int	n;		/* number of the pointer to find */
{
	Register struct	pntlst	*plp;	/* pointer to pointer data */

	plp = Glbl.pntstart;
	while (plp != NULL) {
		if (plp->pl_no == n) {
			break;		/* found pointer */
		}
		plp = plp->pl_next;
	}

	return(plp);
}	/* end of pntfind() */



/*
 * Find a background data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct bgndlst *
bgndfind(n)
int	n;		/* number of the background to find */
{
	Register struct	bgndlst	*blp;	/* pointer to background data */

	blp = Glbl.bgstart;
	while (blp != NULL) {
		if (blp->bl_no == n) {
			break;		/* found background */
		}
		blp = blp->bl_next;
	}

	return(blp);
}	/* end of bgndfind() */



/*
 * Find a colour map data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct cmaplst *
cmapfind(n)
int	n;		/* number of the colour map table to find */
{
	Register struct	cmaplst	*clp;	/* pointer to colour map table data */

	clp = Glbl.cmapstart;
	while (clp != NULL) {
		if (clp->cl_no == n) {
			break;		/* found colour map table */
		}
		clp = clp->cl_next;
	}

	return(clp);
}	/* end of cmapfind() */



/*
 * Find a font map table data structure, given the number. Returns a pointer
 * to the structure or NULL if the structure is not present.
 */

struct fmaplst *
fmapfind(n)
int	n;		/* number of the font map table to find */
{
	Register struct	fmaplst	*flp;	/* pointer to font map table data */

	flp = Glbl.fmapstart;
	while (flp != NULL) {
		if (flp->fl_no == n) {
			break;		/* found font map table */
		}
		flp = flp->fl_next;
	}

	return(flp);
}	/* end of fmapfind() */



/*
 * Find a palette table data structure, given the number. Returns a pointer to
 * the structure or NULL if the structure is not present.
 */

struct pallst *
palfind(n)
int	n;		/* number of the palette table to find */
{
	Register struct	pallst	*plp;	/* pointer to palette table data */

	plp = Glbl.palstart;
	while (plp != NULL) {
		if (plp->pl_no == n) {
			break;		/* found palette table */
		}
		plp = plp->pl_next;
	}

	return(plp);
}	/* end of palfind() */



/*
 * Find a string data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct strlst *
strfind(n)
int	n;		/* number of the string to find */
{
	Register struct	strlst	*slp;	/* pointer to string data */

	slp = Glbl.strstart;
	while (slp != NULL) {
		if (slp->sl_no == n) {
			break;		/* found string */
		}
		slp = slp->sl_next;
	}

	return(slp);
}	/* end of strfind() */



/*
 * Find a directory data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct dirlst *
dirfind(n)
int	n;		/* number of the directory to find */
{
	Register struct	dirlst	*dlp;	/* pointer to directory data */

	dlp = Glbl.dirstart;
	while (dlp != NULL) {
		if (dlp->dl_no == n) {
			break;		/* found the directory */
		}
		dlp = dlp->dl_next;
	}

	return(dlp);
}	/* end of dirfind() */



/*
 * Find a command data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct cmdlst *
cmdfind(n)
int	n;		/* number of the command to find */
{
	Register struct	cmdlst	*clp;	/* pointer to command data */

	clp = Glbl.cmdstart;
	while (clp != NULL) {
		if (clp->cl_no == n) {
			break;		/* found command */
		}
		clp = clp->cl_next;
	}

	return(clp);
}	/* end of cmdfind() */



/*
 * Find an environment data structure, given the number. Returns a pointer to
 * the structure or NULL if the structure is not present.
 */

struct envlst *
envfind(n)
int	n;		/* number of the environment to find */
{
	Register struct	envlst	*elp;	/* pointer to environment data */

	elp = Glbl.envstart;
	while (elp != NULL) {
		if (elp->el_no == n) {
			break;		/* found environment */
		}
		elp = elp->el_next;
	}

	return(elp);
}	/* end of envfind() */



/*
 * Find a menu data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct menulst *
menufind(n)
int	n;		/* number of the menu to find */
{
	Register struct	menulst	*mlp;	/* pointer to menu data */

	mlp = Glbl.menustart;
	while (mlp != NULL) {
		if (mlp->ml_no == n) {
			break;		/* found menu */
		}
		mlp = mlp->ml_next;
	}

	return(mlp);
}	/* end of menufind() */



/*
 * Find a choice data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct cholst *
chofind(n)
int	n;		/* number of the choice to find */
{
	Register struct	cholst	*clp;	/* pointer to choice data */

	clp = Glbl.chostart;
	while (clp != NULL) {
		if (clp->cl_no == n) {
			break;		/* found choice */
		}
		clp = clp->cl_next;
	}

	return(clp);
}	/* end of chofind() */



/*
 * Find an action data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct actlst *
actfind(n)
int	n;		/* number of the action to find */
{
	Register struct	actlst	*alp;	/* pointer to action data */

	alp = Glbl.actstart;
	while (alp != NULL) {
		if (alp->al_no == n) {
			break;		/* found action */
		}
		alp = alp->al_next;
	}

	return(alp);
}	/* end of actfind() */



/*
 * Find a terminal data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct termlst *
termfind(n)
int	n;		/* number of the terminal to find */
{
	Register struct	termlst	*tlp;	/* pointer to terminal data */

	tlp = Glbl.termstart;
	while (tlp != NULL) {
		if (tlp->tl_no == n) {
			break;		/* found terminal */
		}
		tlp = tlp->tl_next;
	}

	return(tlp);
}	/* end of termfind() */



/*
 * Find a sleep data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct slplst *
slpfind(n)
int	n;		/* number of the sleep item to find */
{
	Register struct	slplst	*slp;	/* pointer to sleep data */

	slp = Glbl.slpstart;
	while (slp != NULL) {
		if (slp->sl_no == n) {
			break;		/* found sleep item */
		}
		slp = slp->sl_next;
	}

	return(slp);
}	/* end of slpfind() */



/*
 * Find a filemask data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct fmsklst *
fmskfind(n)
int	n;		/* number of the filemask to find */
{
	Register struct	fmsklst	*flp;	/* pointer to filemask data */

	flp = Glbl.fmskstart;
	while (flp != NULL) {
		if (flp->fl_no == n) {
			break;		/* found filemask */
		}
		flp = flp->fl_next;
	}

	return(flp);
}	/* end of fmskfind() */



/*
 * Find an ignore data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct ignlst *
ignfind(n)
int	n;		/* number of the ignore data to find */
{
	Register struct	ignlst	*ilp;	/* pointer to ignore data */

	ilp = Glbl.ignstart;
	while (ilp != NULL) {
		if (ilp->il_no == n) {
			break;		/* found ignore data */
		}
		ilp = ilp->il_next;
	}

	return(ilp);
}	/* end of ignfind() */



/*
 * Find a priority data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct ptylst *
ptyfind(n)
int	n;		/* number of the priority data to find */
{
	Register struct	ptylst	*plp;	/* pointer to priority data */

	plp = Glbl.ptystart;
	while (plp != NULL) {
		if (plp->pl_no == n) {
			break;		/* found priority data */
		}
		plp = plp->pl_next;
	}

	return(plp);
}	/* end of ptyfind() */



/*
 * Find an error data structure, given the number. Returns a pointer to the
 * structure or NULL if the structure is not present.
 */

struct errlst *
errfind(n)
int	n;		/* number of the error to find */
{
	Register struct	errlst	*elp;	/* pointer to error data */

	elp = Glbl.errstart;
	while (elp != NULL) {
		if (elp->el_no == n) {
			break;		/* found error */
		}
		elp = elp->el_next;
	}

	return(elp);
}	/* end of errfind() */



/*
 * Scan and convert the command arguments.
 */

scanargs(cpp)
Register char	**cpp;		/* pointer to command argument list */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	char	*s;		/* pointer to a command argument */
	Register struct	xdata	*xdp;		/* pointer to output files data */
	Register struct	xdata	*xcurp;		/* pointer to last output file data */
	char			*allocmem();

	glblp = &Glbl;
	while ((s = *++cpp) != NULL) {
		if (*s != '-') {
			glblp->infile = s;
		}
		else {
			while (*++s != '\0') {
				if (*s == 'n') {
					glblp->nopt = YES;
				}
				else if (*s == 'q') {
					glblp->qopt = YES;
				}
				else if (*s == 'o' && *(s + 1) == '\0') {
					if ((glblp->outfile = *++cpp) == NULL) {
						errexit(M_FNM);	/* output file name missing */
					}
				}
				else if (*s != 'x' || *(s + 1) != '\0') {
					errexit(M_ILLOPT);	/* illegal option */
				}
				else {
					if (*++cpp == NULL) {
						errexit(M_DTM);	/* data type missing */
					}
					xdp = (struct xdata *)allocmem(sizeof(struct xdata));
					if (glblp->xstart == NULL) {
						glblp->xstart = xdp;	/* first item */
					}
					else {
						xcurp->x_next = xdp;
					}
					xcurp = xdp;
					if (getdtype(*cpp, xdp) != OK) {
						errexit(M_IDT);	/* illegal data type */
					}
					if ((xdp->x_fname = *++cpp) == NULL) {
						errexit(M_FNM);	/* file name missing */
					}
				}
			}
		}
	}

	return;
}	/* end of scanargs() */



/*
 * Get a datatype specified in the command line. Returns OK if it is a valid
 * data type, else ERROR.
 */

int
getdtype(s, xdp)
char			*s;		/* command arg to investigate */
Register struct	xdata	*xdp;		/* to obtain result */
{
	Register struct	itemlst	*ilp;	/* pointer into list of item names */
	Register	int	*aip;	/* pointer into list of allowed argument items */
	Register	char	*cp;
	Register	char	*lblp;	/* pointer to label name */
	Register	int	len;	/* length of item name */

	ilp = &Items[0];
	while ((cp = ilp->il_name) != NULL) {
		len = strlen(cp);
		if (strncmp(s, cp, len) == 0) {

			/*
			 * Check if it is an allowed argument item.
			 */
			aip = &Argitems[0];
			while (*aip >= 0 && *aip != ilp->il_code) {
				aip++;
			}
			if (*aip < 0) {
				break;		/* error */
			}
			cp = s + len;
			while (*cp == ' ' || *cp == '\t') {
				cp++;
			}
			lblp = cp;
			xdp->x_type = *aip;

			/*
			 * Extract the label.
			 */
			while ((*cp >= '0' && *cp <= '9') || (*cp >= 'A' && *cp <= 'Z') || *cp == '_') {
				cp++;
			}
			if (*cp != '\0' || lblp == cp) {
				break;		/* error */
			}
			xdp->x_no = labelno(lblp, *aip, 0);
			return(OK);
		}
		ilp++;
	}

	return(ERROR);
}	/* end of getdtype() */



/*
 * Output all the single structures specified in the command line.
 */

xoutput()
{
	Register struct	xdata	*xdp;		/* data of items to output */
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	char	*s;		/* pointer to various things */
	Register	int	size;		/* size of item to output */
	Register	int	fd;		/* file descriptor */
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

	glblp = &Glbl;
	xdp = glblp->xstart;
	
	while (xdp != NULL) {
		s = NULL;

		switch (xdp->x_type) {

		case WIN_ITM:		/* a window data structure */
			s = (char *)winfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct winlst *)s)->wl_dat.wi_win;
				size = sizeof(struct windat);
			}
			break;

		case ALT_ITM:		/* a window alter data structure */
			s = (char *)altfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct altlst *)s)->al_dat.ai_alt;
				size = sizeof(struct waltdat);
			}
			break;

		case FLG_ITM:		/* flags data structure */
			s = (char *)flagfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct flaglst *)s)->fl_dat.fi_flg;
				size = sizeof(struct flgdata);
			}
			break;

		case HEAD_ITM:		/* a window header data structure */
			s = (char *)headfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct headlst *)s)->hl_dat.hi_hd;
				size = sizeof(struct headata);
			}
			break;

		case ICON_ITM:		/* an icon data structure */
			s = (char *)iconfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct iconlst *)s)->il_dat.ii_ic;
				size = sizeof(struct icondat);
			}
			break;

		case PNT_ITM:		/* a mouse pointer data structure */
			s = (char *)pntfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct pntlst *)s)->pl_dat.pi_pnt;
				size = sizeof(struct mousdat);
			}
			break;

		case BG_ITM:		/* background data structure */
			s = (char *)bgndfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct bgndlst *)s)->bl_dat.bi_bg;
				size = sizeof(struct bgdata);
			}
			break;

		case CMAP_ITM:		/* colour map table data structure */
			s = (char *)cmapfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct cmaplst *)s)->cl_dat.ci_map;
				size = sizeof(struct colmap);
			}
			break;

		case FMAP_ITM:		/* font map table data structure */
			s = (char *)fmapfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct fmaplst *)s)->fl_dat.fi_map;
				size = sizeof(struct fontmap);
			}
			break;

		case PAL_ITM:		/* palette table data structure */
			s = (char *)palfind(xdp->x_no);
			if (s != NULL) {
				s = (char *)&((struct pallst *)s)->pl_dat.pi_tbl[0];
				size = 3 * 256 * sizeof(unsigned char);
			}
			break;
		}

		/*
		 * Save the structure if it was present.
		 */
		if (s == NULL) {
			itmundef(xdp->x_type, xdp->x_no);
		}
		else {
			if (*(xdp->x_fname) == '-' && *(xdp->x_fname + 1) == '\0') {
				fd = STDOUT;
			}
			else if ((fd = creat(xdp->x_fname, PERMISSION)) < 0) {
				errname(M_FTCF, xdp->x_fname);	/* failed to create */
			}
			if (fd >= 0) {
				if (write(fd, s, size) != size) {
					if (fd != STDOUT) {
						close(fd);	/* failed to write */
						unlink(xdp->x_fname);
					}
					errname(M_FTWF, xdp->x_fname);
				}
				else if (fd != STDOUT && glblp->qopt == NO) {
					msgname(M_SAVFIL, xdp->x_fname);
				}
			}
		}

		/*
		 * The next structure to write out.
		 */
		xdp = xdp->x_next;
	}

	return;
}	/* end of xoutput() */



/*
 * Check that all refered items does exist.
 * If not, the global error flag - errflag - is set.
 */

referchk()
{
	Register struct	labeldt	*ldp;	/* pointer to label data */

	if (Filehead.wh_init < 0) {
		errmsg(M_MINIT);	/* no init item specified */
	}

	ldp = Glbl.lblstart;
	while (ldp != NULL) {
		if ((ldp->lb_flgs & (L_DEFINE | L_REFER)) == L_REFER) {

			/*
			 * Found a reference to an undefined item.
			 */
			notdefmsg(ldp->lb_code, ldp->lb_strp);
		}
		ldp = ldp->lb_next;
	}

	return;
}	/* end of referchk() */



/*
 * This function adds a new constant to the constant list.
 */

constadd(cnp, val)
Register char	*cnp;	/* pointer to constant name */
long		val;	/* value of constant */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	constdt	*cdp;		/* pointer into constant list */
	Register struct	constdt	*cdpsav;	/* pointer to free entry */
	char			*allocmem();

	cdpsav = NULL;
	glblp = &Glbl;
	cdp = glblp->cdstart;
	while (cdp != NULL) {
		if (cdp->co_flags & C_FREE) {
			if (cdpsav == NULL) {
				cdpsav = cdp;
			}
		}
		else if (strcmp(cnp, cdp->co_strp) == 0) {

			/*
			 * The constant is already defined, display a warning.
			 */
			redefine(cnp);
			break;
		}
		cdp = cdp->co_next;
	}
	if (cdp == NULL) {
		if (cdpsav != NULL) {
			cdp = cdpsav;
		}
		else {
			cdp = (struct constdt *)allocmem(sizeof(struct constdt));
			if (glblp->cdstart == NULL) {
				glblp->cdstart = cdp;
			}
			else {
				glblp->cdcur->co_next = cdp;
			}
			glblp->cdcur = cdp;
		}
	}

	cdp->co_strp = cnp;
	cdp->co_val = val;
	cdp->co_flags = 0;

	return;
}	/* end of constadd() */



/*
 * This function finds the value of a constant. It returns NO if the constant
 * is defined, otherwise YES.
 */

int
getconst(cp, vp)
char	*cp;		/* pointer to name of constant */
long	*vp;		/* where to put the value of the constant */
{
	Register struct	constdt	*cdp;	/* pointer into constant list */

	cdp = Glbl.cdstart;
	while (cdp != NULL) {
		if ((cdp->co_flags & C_FREE) == 0 && strcmp(cp, cdp->co_strp) == 0) {
			*vp = cdp->co_val;
			return(NO);
		}
		cdp = cdp->co_next;
	}
	*vp = 0;

	return(YES);
}	/* getconst() */



/*
 * This function "undefines" a constant.
 */

cundef(cp)
char	*cp;		/* pointer to name of constant */
{
	Register struct	constdt	*cdp;	/* pointer into constant list */

	cdp = Glbl.cdstart;
	while (cdp != NULL) {
		if ((cdp->co_flags & C_FREE) == 0 && strcmp(cp, cdp->co_strp) == 0) {
			cdp->co_flags |= C_FREE;
			/* We can't free the memory occupied by the constant */
			/* name since it is possible that a predefined constant */
			/* gets undefined. */
			break;
		}
		cdp = cdp->co_next;
	}

	return;
}	/* cundef() */
