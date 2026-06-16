/* doicons.c */

/*
 * This file contains functions to perform things when an icon command has
 * been given.
 */

/* 1986-10-30, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	reprange()
 *	eschand()
 *	editpixels()
 *	setzoom()
 *	baseline()
 *	crange()
 *	matrixsz()
 *	loadref()
 *	savfont()
 *	reftowrk()
 *	rctowrk()
 *	symrtow()
 *	editnxt()
 *	insedit()
 *	symzoom()
 *	cwrotate()
 *	ccwrotate()
 *	symleft()
 *	symright()
 *	symdown()
 *	symup()
 *	leftdown()
 *	leftup()
 *	rightdown()
 *	rightup()
 *	mvsetup()
 *	mvredraw()
 *	wtoecod()
 *	etowcod()
 *	rtowcod()
 *	repeat()
 *	reditsz()
 *	edredraw()
 *	drawedit()
 *	getfname()
 *	modfname()
 *	getval()
 *	clredit()
 *	drawpixel()
 */

#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<mmr.h>
#include	<dwinc.h>
#include	<vg100io.h>
#include	"fonted_defs.h"
#include	"fonted_type.h"
#include	"fonted_glbl.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function is called when a command shall be repeated for all symbols
 * in the current range.
 */

reprange(funcp)
int	(*funcp)();	/* function to execute for all symbols */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	syminfo	*sip;		/* pointer to symbol info */
	Register struct	syminfo	*sipsav;	/* pointer to saved edit area */
	Register	int	x;		/* x symbol coordinate */
	Register	int	y;		/* y symbol coordinate */
	Register	int	size;		/* symbol bitmap word size */
	int			seditcode;	/* save of 'Glbl.editcode' */
	int			snxtins;	/* save of 'Glbl.nxtins' */
	int			snxtedit;	/* save of 'Glbl.nxtedit' */
	short			seamod;		/* save of 'Glbl.eamod' */
	struct		syminfo	*allocsym();

	/*
	 * First clear the edit area and save the symbol in the edit area.
	 */
	clredit();
	glblp = &Glbl;
	if ((sip = (struct syminfo *)m_find(MR_SYMB, EDITSYM)) == NULL) {
		sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode);
	}
	if (sip != NULL) {
		size = sip->si_bmsz.s_x * sip->si_bmsz.s_y;
		size /= WORDBITS;
		if ((sipsav = allocsym(SAVESYM, size)) == NULL) {
			memerr();
			return;
		}
		cpmem((char *)sip, (char *)sipsav, sizeof(struct syminfo) + size * sizeof(word));
		sipsav->si_code = EDITSYM;
		m_free(MR_SYMB, EDITSYM);
	}

	/*
	 * Save some parameters so we can restore them later.
	 */
	seditcode = glblp->editcode;
	snxtins = glblp->nxtins;
	snxtedit = glblp->nxtedit;
	seamod = glblp->eamod;

	/*
	 * Now we are ready to execute the command on all symbols in range.
	 */
	glblp->editcode = NOTSYM;
	glblp->nxtedit = glblp->mincode;
	glblp->eamod = NO;
	glblp->errflag = NO;
	x = glblp->maxcode - glblp->mincode;
	do {
		editnxt();
		(*funcp)();
		insedit();
	} while (--x >= 0 && glblp->errflag == NO);

	/*
	 * Restore the edit area.
	 */
	clredit();
	glblp->editcode = seditcode;
	glblp->nxtins = snxtins;
	glblp->nxtedit = snxtedit;
	glblp->eamod = seamod;
	m_free(MR_SYMB, EDITSYM);
	if (sip != NULL) {
		if ((sip = allocsym(EDITSYM, size)) == NULL) {
			memerr();
		}
		else {
			cpmem((char *)sipsav, (char *)sip, sizeof(struct syminfo) + size * sizeof(word));
			wcolor(glblp->woutstream, glblp->wfcol);
			y = glblp->yredsz;
			while (--y >= 0) {
				x = glblp->xredsz;
				while (--x >= 0) {
					if (bittst(sip, x, y) != 0) {
						drawpixel(x, y);
					}
				}
			}
		}
		m_free(MR_SYMB, SAVESYM);
	}
	dspparam();
	wflush(glblp->woutstream);

	return;
}	/* end of reprange() */



/*
 * Come here when an escape character has been received on the input stream.
 */

eschand()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	WINDOW	*wpin;		/* pointer to window input stream */
	Register	int	c;		/* read character */
	Register	short	x;		/* mouse position - x */
	Register	short	y;		/* mouse position - y */
	Register	int	buttons;	/* mouse button status */

	glblp = &Glbl;
	wpin = glblp->winstream;
	if ((c = wgetc(wpin)) == ':') {
		x = 0;
		while ((c = wgetc(wpin)) >= '0' && c <= '9') {
			x = 10 * x + c - '0';
		}
		if (c == ';') {
			y = 0;
			while ((c = wgetc(wpin)) >= '0' && c <= '9') {
				y = 10 * y + c - '0';
			}
			if (c == ';' && (buttons = c = wgetc(wpin)) >= '0' &&
			    c <= '3' && (c = wgetc(wpin)) == MOUSREP) {

				/*
				 * We have received a mouse report sequence.
				 */
				if ((buttons & MB_LEFT) && x >= (short)glblp->prleft &&
				    x < (short)glblp->prright && y >= (short)glblp->prdown &&
				    y < (short)glblp->prup) {

					/*
					 * We point into the edit area and the
					 * left mouse button is pressed.
					 */
					glblp->getquit = NO;
					if (glblp->qflag != NO || glblp->mflag != NO) {
						cleanup();
					}
					if (glblp->repflag != NO) {
						repeat();	/* turn off repeat */
					}
					editpixels(x, y);
					glblp->eamod = YES;
					glblp->lastcmd = NOTCMD;
				}
				wputstr(glblp->woutstream, "\033:8M");
				wflush(glblp->woutstream);
				return;
			}
		}
	}
	wungetc(c, wpin);

	return;
}	/* end of eschand() */



/*
 * Edit pixels in the raster edit area.
 */

editpixels(x, y)
Register short	x;	/* initial x pixel coordinate */
Register short	y;	/* initial y pixel coordinate */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	WINDOW	*wpin;		/* pointer to window input stream */
	Register	WINDOW	*wpout;		/* pointer to window output stream */
	Register struct	syminfo	*sip;		/* pointer to symbol info */
	struct		syminfo	*sipnew;	/* pointer to new symbol info */
	Register	int	c;		/* read character */
	Register	int	px;		/* symbol x pixel coordinate */
	Register	int	py;		/* symbol y pixel coordinate */
	Register	int	pxold;		/* save of 'px' */
	Register	int	pyold;		/* save of 'py' */
	int			edflag;		/* clear or set pixels flag */
	struct		syminfo	*allocsym();
	struct		syminfo	*bitset();

	glblp = &Glbl;
	wpin = glblp->winstream;
	wpout = glblp->woutstream;

	/*
	 * Find out if the pixel we are pointing to is cleared or set.
	 */
	px = (x - glblp->prleft) / RASTWIDTH;
	py = (y - glblp->prdown) / RASTWIDTH;
	if ((sip = (struct syminfo *)m_find(MR_SYMB, EDITSYM)) == NULL) {
		if ((sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode)) == NULL) {
			c = (glblp->xredsz + WORDBITS - 1) / WORDBITS;
			if ((sip = allocsym(EDITSYM, c * glblp->yredsz)) == NULL) {
				return;		/* failed to allocate memory */
			}
			sip->si_org.p_x = 0;
			sip->si_org.p_y = 0;
			sip->si_bmsz.s_x = c * WORDBITS;
			sip->si_bmsz.s_y = glblp->yredsz;
		}
		else {
			c = sip->si_bmsz.s_x * sip->si_bmsz.s_y;
			c /= WORDBITS;
			if ((sipnew = allocsym(EDITSYM, c)) == NULL) {
				return;		/* failed to allocate memory */
			}
			cpmem((char *)sip, (char *)sipnew, sizeof(struct syminfo) + c * sizeof(word));
			sip = sipnew;
		}
		sip->si_code = EDITSYM;
	}
	if (bittst(sip, px, py) != 0) {
		edflag = CLEAR;
		wcolor(wpout, glblp->wbcol);
	}
	else {
		edflag = SET;
		wcolor(wpout, glblp->wfcol);
	}

	/*
	 * Now we are ready to go into the loop where we clear or set pixels
	 * until the left mouse button is released.
	 */
	pxold = pyold = -1;
	do {
		if (x >= (short)glblp->prleft && x < (short)glblp->prright &&
		    y >= (short)glblp->prdown && y < (short)glblp->prup) {

			/*
			 * We point into the raster edit area.
			 */
			px = (x - glblp->prleft) / RASTWIDTH;
			py = (y - glblp->prdown) / RASTWIDTH;
			if (px != pxold || py != pyold) {
				c = NO;
				if (edflag == CLEAR) {
					bitclr(sip, px, py);
				}
				else {
					if ((sipnew = bitset(sip, px, py)) == NULL) {
						c = YES;	/* memory allocation failure */
					}
					else if (sipnew != sip) {
						m_free1((char *)sip);
						sip = sipnew;
					}
				}
				if (c == NO) {
					drawpixel(px, py);
					pxold = px;
					pyold = py;
				}
			}
		}
		wputstr(wpout, "\033:7M");
		wflush(wpout);

		/*
		 * Wait for the next mouse change.
		 */
		for ( ; ; ) {
			while ((c = wgetc(wpin)) != ESC)
				;
			if ((c = wgetc(wpin)) == ':') {
				x = 0;
				while ((c = wgetc(wpin)) >= '0' && c <= '9') {
					x = 10 * x + c - '0';
				}
				if (c == ';') {
					y = 0;
					while ((c = wgetc(wpin)) >= '0' && c <= '9') {
						y = 10 * y + c - '0';
					}
					if (c == ';' && (px = c = wgetc(wpin)) >= '0' &&
					    c <= '3' && (c = wgetc(wpin)) == MOUSREP) {

						/*
						 * It was a mouse report.
						 */
						break;
					}
				}
			}
			wungetc(c, wpin);
		}
	} while (px & MB_LEFT);

	return;
}	/* end of editpixels() */



/*
 * This function is used to get new zoom factors.
 */

setzoom()
{
	Register int	x;	/* horizontal zoom factor */
	Register int	y;	/* vertical zoom factor */
	Register char	*cp;	/* pointer to error message */

	if ((x = getval("Horizontal factor: ", 0)) < 0 ||
	    (y = getval("Vertical factor: ", 25 * Glbl.xfontsz)) < 0) {
		ignored();
	}
	else {
		cp = NULL;
		if (x == 0) {
			cp = "Illegal horizontal zoom factor";
		}
		else if (y == 0) {
			cp = "Illegal vertical zoom factor";
		}
		else if (x > MAXZOOM) {
			cp = "Too big horizontal zoom factor";
		}
		else if (y > MAXZOOM) {
			cp = "Too big vertical zoom factor";
		}
		if (cp != NULL) {
			dspmsg(YES, cp, (char *)NULL);
		}
		else {
			Glbl.xzoom = x;
			Glbl.yzoom = y;
			dspparam();
			wflush(Glbl.woutstream);
		}
	}

	return;
}	/* end of setzoom() */




/*
 * This function is used to get the new position of the baseline.
 */

baseline()
{
	Register int	val;	/* new baseline */

	if ((val = getval("Baseline: ", 0)) < 0) {
		ignored();
	}
	else {
		if (val >= Glbl.yredsz) {
			dspmsg(YES, "Value too big", (char *)NULL);
		}
		else {
			Glbl.baseline = val;
			dspparam();
			wflush(Glbl.woutstream);
		}
	}

	return;
}	/* end of baseline() */



/*
 * This function is used to get a new code range.
 */

crange()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	min;	/* min code */
	Register	int	max;	/* max code */

	glblp = &Glbl;
	if ((min = getval("Min code: ", 0)) < 0 ||
	    (max = getval("Max code: ", 16 * glblp->xfontsz)) < 0) {
		ignored();
	}
	else {
		if (min < MINCODE || max > MAXCODE || min > max) {
			dspmsg(YES, "Illegal code range", (char *)NULL);
		}
		else {
			glblp->mincode = min;
			glblp->maxcode = max;
			if (glblp->nxtedit < min || glblp->nxtedit > max) {
				glblp->nxtedit = min;
			}
			dspparam();
			wflush(glblp->woutstream);
		}
	}

	return;
}	/* end of crange() */



/*
 * This function is used to change the size of the symbol matrix.
 */

matrixsz()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	x;	/* new width of matrix */
	Register	int	y;	/* new height of matrix */

	glblp = &Glbl;
	if ((x = getval("Matrix width: ", 0)) < 0 ||
	    (y = getval("Matrix height: ", 20 * glblp->xfontsz)) < 0) {
		ignored();
	}
	else {
		if (x > glblp->mxsz || y > glblp->mysz) {
			dspmsg(YES, "Too big matrix size", (char *)NULL);
		}
		else if (x == 0 || y == 0) {
			dspmsg(YES, "Too small matrix size", (char *)NULL);
		}
		else if (x != glblp->xredsz || y != glblp->yredsz) {
			reditsz(x, y);
			if (y <= glblp->baseline) {
				glblp->baseline = y - 1;
			}
			dspparam();
			wflush(glblp->woutstream);
		}
	}

	return;
}	/* end of matrixsz() */



/*
 * Load a font file into the reference area.
 */

loadref()
{
	Register	char	*cp;		/* pointer to name of font file */
	Register struct	chargen	*cghp;		/* pointer to new character generator header */
	Register struct	chargen	*cgholdp;	/* pointer to old character generator header */
	Register	int	fd;		/* file descriptor */
	Register	long	size;		/* size of bitmap area */
	struct		chargen	cghead;		/* used to load character generator header */
	char			*getfname();
	char			*modfname();

	if ((cp = getfname("Input File: ")) == NULL) {
		ignored();
	}
	else if ((fd = open((cp = modfname(cp)), 0)) < 0) {
		dspmsg(YES, "Failed to open ", cp);
	}
	else if (read(fd, (char *)&cghead, sizeof(struct chargen)) != sizeof(struct chargen) ||
		 cghead.cg_magic != CG_MAGIC || cghead.cg_xfbs <= 0 ||
		 cghead.cg_yfbs <= 0 || cghead.cg_min > cghead.cg_max ||
		 cghead.cg_min < MINCODE || cghead.cg_max > MAXCODE) {
		goto illformat;		/* illegal format */
	}
	else {

		/*
		 * Compute the size of the bitmap and get a pointer to the
		 * old contents of the reference area (if anything).
		 */
		size = (cghead.cg_xfbs + WORDBITS - 1) / WORDBITS;
		size *= sizeof(word) * cghead.cg_yfbs;
		size *= cghead.cg_max - cghead.cg_min + 1;
		cgholdp = (struct chargen *)m_find(MR_REF, 0);

		/*
		 * Allocate new memory for the reference area.
		 */
		if ((cghp = (struct chargen *)m_alloc((long)(sizeof(struct chargen) + size + 2),
		    MR_REF, 0)) == NULL) {
			dspmsg(YES, "Not enough memory to load ", cp);
			close(fd);
			return;
		}

		/*
		 * Read the bitmap.
		 */
		if (read(fd, (char *)(cghp + 1), (int)(size + 2)) != size) {
			m_free1((char *)cghp);		/* illegal format */
			goto illformat;
		}
		close(fd);
		*cghp = cghead;
		if (cgholdp != NULL) {
			m_free1((char *)cgholdp);	/* free old reference area */
		}
		Glbl.nxtrtow = cghead.cg_min;
		dspparam();
		dspmsg(NO, "Loaded ", cp);
	}

	return;

illformat:		/* come here when illegal format of font file */
	dspmsg(YES, cp, " is of illegal format");
	close(fd);
	return;
}	/* end of loadref() */



/*
 * This function saves the contents of the work area as a font file.
 */

savfont()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	chargen	*cghp;	/* pointer to font file header */
	Register	char	*cp;	/* pointer to file name */
	Register	int	size;	/* size of font file */
	Register	int	fd;	/* file descriptor */
	char			*getfname();
	char			*modfname();

	glblp = &Glbl;
	if (glblp->hupsig != NO) {
		cp = HUPFILE;
	}
	else if ((cp = getfname("Output File: ")) == NULL) {
		ignored();
		return;
	}
	cp = modfname(cp);

	/*
	 * Allocate space for the area used to construct the font.
	 */
	size = (glblp->xredsz + WORDBITS - 1) / WORDBITS;
	size *= glblp->yredsz * sizeof(word);
	size *= glblp->maxcode - glblp->mincode + 1;
	size += sizeof(struct chargen);
	if ((cghp = (struct chargen *)m_alloc((long)size, MR_TEMP, 0)) == NULL) {
		memerr();
	}
	else {
		crffile(cghp);
		if ((fd = creat(cp, PROTMOD)) < 0) {
			dspmsg(YES, "Cannot create ", cp);
		}
		else if (write(fd, (char *)cghp, size) != size) {
			dspmsg(YES, "Failed to write ", cp);
			close(fd);
			unlink(cp);
		}
		else {
			close(fd);
			dspmsg(NO, "Saved ", cp);
			glblp->wamod = NO;
		}
		m_free(MR_TEMP, 0);
	}

	return;
}	/* end of savfont() */



/*
 * First delete all the symbols in the work area and then copy all the symbols
 * in the reference area to the work area. Finally the first character in
 * the reference area is chosen for editing.
 */

reftowrk()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	chargen	*cghp;	/* pointer to character generator header */
	Register	int	code;	/* symbol code */
	Register	int	xsz;	/* width */
	Register	int	ysz;	/* height */

	if ((cghp = (struct chargen *)m_find(MR_REF, 0)) == NULL) {
		dspmsg(YES, "No reference font loaded", (char *)NULL);
	}
	else {

		/*
		 * Modify parameters so they coincide with the reference area
		 * font.
		 */
		glblp = &Glbl;
		glblp->mincode = cghp->cg_min;
		glblp->maxcode = cghp->cg_max;
		if ((xsz = cghp->cg_xfbs) > glblp->mxsz) {
			xsz = glblp->mxsz;
		}
		if ((ysz = cghp->cg_yfbs) > glblp->mysz) {
			ysz = glblp->mysz;
		}
		if ((glblp->baseline = cghp->cg_bas) >= ysz) {
			glblp->baseline = ysz - 1;
		}
		if (xsz == glblp->xredsz && ysz == glblp->yredsz) {
			clredit();
		}
		glblp->editcode = glblp->mincode;
		if ((glblp->nxtedit = glblp->editcode + 1) > glblp->maxcode) {
			glblp->nxtedit = glblp->maxcode;
		}
		glblp->nxtins = glblp->editcode;

		/*
		 * Free all the symbols in the work area.
		 */
		m_tfree(MR_SYMB);

		/*
		 * Insert all the symbols in the reference area into the
		 * work area.
		 */
		for (code = cghp->cg_min ; code <= cghp->cg_max ; code++) {
			if (symrtow(code, code) != OK) {
				memerr();
				break;
			}
		}
		if (xsz == glblp->xredsz && ysz == glblp->yredsz) {
			drawedit();
		}
		else {
			reditsz(xsz, ysz);
		}

		/*
		 * Display the new parameters.
		 */
		dspparam();
		dspmsg(NO, "Copied reference area to work area", (char *)NULL);
		glblp->wamod = NO;
		glblp->eamod = NO;
	}

	return;
}	/* end of reftowrk() */



/*
 * Insert a symbol from the reference area into the work area.
 */

rctowrk()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	chargen	*cghp;	/* pointer to font file header */
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	Register struct	syminfo	*esip;	/* pointer to edit area symbol info */
	Register	int	size;	/* word size of symbol */
	struct		syminfo	*allocsym();

	glblp = &Glbl;
	if ((cghp = (struct chargen *)m_find(MR_REF, 0)) == NULL) {
		dspmsg(YES, "No reference font loaded", (char *)NULL);
	}
	else {
		if (glblp->editcode == glblp->nxtrtow &&
		    (struct syminfo *)m_find(MR_SYMB, EDITSYM) == NULL) {

			/*
			 * We must to make a copy of the symbol currently
			 * being edited, otherwise we may fail to redraw
			 * the edit area later on.
			 */
			if ((sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode)) != NULL) {
				size = sip->si_bmsz.s_x * sip->si_bmsz.s_y;
				size /= WORDBITS;
				if ((esip = allocsym(EDITSYM, size)) == NULL) {
					memerr();
					return;
				}
				cpmem((char *)sip, (char *)esip,
				      sizeof(struct syminfo) + size * sizeof(word));
				esip->si_code = EDITSYM;
			}
		}
		if (symrtow(glblp->nxtrtow, glblp->nxtrtow) != OK) {
			memerr();
		}
		else {
			if (++(glblp->nxtrtow) > cghp->cg_max) {
				glblp->nxtrtow = cghp->cg_min;
			}
			dspparam();
			dspmsg(NO, "Copied", (char *)NULL);
			glblp->wamod = YES;
		}
	}

	return;
}	/* end of rctowrk() */



/*
 * Copy a symbol in the reference area to the work area.
 * An error code is returned or OK if no errors.
 */

int
symrtow(rcode, wcode)
int	rcode;		/* reference area symbol code */
int	wcode;		/* work area symbol code */
{
	Register	word	*swp;	/* used to copy bitmap */
	Register	word	*dwp;	/* used to copy bitmap */
	Register struct	syminfo	*nsip;	/* new work area symbol */
	struct		syminfo	*osip;	/* possible old work area symbol */
	Register struct	chargen	*cghp;	/* pointer to reference area header */
	Register	int	wsize;	/* width in units of words of symbol bitmap */
	Register	int	size;	/* size in units of words of symbol bitmap */

	if ((cghp = (struct chargen *)m_find(MR_REF, 0)) == NULL ||
	    cghp->cg_min > rcode || cghp->cg_max < rcode) {
		return(NOSYMB);		/* no such symbol */
	}

	/*
	 * Save a pointer to a possible old work area symbol with the same
	 * symbol code.
	 */
	osip = (struct syminfo *)m_find(MR_SYMB, wcode);

	/*
	 * Compute the size of the bitmap and allocate space for the new
	 * symbol.
	 */
	wsize = (cghp->cg_xfbs + WORDBITS - 1) / WORDBITS;
	size = wsize * cghp->cg_yfbs;
	if ((nsip = (struct syminfo *)m_alloc((long)(sizeof(struct syminfo) + size * sizeof(word)),
	    MR_SYMB, wcode)) == NULL) {
		return(NOMEM);		/* failed to allocate memory */
	}

	/*
	 * Free the old work area symbol with this code.
	 */
	if (osip != NULL) {
		m_free1((char *)osip);
	}

	/*
	 * Copy the data for the symbol.
	 */
	nsip->si_org.p_x = 0;
	nsip->si_org.p_y = 0;
	nsip->si_bmsz.s_x = wsize * WORDBITS;
	nsip->si_bmsz.s_y = cghp->cg_yfbs;
	nsip->si_code = wcode;
	dwp = (word *)(nsip + 1);
	swp = (word *)(cghp + 1) + (rcode - cghp->cg_min) * wsize * cghp->cg_yfbs;
	while (--size >= 0) {
		*dwp++ = *swp++;
	}

	return(OK);
}	/* end of symrtow() */



/*
 * This function replaces the character currently in the edit area with the
 * next character to edit.
 */

editnxt()
{
	Register struct	globals	*glblp;	/* pointer to global variables */

	/*
	 * Clear the font edit area and free the old edit area.
	 */
	clredit();
	m_free(MR_SYMB, EDITSYM);

	glblp = &Glbl;
	glblp->editcode = glblp->nxtedit;
	glblp->nxtins = glblp->nxtedit;
	if (++(glblp->nxtedit) > glblp->maxcode) {
		glblp->nxtedit = glblp->mincode;
	}
	drawedit();
	dspparam();
	wflush(glblp->woutstream);
	glblp->eamod = NO;

	return;
}	/* end of editnxt() */



/*
 * This function inserts the character currently in the edit area into the
 * work area.
 */

insedit()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	syminfo	*sip;		/* pointer to symbol info */
	Register struct	syminfo	*sipold;	/* pointer to old symbol info */
	Register struct	syminfo	*sipnew;	/* pointer to new symbol info */
	Register	int	size;		/* bitmap size */
	struct		syminfo	*allocsym();

	glblp = &Glbl;
	sipold = (struct syminfo *)m_find(MR_SYMB, glblp->nxtins);
	if ((sip = (struct syminfo *)m_find(MR_SYMB, EDITSYM)) == NULL) {
		sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode);
	}
	if (sip != sipold) {
		if (sip != NULL) {
			size = sip->si_bmsz.s_x * sip->si_bmsz.s_y;
			size /= WORDBITS;
			if ((sipnew = allocsym(glblp->nxtins, size)) == NULL) {
				memerr();
				glblp->errflag = YES;
				return;
			}
			cpmem((char *)sip, (char *)sipnew, sizeof(struct syminfo) + size * sizeof(word));
			sipnew->si_code = glblp->nxtins;
		}
		if (sipold != NULL) {
			m_free1((char *)sipold);
		}
		glblp->wamod = YES;
	}
	if (++(glblp->nxtins) > glblp->maxcode) {
		glblp->nxtins = glblp->mincode;
	}
	dspparam();
	if (glblp->repflag == NO) {
		dspmsg(NO, "Inserted", (char *)NULL);
	}
	glblp->eamod = NO;

	return;
}	/* end of insedit() */



/*
 * This function enlarges the symbol currently being edited.
 */

symzoom()
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register struct	syminfo	*sip;		/* pointer to old symbol info */
	Register struct	syminfo	*sipnew;	/* pointer to new symbol info */
	Register	int	flag;		/* flag */
	struct		syminfo	*bitzoom();

	glblp = &Glbl;
	if (glblp->xzoom > 1 || glblp->yzoom > 1) {
		flag = EDITSYM;
		if ((sip = (struct syminfo *)m_find(MR_SYMB, flag)) == NULL) {
			flag = glblp->editcode;
			sip = (struct syminfo *)m_find(MR_SYMB, flag);
		}
		if (sip != NULL) {
			sip->si_code = EDITSYM;
			if ((sipnew = bitzoom(sip, glblp->xzoom, glblp->yzoom)) == NULL) {
				memerr();
				sip->si_code = flag;
				glblp->errflag = YES;
			}
			else {

				/*
				 * Redraw the symbol edit area.
				 */
				edredraw(sip, sipnew);
				wflush(glblp->woutstream);
				if (flag == EDITSYM) {
					m_free1((char *)sip);
				}
				else {
					sip->si_code = flag;
				}
				glblp->eamod = YES;
			}
		}
	}

	return;
}	/* end of symzoom() */



/*
 * This function rotates the symbol currently being edited 90 degrees
 * clockwise.
 */

cwrotate()
{
	Register struct	syminfo	*sip;		/* pointer to old symbol info */
	Register struct	syminfo	*sipnew;	/* pointer to new symbol info */
	Register	int	flag;		/* flag */
	struct		syminfo	*bitcwrot();

	flag = EDITSYM;
	if ((sip = (struct syminfo *)m_find(MR_SYMB, flag)) == NULL) {
		flag = Glbl.editcode;
		sip = (struct syminfo *)m_find(MR_SYMB, flag);
	}
	if (sip != NULL) {
		sip->si_code = EDITSYM;
		if ((sipnew = bitcwrot(sip)) == NULL) {
			memerr();
			sip->si_code = flag;
			Glbl.errflag = YES;
		}
		else {

			/*
			 * Redraw the symbol edit area.
			 */
			edredraw(sip, sipnew);
			wflush(Glbl.woutstream);
			if (flag == EDITSYM) {
				m_free1((char *)sip);
			}
			else {
				sip->si_code = flag;
			}
			Glbl.eamod = YES;
		}
	}

	return;
}	/* end of cwrotate() */



/*
 * This function rotates the symbol currently being edited 90 degrees
 * counter-clockwise.
 */

ccwrotate()
{
	Register struct	syminfo	*sip;		/* pointer to old symbol info */
	Register struct	syminfo	*sipnew;	/* pointer to new symbol info */
	Register	int	flag;		/* flag */
	struct		syminfo	*bitccwrot();

	flag = EDITSYM;
	if ((sip = (struct syminfo *)m_find(MR_SYMB, flag)) == NULL) {
		flag = Glbl.editcode;
		sip = (struct syminfo *)m_find(MR_SYMB, flag);
	}
	if (sip != NULL) {
		sip->si_code = EDITSYM;
		if ((sipnew = bitccwrot(sip)) == NULL) {
			memerr();
			sip->si_code = flag;
			Glbl.errflag = YES;
		}
		else {

			/*
			 * Redraw the symbol edit area.
			 */
			edredraw(sip, sipnew);
			wflush(Glbl.woutstream);
			if (flag == EDITSYM) {
				m_free1((char *)sip);
			}
			else {
				sip->si_code = flag;
			}
			Glbl.eamod = YES;
		}
	}

	return;
}	/* end of ccwrotate() */



/*
 * Move the symbol currently being edited one pixel to the left.
 */

symleft()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel to the left.
		 */
		mvleft(sip);

		/*
		 * "Scroll" the symbol edit area one pixel to the left.
		 */
		mvredraw(sip, -1, 0);
	}

	return;
}	/* end of symleft() */



/*
 * Move the symbol currently being edited one pixel to the right.
 */

symright()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel to the right.
		 */
		mvright(sip);

		/*
		 * "Scroll" the symbol edit area one pixel to the right.
		 */
		mvredraw(sip, 1, 0);
	}

	return;
}	/* end of symright() */



/*
 * Move the symbol currently being edited one pixel down.
 */

symdown()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel down.
		 */
		mvdown(sip);

		/*
		 * "Scroll" the symbol edit area one pixel down.
		 */
		mvredraw(sip, 0, -1);
	}

	return;
}	/* end of symdown() */



/*
 * Move the symbol currently being edited one pixel up.
 */

symup()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel up.
		 */
		mvup(sip);

		/*
		 * "Scroll" the symbol edit area one pixel up.
		 */
		mvredraw(sip, 0, 1);
	}

	return;
}	/* end of symup() */



/*
 * Move the symbol currently being edited one pixel to the left and one pixel
 * downwards.
 */

leftdown()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel left/down.
		 */
		mvleft(sip);
		mvdown(sip);

		/*
		 * "Scroll" the symbol edit area one pixel left/down.
		 */
		mvredraw(sip, -1, -1);
	}

	return;
}	/* end of leftdown() */



/*
 * Move the symbol currently being edited one pixel left and one pixel up.
 */

leftup()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel left/up.
		 */
		mvleft(sip);
		mvup(sip);

		/*
		 * "Scroll" the symbol edit area one pixel left/up.
		 */
		mvredraw(sip, -1, 1);
	}

	return;
}	/* end of leftup() */



/*
 * Move the symbol currently being edited one pixel right and one pixel down.
 */

rightdown()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel right/down.
		 */
		mvright(sip);
		mvdown(sip);

		/*
		 * "Scroll" the symbol edit area one pixel right/down.
		 */
		mvredraw(sip, 1, -1);
	}

	return;
}	/* end of rightdown() */



/*
 * Move the symbol currently being edited one pixel right and one pixel up.
 */

rightup()
{
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	struct		syminfo	*mvsetup();

	if ((sip = mvsetup()) != NULL) {

		/*
		 * Move the symbol bitmap one pixel right/up.
		 */
		mvright(sip);
		mvup(sip);

		/*
		 * "Scroll" the symbol edit area one pixel right/up.
		 */
		mvredraw(sip, 1, 1);
	}

	return;
}	/* end of rightup() */



/*
 * This function sets up the symbol currently being edited for movement left,
 * right, down, up, or diagonally. A pointer to the symbol is returned. If no
 * memory has been allocated for the symbol, a null pointer is returned. If
 * we had to allocate memory and failed, an error message is displayed and a
 * null pointer returned.
 */

struct syminfo *
mvsetup()
{
	Register struct	syminfo	*sip;		/* pointer to symbol info */
	Register struct	syminfo	*sipnew;	/* pointer to allocated symbol info */
	Register	int	size;		/* size of symbol bitmap in units of words */
	struct		syminfo	*allocsym();

	if ((sip = (struct syminfo *)m_find(MR_SYMB, EDITSYM)) == NULL) {
		if ((sip = (struct syminfo *)m_find(MR_SYMB, Glbl.editcode)) != NULL) {
			size = sip->si_bmsz.s_x * sip->si_bmsz.s_y;
			size /= WORDBITS;
			if ((sipnew = allocsym(EDITSYM, size)) == NULL) {
				memerr();
				Glbl.errflag = YES;
			}
			else {
				cpmem((char *)sip, (char *)sipnew,
				      sizeof(struct syminfo) + size * sizeof(word));
				sipnew->si_code = EDITSYM;
			}
			sip = sipnew;
		}
	}
	if (sip != NULL) {
		Glbl.eamod = YES;
	}

	return(sip);
}	/* end of mvsetup() */



/*
 * This function is used to redraw the font edit area when the symbol in it
 * has been moved in any direction. Only those pixels which have changed are
 * redrawn.
 */

mvredraw(sip, xmv, ymv)
Register struct	syminfo	*sip;	/* pointer to symbol info for moved symbol */
Register	int	xmv;	/* move offset in x direction */
Register	int	ymv;	/* move offset in y direction */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	x;	/* x symbol coordinate */
	Register	int	y;	/* y symbol coordinate */
	Register	int	new;	/* moved symbol pixel set flag */

	glblp = &Glbl;
	y = glblp->yredsz;
	while (--y >= 0) {
		x = glblp->xredsz;
		while (--x >= 0) {
			if ((new = bittst(sip, x, y)) ^ bittst(sip, x + xmv, y + ymv)) {
				if (new == 0) {
					wcolor(glblp->woutstream, glblp->wbcol);
				}
				else {
					wcolor(glblp->woutstream, glblp->wfcol);
				}
				drawpixel(x, y);
			}
		}
	}
	wflush(glblp->woutstream);

	return;
}	/* end of mvredraw() */



/*
 * Set the next work-to-edit area code.
 */

wtoecod()
{
	Register int	code;		/* next code */

	if ((code = getval("Work-to-Edit area code: ", 0)) < 0) {
		ignored();
	}
	else if (code < MINCODE || code > MAXCODE) {
		dspmsg(YES, "Illegal code", (char *)NULL);
	}
	else {
		Glbl.nxtedit = code;
		dspparam();
		wflush(Glbl.woutstream);
	}

	return;
}	/* end of wtoecod() */



/*
 * Set the next edit-to-work area code.
 */

etowcod()
{
	Register int	code;		/* next code */

	if ((code = getval("Edit-to-Work area code: ", 0)) < 0) {
		ignored();
	}
	else if (code < MINCODE || code > MAXCODE) {
		dspmsg(YES, "Illegal code", (char *)NULL);
	}
	else {
		Glbl.nxtins = code;
		dspparam();
		wflush(Glbl.woutstream);
	}

	return;
}	/* end of etowcod() */



/*
 * Set the next reference-to-work area code.
 */

rtowcod()
{
	Register	int	code;	/* new code */
	Register struct	chargen	*cghp;	/* pointer to font file header */

	if ((cghp = (struct chargen *)m_find(MR_REF, 0)) == NULL) {
		dspmsg(YES, "No reference font loaded", (char *)NULL);
	}
	else if ((code = getval("Reference-to-Work area code: ", 0)) < 0) {
		ignored();
	}
	else if (code < cghp->cg_min || code > cghp->cg_max) {
		dspmsg(YES, "Non-existing code", (char *)NULL);
	}
	else {
		Glbl.nxtrtow = code;
		dspparam();
		wflush(Glbl.woutstream);
	}

	return;
}	/* end of rtowcod() */



/*
 * This function toggles the repeat icon.
 */

repeat()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	WINDOW	*wp;	/* window output stream pointer */

	glblp = &Glbl;
	wp = glblp->woutstream;
	if (glblp->repflag == NO) {
		glblp->repflag = YES;
	}
	else {
		glblp->repflag = NO;
	}

	/*
	 * Invert the icon area.
	 */
	wcolor(wp, glblp->wbcol ^ glblp->wfcol);
	wsgopm(wp, 3);
	wmove(wp, glblp->xrepicon, glblp->yrepicon);
	wfill(wp, glblp->xrepicon + glblp->xrepicsz - 1, glblp->yrepicon + glblp->yfontsz + 1);
	wsgopm(wp, 0);
	wflush(wp);

	return;
}	/* end of repeat() */



/*
 * This function alters the size of the font edit raster.
 */

reditsz(width, height)
Register int	width;		/* new width of raster */
Register int	height;		/* new height of raster */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	Register	int	tmp;	/* temporary */

	glblp = &Glbl;
	if (width <= 0) {
		width = 1;
	}
	else if (width > glblp->mxsz) {
		width = glblp->mxsz;
	}
	if (height <= 0) {
		height = 1;
	}
	else if (height > glblp->mysz) {
		height = glblp->mysz;
	}
	if (width != glblp->xredsz || height != glblp->yredsz) {
		glblp->xredsz = width;
		glblp->yredsz = height;

		/*
		 * Redraw the font edit raster and the symbol currently being
		 * edited.
		 */
		drawrast();
		dspparam();
		if ((sip = (struct syminfo *)m_find(MR_SYMB, EDITSYM)) == NULL) {
			sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode);
		}
		if (sip != NULL) {
			wcolor(glblp->woutstream, glblp->wfcol);
			while (--height >= 0) {
				tmp = width;
				while (--tmp >= 0) {
					if (bittst(sip, tmp, height) != 0) {
						drawpixel(tmp, height);
					}
				}
			}
		}
		wflush(glblp->woutstream);
	}

	return;
}	/* end of reditsz() */



/*
 * This function redraws the font edit area. A pointer to the symbol info for
 * the old symbol displayed in the edit area and a pointer to the new symbol
 * must be supplied. Only those pixels which have changed are redrawn.
 */

edredraw(sipold, sipnew)
Register struct	syminfo	*sipold;	/* pointer to old symbol */
Register struct	syminfo	*sipnew;	/* pointer to new symbol */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	int	x;	/* x symbol coordinate */
	Register	int	y;	/* y symbol coordinate */
	Register	int	new;	/* pixel set in new symbol flag */

	glblp = &Glbl;
	y = glblp->yredsz;
	while (--y >= 0) {
		x = glblp->xredsz;
		while (--x >= 0) {
			if ((new = bittst(sipnew, x, y)) ^ bittst(sipold, x, y)) {
				if (new == 0) {
					wcolor(glblp->woutstream, glblp->wbcol);
				}
				else {
					wcolor(glblp->woutstream, glblp->wfcol);
				}
				drawpixel(x, y);
			}
		}
	}

	return;
}	/* end of edredraw() */



/*
 * This function draws the symbol indicated by 'Glbl.editcode' in the symbol
 * edit raster. It assumes that the raster already has been cleared.
 */

drawedit()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	Register	int	x;	/* x symbol coordinate */
	Register	int	y;	/* y symbol coordinate */

	glblp = &Glbl;
	if ((sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode)) != NULL) {
		wcolor(glblp->woutstream, glblp->wfcol);
		y = glblp->yredsz;
		while (--y >= 0) {
			x = glblp->xredsz;
			while (--x >= 0) {
				if (bittst(sip, x, y) != 0) {
					drawpixel(x, y);
				}
			}
		}
	}

	return;
}	/* end of drawedit() */



/*
 * Display a question and get a file name from the input stream.
 * A pointer to the filename is returned or a null pointer if no name was
 * given.
 */

char *
getfname(mp)
char	*mp;	/* pointer to message to display */
{
	Register struct	globals	*glblp;		/* pointer to global variables */
	Register	WINDOW	*wpout;		/* pointer to window output stream */
	Register	char	*cp;		/* various uses */
	Register	WINDOW	*wpin;		/* pointer to window input stream */
	Register	int	c;		/* read character */
	Register	int	flen;		/* current length of filename */
	Register	int	offs;		/* left character offset */
	Register	int	msglen;		/* length of the question */
	Register	int	fitchrs;	/* number of character that fits */
	int			ycoord;		/* y coordinate for input line */
	static		char	buf[FNBUFSZ+1];	/* input buffer */

	glblp = &Glbl;
	wpin = glblp->winstream;
	wpout = glblp->woutstream;
	fitchrs = glblp->wwidth / glblp->xfontsz;
	ycoord = glblp->wheight - YINPUT * glblp->yfontsz - glblp->yfontsz / 2;

	/*
	 * Display the question.
	 */
	wstcur(wpout, 0, ycoord, 1);
	wputstr(wpout, "\033[K");
	msglen = 0;
	cp = mp;
	while (*cp != '\0') {
		wputc(wpout, *cp++);
		msglen++;
	}

	/*
	 * Get the filename.
	 */
	offs = 0;
	flen = 0;
	buf[0] = '\0';
	wputstr(wpout, "\033:M\033[?25h");
	wempty(wpin);
	while (wflush(wpout), (c = wgetc(wpin)) != '\r' && c != '\n') {
		if (c == '\b' || c == DEL) {

			/*
			 * Delete the last entered character.
			 */
			if (flen > 0) {
				flen--;
				buf[flen] = '\0';
				if (offs == 0) {
					wputstr(wpout, "\b \b");
				}
				else {
					offs--;
					wstcur(wpout, 0, ycoord, 1);
					if (offs >= msglen) {
						cp = &buf[offs-msglen];
					}
					else {
						wputstr(wpout, mp + offs);
						cp = &buf[0];
					}
					wputstr(wpout, cp);
				}
			}
		}
		else if (c > ' ' && c <= '~' && c != '*' && c != '?' && c != '\'' && c != '"') {

			/*
			 * Add a new character at the end of the name.
			 */
			if (flen < FNBUFSZ) {
				buf[flen++] = c;
				buf[flen] = '\0';
				if (msglen + flen < fitchrs) {
					wputc(wpout, c);
				}
				else {
					offs++;
					wstcur(wpout, 0, ycoord, 1);
					if (offs >= msglen) {
						cp = &buf[offs-msglen];
					}
					else {
						wputstr(wpout, mp + offs);
						cp = &buf[0];
					}
					wputstr(wpout, cp);
				}
			}
		}
	}

	wputstr(wpout, "\033[?25l\033:8M");
	wflush(wpout);

	glblp->qflag = YES;
	if (buf[0] == '\0') {
		return(NULL);
	}
	return(&buf[0]);
}	/* end of getfname() */



/*
 * This function modifies a filename by adding the window handler font
 * directory in front of it if the filename is of the format 'fXXXX', where
 * XXXX is four decimal digits.
 */

char *
modfname(cp)
Register char	*cp;	/* pointer to filename to modify */
{
	Register char	*cp1;

	cp1 = cp;
	if (*cp1 == 'f' && *(cp1 + 1) >= '0' && *(cp1 + 1) <= '9' &&
	    *(cp1 + 2) >= '0' && *(cp1 + 2) <= '9' && *(cp1 + 3) >= '0' &&
	    *(cp1 + 3) <= '9' && *(cp1 + 4) >= '0' && *(cp1 + 4) <= '9' &&
	    *(cp1 + 5) == '\0') {

		/*
		 * Put the window handler font directory name in front of the
		 * file name.
		 */
		cp1 = "/usr/lib/DWindowC/fonts/b/f0000";
		*(cp1 + 27) = *(cp + 1);
		*(cp1 + 28) = *(cp + 2);
		*(cp1 + 29) = *(cp + 3);
		*(cp1 + 30) = *(cp + 4);
	}

	return(cp1);
}	/* end of modfname() */



/*
 * Display a question and get a decimal number from the input stream. The
 * length of the number is limited to 3 digits.
 * The value of the decimal number is returned or a negative number if no
 * digits were entered.
 */

int
getval(mp, x)
char	*mp;	/* question to display */
int	x;	/* position of question in input area */
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register	WINDOW	*wp;	/* pointer to window output stream */
	Register	int	c;	/* read character */
	Register	int	len;	/* current length of input */
	Register	int	val;	/* entered value */
	char			buf[3];	/* input buffer */

	/*
	 * Display the question.
	 */
	glblp = &Glbl;
	wp = glblp->woutstream;
	wstcur(wp, x, glblp->wheight - YINPUT * glblp->yfontsz - glblp->yfontsz / 2, 1);
	wputstr(wp, "\033[K");
	wputstr(wp, mp);
	wputstr(wp, "\033:M\033[?25h");
	wempty(glblp->winstream);

	/*
	 * Get the decimal number.
	 */
	len = 0;
	while (wflush(wp), (c = wgetc(glblp->winstream)) != '\r' && c != '\n') {
		if (c == '\b' || c == DEL) {
			if (len > 0) {
				len--;
				wputstr(wp, "\b \b");
			}
		}
		else if (c >= '0' && c <= '9') {
			if (len < 3) {
				buf[len++] = c;
				wputc(wp, c);
			}
		}
	}
	wputstr(wp, "\033[?25l\033:8M");
	wflush(wp);

	/*
	 * Convert the number to binary.
	 */
	if (len == 0) {
		val = -1;
	}
	else {
		val = 0;
		c = 0;
		while (c < len) {
			val = 10 * val + buf[c++] - '0';
		}
	}
	glblp->qflag = YES;

	return(val);
}	/* end of getval() */



/*
 * This function clears the font edit area on the screen.
 */

clredit()
{
	Register struct	globals	*glblp;	/* pointer to global variables */
	Register struct	syminfo	*sip;	/* pointer to symbol info */
	Register	int	x;	/* x symbol pixel coordinate */
	Register	int	y;	/* y symbol pixel coordinate */

	glblp = &Glbl;
	if ((sip = (struct syminfo *)m_find(MR_SYMB, EDITSYM)) == NULL) {
		sip = (struct syminfo *)m_find(MR_SYMB, glblp->editcode);
	}
	if (sip != NULL) {

		/*
		 * Clear all the set pixels in the font edit area.
		 */
		wcolor(glblp->woutstream, glblp->wbcol);
		y = glblp->yredsz;
		while (--y >= 0) {
			x = glblp->xredsz;
			while (--x >= 0) {
				if (bittst(sip, x, y) != 0) {
					drawpixel(x, y);
				}
			}
		}
	}

	return;
}	/* end of clredit() */



/*
 * This function draws the specified pixel in the pixel edit area using the
 * foreground or background colour depending on how the window output stream
 * has been set up.
 * It also draws the pixel in the box used to display the symbol in its real
 * size.
 */

drawpixel(x, y)
Register int	x;	/* x symbol coordinate of pixel to draw */
Register int	y;	/* y symbol coordinate of pixel to draw */
{
	Register struct	globals	*glblp;		/* pointer to global variables */

	glblp = &Glbl;
	wpoint(glblp->woutstream, glblp->xdspsymb + x, glblp->ydspsymb + y, 0);
	x *= RASTWIDTH;
	y *= RASTWIDTH;
	x += glblp->prleft + 1;
	y += glblp->prdown + 1;
	wmove(glblp->woutstream, x, y);
	wfill(glblp->woutstream, x + (RASTWIDTH - 2), y + (RASTWIDTH - 2));

	return;
}	/* end of drawpixel() */
