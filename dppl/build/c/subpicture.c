/* subpicture.c */

/*
 * This file contains functions to handle subpictures for the Interactive
 * Picture Building program.
 */

/* 1986-04-18, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	intpict()
 *	fpetrap()
 *	timeout()
 *	getparg()
 *	rmpict()
 *	dsppict()
 */

#include	<signal.h>
#include	<dwinc.h>
#include	<picture.h>
#include	"../h/draw.h"
#include	"../h/defs.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function is called when we want to interprete a sub-picture.
 * If an error occurs an error code is returned, otherwise OK.
 * The 'pno' argument must equal the 's_id' member of the symbol table entry
 * for the sub-picture if it shall be displayed in the Picture Menu. Otherwise
 * 'pno' must contain a unique picture number (e.g. a negative value).
 */

int
intpict(symp, width, height, pno, tilt)
Register struct	symbst	*symp;	/* pointer to symbol table entry for picture to interprete */
int			width;	/* width of subpicture */
int			height;	/* height of subpicture */
Register	int	pno;	/* picture number */
int			tilt;	/* initial tilt (0 - 3) */
{
	Register	int	cnt;		/* various uses */
	Register struct	primcnt	*pcp;		/* pointer to primitive counts */
	Register	double	*argp;		/* to initialize picture arguments */
	struct		pocidat	pocd;		/* data for the interpreter */
	extern		int	errno;
	char			*m_alloc();
	char			*m_find();
	double			getparg();
	int			fpetrap();
	int			timeout();

	/*
	 * Allocate space for the primitive counts structure.
	 */
	Pictno = pno;
	if ((pcp = (struct primcnt *)m_find(MR_PRCNT, pno)) == NULL) {
		if ((pcp = (struct primcnt *)m_alloc((long)sizeof(struct primcnt),
		     MR_PRCNT, pno)) == NULL) {
			return(MEMERR);
		}
	}
	Prcntp = pcp;
	pcp->pc_dot = 0;
	pcp->pc_paint = 0;
	pcp->pc_str = 0;
	pcp->pc_line = 0;
	pcp->pc_box = 0;
	pcp->pc_fbox = 0;
	pcp->pc_ellip = 0;

	/*
	 * Compute data for the interpreter.
	 */
	pocd.io_pcod = (ipc *)m_find(MR_PCODE, 0);
	pocd.io_pintp = symp;
	pocd.io_sinf = (struct symbst *)m_find(MR_STBL, 0);
	pocd.io_stsz = Stblsz;
	pocd.io_const = (double *)m_find(MR_CONST, 0);
	pocd.io_str = (char *)m_find(MR_STRT, 0);
	pocd.io_local = (double *)m_find(MR_LVAR, 0);
	pocd.io_astk = (double *)m_find(MR_ASTK, 0);
	pocd.io_lstk = (char *)m_find(MR_LSTK, 0);
	pocd.io_sargs = (double *)m_find(MR_SVAL, 0);

	/*
	 * Allocate space to hold the sub-picture arguments.
	 * For pictures in the drawing area the same space as that used for the
	 * sub-pictures in the Picture Menu can be used.
	 */
	if (symp->s_args > 0) {
		if ((argp = (double *)m_find(MR_DATA, symp->s_id)) == NULL) {
			if ((argp = (double *)m_alloc((long)(symp->s_args * sizeof(double)),
			     MR_DATA, symp->s_id)) == NULL) {
				return(MEMERR);
			 }
		}
		pocd.io_data = argp;

		/*
		 * Get the picture argument values.
		 */
		for (cnt = 0 ; cnt < symp->s_args ; cnt++) {
			*argp = getparg(pno, pocd.io_pcod + symp->s_prog, cnt, pocd.io_const);
			argp++;
		}
	}
	pocd.io_xsize = width;
	pocd.io_ysize = height;

	/*
	 * Set up things so we can trap floating point errors. Also set up a
	 * timeout to take care of infinite loops in the pseudo code.
	 */
	signal(SIGFPE, fpetrap);
	Intperr = OK;
	errno = 0;
	alarm(5);
	signal(SIGALRM, timeout);

	/*
	 * Now we are ready to call the interpreter.
	 */
	cnt = oi_poci(&pocd, tilt);

	/*
	 * Restore the signals.
	 */
	alarm(0);
	signal(SIGFPE, SIG_DFL);
	signal(SIGALRM, SIG_DFL);

	/*
	 * Take care of possible errors.
	 */
	if (cnt == 0) {
		cnt = OK;
	}
	else if (cnt == OI_RECUR) {
		cnt = RECURERR;
	}
	else {
		cnt = Intperr;
	}

	if (cnt != OK) {

		/*
		 * Error, free the primitives.
		 */
		rmpict(pno);
	}

	return(cnt);
}	/* end of intpict() */



/*
 * Signal function used to trap floating point errors.
 */

static
fpetrap()
{
	signal(SIGFPE, fpetrap);
	Intperr = FLOATERR;

	return;
}	/* end of fpetrap() */



/*
 * Signal function used to trap the alarm signal if a timeout occurs.
 */

static
timeout()
{
	signal(SIGALRM, timeout);
	Intperr = LOOPERR;

	return;
}	/* end of timeout() */



/*
 * This function returns the default value for a picture argument or if it is
 * a subpicture in the drawing area and another value has been entered by the
 * user, the entered value is returned.
 */

double
getparg(pid, codep, argno, constp)
int	pid;	/* id. of the picture */
ipc	*codep;	/* pointer to pseudo code for the picture */
int	argno;	/* argument number */
double	*constp;	/* pointer to table containing constants */
{
	double	oi_dflt();

	return(oi_dflt(codep, argno, constp));
}	/* end of getparg() */



/*
 * This function removes all data areas generated when a subpicture was
 * interpreted.
 */

rmpict(pid)
Register int	pid;	/* id. of picture to remove data areas for */
{
	m_free(MR_DOT, pid);
	m_free(MR_PAINT, pid);
	m_free(MR_STRING, pid);
	m_free(MR_LINE, pid);
	m_free(MR_BOX, pid);
	m_free(MR_FBOX, pid);
	m_free(MR_ELLIP, pid);
	m_free(MR_PRCNT, pid);

	return;
}	/* end of rmpict() */



/*
 * This function displays all graphic primitives for the specified picture.
 * A pointer beyond the last character in the output buffer is returned.
 */

char *
dsppict(x, y, width, height, pno, svsz, strp, cp)
int		x;		/* x coordinate of origin of picture */
int		y;		/* y coordinate of origin of picture */
int		width;		/* width of picture */
int		height;		/* height of picture */
int		pno;		/* subpicture number */
int		svsz;		/* size of one string entry */
char		*strp;		/* pointer to string table */
Register char	*cp;		/* pointer into output buffer */
{
	Register	char	*pp;	/* pointer to primitive data */
	Register	int	cnt2;	/* counter */
	Register	int	cnt1;	/* counter */
	Register	char	*p;	/* pointer to start of memory block */
	Register struct	primcnt	*pcp;	/* pointer to primitive counts */
	char			*m_find();
	char			*m_fnext();

	if ((pcp = (struct primcnt *)m_find(MR_PRCNT, pno)) == NULL) {
		return(cp);	/* we failed to compute this picture */
	}

	/*
	 * Set the clipping area to the one specified.
	 */
	cnt1 = x;
	if (width < 0) {
		width = -width;
		cnt1 -= width;
	}
	cnt2 = y;
	if (height < 0) {
		height = -height;
		cnt2 -= height;
	}
	LIMIT(cnt1, cnt2, width, height, cp);

	/*
	 * Display all the dot primitives.
	 */
	cnt1 = pcp->pc_dot;
	p = m_find(MR_DOT, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			DOT(x + ((struct dotpr *)pp)->dp_x, y + ((struct dotpr *)pp)->dp_y,
			    ((struct dotpr *)pp)->dp_col, cp);
			pp += sizeof(struct dotpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the string primitives.
	 */
	cnt1 = pcp->pc_str;
	p = m_find(MR_STRING, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			FONTCOL(Drwbcol, ((struct strpr *)pp)->sp_col, cp);
			SELFONT(((struct strpr *)pp)->sp_font, cp);
			MVCUR(x + ((struct strpr *)pp)->sp_x, y + ((struct strpr *)pp)->sp_y, cp);
			cp += sformat(strp + ((struct strpr *)pp)->sp_index,
				      ((struct strpr *)pp)->sp_vcnt, (double *)(pp + sizeof(struct strpr)),
				      cp, CBUFSZ - (cp - &Cbuf[0]));
			pp += svsz;
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the line primitives.
	 */
	cnt1 = pcp->pc_line;
	p = m_find(MR_LINE, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			LINE(x + ((struct linepr *)pp)->lp_x1, y + ((struct linepr *)pp)->lp_y1,
			     x + ((struct linepr *)pp)->lp_x2, y + ((struct linepr *)pp)->lp_y2,
			     ((struct linepr *)pp)->lp_col, cp);
			pp += sizeof(struct linepr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the box primitives.
	 */
	cnt1 = pcp->pc_box;
	p = m_find(MR_BOX, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			BOX(x + ((struct boxpr *)pp)->bp_x1, y + ((struct boxpr *)pp)->bp_y1,
			    x + ((struct boxpr *)pp)->bp_x2, y + ((struct boxpr *)pp)->bp_y2,
			    ((struct boxpr *)pp)->bp_col, cp);
			pp += sizeof(struct boxpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the fillbox primitives.
	 */
	cnt1 = pcp->pc_fbox;
	p = m_find(MR_FBOX, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			FRECT(x + ((struct fboxpr *)pp)->fp_x1, y + ((struct fboxpr *)pp)->fp_y1,
			      x + ((struct fboxpr *)pp)->fp_x2, y + ((struct fboxpr *)pp)->fp_y2,
			      ((struct fboxpr *)pp)->fp_col, cp);
			pp += sizeof(struct fboxpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the ellipse primitives.
	 */
	cnt1 = pcp->pc_ellip;
	p = m_find(MR_ELLIP, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			ELLIPS(x + ((struct ellippr *)pp)->ep_xc, y + ((struct ellippr *)pp)->ep_yc,
			       ((struct ellippr *)pp)->ep_xs, ((struct ellippr *)pp)->ep_ys,
			       ((struct ellippr *)pp)->ep_col, cp);
			pp += sizeof(struct ellippr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the paint primitives.
	 */
	cnt1 = pcp->pc_paint;
	p = m_find(MR_PAINT, pno);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			PAINT(x + ((struct paintpr *)pp)->pp_x, y + ((struct paintpr *)pp)->pp_y,
			      ((struct paintpr *)pp)->pp_col, cp);
			pp += sizeof(struct paintpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Set the clipping area and then write the buffer to the window.
	 */
	if (cp - &Cbuf[0] > CBUFSZ - 100) {
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
		cp = &Cbuf[0];
	}
	LIMIT(0, 0, 0, 0, cp);

	return(cp);
}	/* end of dsppict() */
