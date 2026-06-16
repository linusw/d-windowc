/* polyfill.c */

/*
 * This file contains routines to do a polygon fill.
 */

/* 1986-07-24, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_polyfill()
 *	initpoly()
 *	dopfill()
 *	fillrow()
 *	lqsort()
 *	pqsort()
 */

#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

/*
 * Constants used as mnemonics for the direction of a line.
 */
#define		D000_045	0	/* direction between 0 and 45 degrees */
#define		D045_090	1	/* direction between 45 and 90 degrees */
#define		D090_135	2	/* direction between 90 and 135 degrees */
#define		D135_180	3	/* direction between 135 and 180 degrees */
#define		DIRMASK		0x3	/* used to mask out direction */
#define		LINERDY		0x4	/* the line is ready */

/*
 * Structure used to hold data for one line segment in the polygon.
 */
struct	linedat {
	point	ld_beg;		/* start of line */
	point	ld_end;		/* end of line */
	pix_d	ld_xnxt;	/* x coordinate of first pixel on next row */
	pix_d	ld_a;		/* work variable (Bresenham's algorithm) */
	pix_d	ld_b;		/* work variable (Bresenham's algorithm) */
	pix_d	ld_e;		/* error term (Bresenham's algorithm) */
	int	ld_flag;	/* line direction and flags */
};

/*
 * Structure used to hold a pair of x coordinates.
 */
struct	pair {
	pix_d	p_left;		/* left coordinate */
	pix_d	p_right;	/* right coordinate */
};

#ifdef __STDC__

/*
 * Local function prototypes.
 */
static	struct	linedat	*initpoly(union fpolydt *, int *, pix_d *, pix_d *, pix_d *, pix_d *);
static		void	dopfill(int, register struct linedat *, struct pair *, int);
static		void	fillrow(register struct pair *, register int, register pix_d, int);
static		void	lqsort(char *, char *);
static		void	pqsort(char *, char *);

#else  /* NOT __STDC__ */

/*
 * Local function declarations.
 */
static	struct	linedat	*initpoly();
static		void	dopfill();
static		void	fillrow();
static		void	lqsort();
static		void	pqsort();

#endif /* __STDC__ */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * The main function for polygon fill.
 */

int
v_polyfill(fpp, bflag)
Register union	fpolydt	*fpp;	/* pointer to points in the polygon */
int			bflag;	/* boundary cover flag (cover if zero) */
{
	Register	int	cnt1;	/* counter */
	Register	pix_d	x1;	/* x coordinate of one point */
	Register	pix_d	y1;	/* y coordinate of one point */
	Register	pix_d	x2;	/* x coordinate of one point */
	Register	pix_d	y2;	/* y coordinate of one point */
	Register	pix_d	tmp;	/* temporary */
	int			cnt;	/* number of lines in polygon */
	pix_d			xmin;	/* min x coordinate of occupied area */
	pix_d			xmax;	/* max x coordinate of occupied area */
	pix_d			ymin;	/* min y coordinate of occupied area */
	pix_d			ymax;	/* max y coordinate of occupied area */
	Register struct	linedat	*ldp;	/* pointer to start of line data */
	Register struct	linedat	*ldp1;	/* pointer into line data array */
	Register struct	pair	*xcp;	/* pointer to x coordinate pairs */

	/*
	 * Check if is is a rectangle and if so do a rectangle fill instead.
	 * This will improve the performance.
	 */
	if (fpp->fp_cnt == 1 && (fpp + 1)->fp_cnt == 5) {
		x1 = (fpp + 2)->fp_pnt.p_x;
		y1 = (fpp + 2)->fp_pnt.p_y;
		x2 = (fpp + 4)->fp_pnt.p_x;
		y2 = (fpp + 4)->fp_pnt.p_y;
		if ((x1 == (fpp + 3)->fp_pnt.p_x && y2 == (fpp + 3)->fp_pnt.p_y &&
		     x2 == (fpp + 5)->fp_pnt.p_x && y1 == (fpp + 5)->fp_pnt.p_y) ||
		    (x1 == (fpp + 5)->fp_pnt.p_x && y2 == (fpp + 5)->fp_pnt.p_y &&
		     x2 == (fpp + 3)->fp_pnt.p_x && y1 == (fpp + 3)->fp_pnt.p_y)) {

			/*
			 * It is a rectangle.
			 */
			if (x1 > x2) {
				tmp = x1;
				x1 = x2;
				x2 = tmp;
			}
			if (y1 > y2) {
				tmp = y1;
				y1 = y2;
				y2 = tmp;
			}
			if (bflag != 0) {

				/*
				 * We shall not cover the boundary.
				 */
				x1++;
				x2--;
				y1++;
				y2--;
			}
			if (x1 <= x2 && y1 <= y2) {
				v_fill(x1, y1, x2, y2);
			}
			return(DRW_OK);
		}
	}

	if ((ldp = initpoly(fpp, &cnt, &xmin, &xmax, &ymin, &ymax)) == NULL ||
	    (xcp = (struct pair *)m_alloc((long)(2 * cnt * sizeof(struct pair)), MR_TEMP, 0)) == NULL) {

		/*
		 * Out of memory.
		 */
		m_free(MR_TEMP, 0);
		return(DRW_ERR);
	}

	if ((Gv_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((Gv_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}
	if (v_bmfirst(Gv_draw.ds_wsp, xmin, xmax, ymin, ymax) != NO) {

		/*
		 * We have to do the polygon fill.
		 */
		do {

			/*
			 * Initialize things for a new polygon fill.
			 */
			ldp1 = ldp;
			cnt1 = cnt;
			while (--cnt1 >= 0) {
				ldp1->ld_xnxt = ldp1->ld_beg.p_x;
				ldp1->ld_e = ldp1->ld_a + (ldp1->ld_b - ldp1->ld_a) / 2;
				(ldp1++)->ld_flag &= DIRMASK;
			}

			/*
			 * Do a polygon fill.
			 */
			dopfill(cnt, ldp, xcp, bflag);

			/*
			 * Update the screen.
			 */
			v_bmuscr(Gv_draw.ds_wsp);
		} while (v_bmnext(Gv_draw.ds_wsp) != NO);
	}

	/*
	 * Free the memory used as work area.
	 */
	m_free(MR_TEMP, 0);

	return(DRW_OK);
}	/* end of v_polyfill() */



/*
 * This function initializes things for the polygon fill algorithm.
 */

static struct linedat *
initpoly(fpp, cntp, xminp, xmaxp, yminp, ymaxp)
union	fpolydt	*fpp;	/* pointer to points in polygon */
int		*cntp;	/* where to put the total number of lines */
pix_d		*xminp;	/* min x coordinate of occupied area */
pix_d		*xmaxp;	/* max x coordinate of occupied area */
pix_d		*yminp;	/* min y coordinate of occupied area */
pix_d		*ymaxp;	/* max y coordinate of occupied area */
{
	Register union	fpolydt	*fpp1;	/* pointer into polygon points array */
	Register	int	cnt1;	/* counter */
	Register	int	cnt;	/* counter */
	Register struct	linedat	*ldp;	/* pointer to start of lines array */
	Register struct	linedat	*ldp1;	/* pointer into lines array */

	/*
	 * Compute the number of lines needed to describe the polygon.
	 */
	fpp1 = fpp;
	cnt1 = fpp1->fp_cnt;
	cnt = 0;
	while (--cnt1 >= 0) {
		fpp1++;
		cnt += fpp1->fp_cnt - 1;
		fpp1 += fpp1->fp_cnt;
	}
	*cntp = cnt;

	/*
	 * Allocate space for the structures to hold data about the lines in
	 * the polygon.
	 */
	if ((ldp = (struct linedat *)m_alloc((long)(cnt * sizeof(struct linedat)), MR_TEMP, 0)) == NULL) {
		return(NULL);		/* not enough memory */
	}

	/*
	 * Initialize all the line start and end points. Also compute the
	 * area occupied by the polygon.
	 */
	ldp1 = ldp;
	fpp1 = fpp;
	cnt1 = fpp1->fp_cnt;
	*xminp = *xmaxp = (fpp1 + 2)->fp_pnt.p_x;
	*yminp = *ymaxp = (fpp1 + 2)->fp_pnt.p_y;
	while (--cnt1 >= 0) {
		cnt = (fpp1 + 1)->fp_cnt;
		fpp1 += 2;
		while (--cnt > 0) {
			if (fpp1->fp_pnt.p_y <= (fpp1 + 1)->fp_pnt.p_y) {
				ldp1->ld_beg.p_x = fpp1->fp_pnt.p_x;
				ldp1->ld_beg.p_y = fpp1->fp_pnt.p_y;
				ldp1->ld_end.p_x = (fpp1 + 1)->fp_pnt.p_x;
				ldp1->ld_end.p_y = (fpp1 + 1)->fp_pnt.p_y;
			}
			else {
				ldp1->ld_beg.p_x = (fpp1 + 1)->fp_pnt.p_x;
				ldp1->ld_beg.p_y = (fpp1 + 1)->fp_pnt.p_y;
				ldp1->ld_end.p_x = fpp1->fp_pnt.p_x;
				ldp1->ld_end.p_y = fpp1->fp_pnt.p_y;
			}
			if (ldp1->ld_beg.p_x < *xminp) {
				*xminp = ldp1->ld_beg.p_x;
			}
			else if (ldp1->ld_beg.p_x > *xmaxp) {
				*xmaxp = ldp1->ld_beg.p_x;
			}
			if (ldp1->ld_end.p_x < *xminp) {
				*xminp = ldp1->ld_end.p_x;
			}
			else if (ldp1->ld_end.p_x > *xmaxp) {
				*xmaxp = ldp1->ld_end.p_x;
			}
			if (ldp1->ld_beg.p_y < *yminp) {
				*yminp = ldp1->ld_beg.p_y;
			}
			if (ldp1->ld_end.p_y > *ymaxp) {
				*ymaxp = ldp1->ld_end.p_y;
			}
			fpp1++;
			ldp1++;
		}
	}

	/*
	 * Sort the lines after the y coordinate of the start of the lines.
	 */
	cnt = *cntp;
	lqsort((char *)ldp, (char *)ldp + cnt * sizeof(struct linedat));

	/*
	 * Initialize data for the Bresenham line algorithm.
	 */
	ldp1 = ldp;
	while (--cnt >= 0) {
		if (ldp1->ld_end.p_x - ldp1->ld_beg.p_x >= ldp1->ld_end.p_y - ldp1->ld_beg.p_y) {

			/*
			 * Direction between 0 and 45 degrees.
			 */
			ldp1->ld_a = 2 * (ldp1->ld_end.p_y - ldp1->ld_beg.p_y);
			ldp1->ld_b = 2 * (ldp1->ld_beg.p_x - ldp1->ld_end.p_x) + ldp1->ld_a;
			ldp1->ld_flag = D000_045;
		}
		else if (ldp1->ld_end.p_x >= ldp1->ld_beg.p_x &&
			 ldp1->ld_end.p_y - ldp1->ld_beg.p_y >= ldp1->ld_end.p_x - ldp1->ld_beg.p_x) {

			/*
			 * Direction between 45 and 90 degrees.
			 */
			ldp1->ld_a = 2 * (ldp1->ld_end.p_x - ldp1->ld_beg.p_x);
			ldp1->ld_b = 2 * (ldp1->ld_beg.p_y - ldp1->ld_end.p_y) + ldp1->ld_a;
			ldp1->ld_flag = D045_090;
		}
		else if (ldp1->ld_beg.p_x >= ldp1->ld_end.p_x &&
			 ldp1->ld_end.p_y - ldp1->ld_beg.p_y >= ldp1->ld_beg.p_x - ldp1->ld_end.p_x) {

			/*
			 * Direction between 90 and 135 degrees.
			 */
			ldp1->ld_a = 2 * (ldp1->ld_beg.p_x - ldp1->ld_end.p_x);
			ldp1->ld_b = 2 * (ldp1->ld_beg.p_y - ldp1->ld_end.p_y) + ldp1->ld_a;
			ldp1->ld_flag = D090_135;
		}
		else {

			/*
			 * Direction between 135 and 180 degrees.
			 */
			ldp1->ld_a = 2 * (ldp1->ld_end.p_y - ldp1->ld_beg.p_y);
			ldp1->ld_b = 2 * (ldp1->ld_end.p_x - ldp1->ld_beg.p_x) + ldp1->ld_a;
			ldp1->ld_flag = D135_180;
		}
		ldp1++;
	}

	return(ldp);
}	/* end of initpoly() */



/*
 * This function executes the polygon fill once.
 */

static void
dopfill(cnt, ldp, xcp, bflag)
int			cnt;	/* line count */
Register struct	linedat	*ldp;	/* pointer to array of line data */
struct		pair	*xcp;	/* pointer to were to put x coordinate pairs */
int			bflag;	/* flag indicating if the boundary shall be filled */
{
	Register struct	linedat	*ldpbeg;	/* first line left */
	Register struct	linedat	*ldpend;	/* pointer beyond lines */
	Register	pix_d	y;		/* y coordinate */
	Register struct	pair	*xcp1;		/* pointer to x coordinate pairs */
	Register	int	pcnt;		/* x coordinate pairs count */

	ldpbeg = ldp;
	ldpend = ldp + cnt;
	y = ldp->ld_beg.p_y;
	while (ldpbeg < ldpend) {

		/*
		 * Iterate all lines which are active at the moment.
		 */
		ldp = ldpbeg;
		xcp1 = xcp;
		pcnt = 0;
		while (ldp < ldpend && y >= ldp->ld_beg.p_y) {

			/*
			 * Iterate the Bresenham line algorithm until the y
			 * coordinate is incremented. The left- and rightmost
			 * x coordinates on the pixel row before y was
			 * incremented are saved. The x coordinate after y was
			 * incremented is also saved to be used as starting
			 * point in the next iteration.
			 * If we reach the end of the line, a flag is set to
			 * indicate this.
			 */
			if ((ldp->ld_flag & LINERDY) == 0) {

				/*
				 * We have not come to the end of this line.
				 * Iterate until we come to the next pixel row.
				 */
				xcp1->p_left = ldp->ld_xnxt;
				if (y == ldp->ld_end.p_y) {

					/*
					 * We have come to the last pixel row
					 * for this line.
					 */
					ldp->ld_flag |= LINERDY;
					if (xcp1->p_left <= ldp->ld_end.p_x) {
						xcp1->p_right = ldp->ld_end.p_x;
					}
					else {
						xcp1->p_right = xcp1->p_left;
						xcp1->p_left = ldp->ld_end.p_x;
					}

					/*
					 * The end points must be inserted
					 * twice otherwise we can get an odd
					 * number of line crossings on a pixel
					 * row which will cause trouble when
					 * deciding which areas are inside the
					 * polygon.
					 */
					(xcp1 + 1)->p_left = xcp1->p_left;
					(xcp1 + 1)->p_right = xcp1->p_right;
					xcp1 += 2;
					pcnt += 2;
					if (ldp == ldpbeg) {
						while (++ldpbeg < ldpend && (ldpbeg->ld_flag & LINERDY))
							;
						ldp = ldpbeg - 1;
					}
				}
				else {

					/*
					 * Iterate until we come to the next
					 * pixel row.
					 */
					xcp1->p_right = xcp1->p_left;
					switch (ldp->ld_flag) {

					case D000_045:	/* direction between 0 and 45 degrees */
						for ( ; ; ) {
							if (ldp->ld_e <= 0) {
								ldp->ld_e += ldp->ld_a;
							}
							else {
								ldp->ld_e += ldp->ld_b;
								ldp->ld_xnxt = xcp1->p_right + 1;
								break;
							}
							xcp1->p_right++;
						}
						break;

					case D045_090:	/* direction between 45 and 90 degrees */
						ldp->ld_xnxt = xcp1->p_right;
						if (ldp->ld_e <= 0) {
							ldp->ld_e += ldp->ld_a;
						}
						else {
							ldp->ld_e += ldp->ld_b;
							ldp->ld_xnxt++;
						}
						break;

					case D090_135:	/* direction between 90 and 135 degrees */
						ldp->ld_xnxt = xcp1->p_right;
						if (ldp->ld_e <= 0) {
							ldp->ld_e += ldp->ld_a;
						}
						else {
							ldp->ld_e += ldp->ld_b;
							ldp->ld_xnxt--;
						}
						break;

					case D135_180:	/* direction between 135 and 180 degrees */
						for ( ; ; ) {
							if (ldp->ld_e <= 0) {
								ldp->ld_e += ldp->ld_a;
							}
							else {
								ldp->ld_e += ldp->ld_b;
								ldp->ld_xnxt = xcp1->p_left - 1;
								break;
							}
							xcp1->p_left--;
						}
						break;
					}
					xcp1++;
					pcnt++;
				}
			}
			ldp++;
		}

		/*
		 * Draw lines in the areas which have an odd number of lines
		 * to the left.
		 */
		if (pcnt > 0) {
			fillrow(xcp, pcnt, y, bflag);
		}

		/*
		 * The next pixel row.
		 */
		y++;
	}

	return;
}	/* end of dopfill() */



/*
 * This function fills those parts of a pixel row which have an odd number
 * of line crossing points to the left. It also handles the necessary
 * adjustments if the boundary shall not be filled.
 */

static void
fillrow(xcp, cnt, y, bflag)
Register struct	pair	*xcp;	/* pointer to coordinate pairs describing a line crossing */
Register	int	cnt;	/* number of line crossings */
Register	pix_d	y;	/* y coordinate, i.e. pixel row */
Register	int	bflag;	/* flag indicating if the boundary shall be filled */
{
	Register	  iwindow *wsp;		/* pointer to internal window status */
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  pix_d	  left;		/* left side of pixel row to fill */
	Register	  pix_d	  right;	/* right side of pixel row to fill */
	Register	  pix_d	  skip;		/* skip drawing this far */
	Register struct	  bmustat *busp;	/* pointer to drawing status */
	short			  psz;		/* pattern size */
	int			  cppy;		/* current pattern pointer y */
	int			  ptn;		/* value to write to current pattern pointer reg. */

	/*
	 * First sort the line crossings.
	 */
	pqsort((char *)xcp, (char *)xcp + cnt * sizeof(struct pair));

	cmdreg = GCADDR();
	busp = &Gv_bmu;
	wsp = Gv_draw.ds_wsp;
	psz = wsp->iw_pep.p_y - wsp->iw_psp.p_y + 1;
	if ((cppy = y % psz + wsp->iw_cpp.p_x) > wsp->iw_pep.p_y) {
		cppy -= psz;
	}
	psz = wsp->iw_pep.p_x - wsp->iw_psp.p_x + 1;
	y += busp->bm_offs.p_y;
	skip = xcp->p_right;
	while (cnt > 0) {
		if (bflag == 0) {
			left = xcp->p_left;
			right = (xcp + 1)->p_right;
		}
		else {
			left = xcp->p_right + 1;
			right = (xcp + 1)->p_left - 1;
			if (left <= skip) {
				left = skip + 1;
			}
			if (xcp->p_right > skip) {
				skip = xcp->p_right;
			}
			if ((xcp + 1)->p_right > skip) {
				skip = (xcp + 1)->p_right;
			}
		}
		if (left <= right) {
			if ((ptn = left % psz + wsp->iw_cpp.p_x) > wsp->iw_pep.p_x) {
				ptn -= psz;
			}
			ptn = Ptncoord(ptn, cppy);
			left += busp->bm_offs.p_x;
			right += busp->bm_offs.p_x + 1;
			if (wsp->iw_stat & BPLANES) {

				/*
				 * We must clear the line first.
				 */
				ACCWEMPTY();
				AWTCMD(Wpr(RN_PRC0), cmdreg);
				AWTCMD(ptn, cmdreg);
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_ibmask, cmdreg);
				AWTCMD(Amove(), cmdreg);
				AWTCMD(left, cmdreg);
				ACCWEMPTY();
				AWTCMD(y, cmdreg);
				AWTCMD(Aline(AR_DCON, wsp->iw_andclr, 0), cmdreg);
				AWTCMD(right, cmdreg);
				AWTCMD(y, cmdreg);
				AWTCMD(Wpr(RN_CL0), cmdreg);
				AWTCMD(wsp->iw_mcbcol, cmdreg);
				AWTCMD(Wpr(RN_CL1), cmdreg);
				AWTCMD(wsp->iw_mcfcol, cmdreg);
			}
			ACCWEMPTY();
			AWTCMD(Wpr(RN_PRC0), cmdreg);
			AWTCMD(ptn, cmdreg);
			AWTCMD(Amove(), cmdreg);
			AWTCMD(left, cmdreg);
			AWTCMD(y, cmdreg);
			AWTCMD(Aline(AR_DCON, wsp->iw_opclr, 0), cmdreg);
			AWTCMD(right, cmdreg);
			AWTCMD(y, cmdreg);
		}
		xcp += 2;
		cnt -= 2;
	}

	return;
}	/* end of fillrow() */



/*
 * Quicker sort routine used to sort the lines after the starting y coordinate.
 */

static void
lqsort(firstp, lastp)
char	*firstp;	/* pointer to first element to sort */
char	*lastp;		/* pointer beyond last element to sort */
{
	Register	  char	*ip;
	Register	  char	*jp;
	Register	  char	*lp;
	Register	  char	*hp;
	Register unsigned int	n;
	point			tmp;	/* used when swapping elements */

restart:
	if ((n = lastp - firstp) <= sizeof(struct linedat)) {
		return;
	}
	n /= 2 * sizeof(struct linedat);
	n *= sizeof(struct linedat);
	ip = firstp;
	hp = lp = ip + n;
	jp = lastp - sizeof(struct linedat);
	for( ; ; ) {
		if (ip < lp) {
			if (((struct linedat *)ip)->ld_beg.p_y == ((struct linedat *)lp)->ld_beg.p_y) {
				lp -= sizeof(struct linedat);
				tmp = ((struct linedat *)ip)->ld_beg;
				((struct linedat *)ip)->ld_beg = ((struct linedat *)lp)->ld_beg;
				((struct linedat *)lp)->ld_beg = tmp;
				tmp = ((struct linedat *)ip)->ld_end;
				((struct linedat *)ip)->ld_end = ((struct linedat *)lp)->ld_end;
				((struct linedat *)lp)->ld_end = tmp;
				continue;
			}
			if (((struct linedat *)ip)->ld_beg.p_y < ((struct linedat *)lp)->ld_beg.p_y) {
				ip += sizeof(struct linedat);
				continue;
			}
		}

again:
		if (jp > hp) {
			if (((struct linedat *)hp)->ld_beg.p_y == ((struct linedat *)jp)->ld_beg.p_y) {
				hp += sizeof(struct linedat);
				tmp = ((struct linedat *)hp)->ld_beg;
				((struct linedat *)hp)->ld_beg = ((struct linedat *)jp)->ld_beg;
				((struct linedat *)jp)->ld_beg = tmp;
				tmp = ((struct linedat *)hp)->ld_end;
				((struct linedat *)hp)->ld_end = ((struct linedat *)jp)->ld_end;
				((struct linedat *)jp)->ld_end = tmp;
				goto again;
			}
			if (((struct linedat *)hp)->ld_beg.p_y > ((struct linedat *)jp)->ld_beg.p_y) {
				if (ip == lp) {
					hp += sizeof(struct linedat);
					tmp = ((struct linedat *)ip)->ld_beg;
					((struct linedat *)ip)->ld_beg = ((struct linedat *)jp)->ld_beg;
					((struct linedat *)jp)->ld_beg = ((struct linedat *)hp)->ld_beg;
					((struct linedat *)hp)->ld_beg = tmp;
					tmp = ((struct linedat *)ip)->ld_end;
					((struct linedat *)ip)->ld_end = ((struct linedat *)jp)->ld_end;
					((struct linedat *)jp)->ld_end = ((struct linedat *)hp)->ld_end;
					((struct linedat *)hp)->ld_end = tmp;
					ip = lp += sizeof(struct linedat);
					goto again;
				}
				tmp = ((struct linedat *)ip)->ld_beg;
				((struct linedat *)ip)->ld_beg = ((struct linedat *)jp)->ld_beg;
				((struct linedat *)jp)->ld_beg = tmp;
				tmp = ((struct linedat *)ip)->ld_end;
				((struct linedat *)ip)->ld_end = ((struct linedat *)jp)->ld_end;
				((struct linedat *)jp)->ld_end = tmp;
				jp -= sizeof(struct linedat);
				ip += sizeof(struct linedat);
				continue;
			}
			jp -= sizeof(struct linedat);
			goto again;
		}

		if (ip == lp) {
			if (lp - firstp >= lastp - hp) {
				lqsort(hp + sizeof(struct linedat), lastp);
				lastp = lp;
			}
			else {
				lqsort(firstp, lp);
				firstp = hp + sizeof(struct linedat);
			}
			goto restart;
		}

		lp -= sizeof(struct linedat);
		tmp = ((struct linedat *)jp)->ld_beg;
		((struct linedat *)jp)->ld_beg = ((struct linedat *)ip)->ld_beg;
		((struct linedat *)ip)->ld_beg = ((struct linedat *)lp)->ld_beg;
		((struct linedat *)lp)->ld_beg = tmp;
		tmp = ((struct linedat *)jp)->ld_end;
		((struct linedat *)jp)->ld_end = ((struct linedat *)ip)->ld_end;
		((struct linedat *)ip)->ld_end = ((struct linedat *)lp)->ld_end;
		((struct linedat *)lp)->ld_end = tmp;
		jp = hp -= sizeof(struct linedat);
	}
}	/* end of lqsort() */



/*
 * Quicker sort function used to sort the line crossing coordinate pairs.
 */

static void
pqsort(firstp, lastp)
char	*firstp;	/* pointer to first element to sort */
char	*lastp;		/* pointer beyond last element to sort */
{
	Register	  char	*ip;
	Register	  char	*jp;
	Register	  char	*lp;
	Register	  char	*hp;
	Register unsigned int	n;
	struct	 	  pair	tmp;	/* used when swapping elements */

restart:
	if ((n = lastp - firstp) <= sizeof(struct pair)) {
		return;
	}
	n /= 2 * sizeof(struct pair);
	n *= sizeof(struct pair);
	ip = firstp;
	hp = lp = ip + n;
	jp = lastp - sizeof(struct pair);
	for( ; ; ) {
		if (ip < lp) {
			if (((struct pair *)ip)->p_left == ((struct pair *)lp)->p_left &&
			    ((struct pair *)ip)->p_right == ((struct pair *)lp)->p_right) {
				lp -= sizeof(struct pair);
				tmp = *((struct pair *)ip);
				*((struct pair *)ip) = *((struct pair *)lp);
				*((struct pair *)lp) = tmp;
				continue;
			}
			if (((struct pair *)ip)->p_left < ((struct pair *)lp)->p_left ||
			    (((struct pair *)ip)->p_left == ((struct pair *)lp)->p_left &&
			     ((struct pair *)ip)->p_right < ((struct pair *)lp)->p_right)) {
				ip += sizeof(struct pair);
				continue;
			}
		}

again:
		if (jp > hp) {
			if (((struct pair *)hp)->p_left == ((struct pair *)jp)->p_left &&
			    ((struct pair *)hp)->p_right == ((struct pair *)jp)->p_right) {
				hp += sizeof(struct pair);
				tmp = *((struct pair *)hp);
				*((struct pair *)hp) = *((struct pair *)jp);
				*((struct pair *)jp) = tmp;
				goto again;
			}
			if (((struct pair *)hp)->p_left > ((struct pair *)jp)->p_left ||
			    (((struct pair *)hp)->p_left == ((struct pair *)jp)->p_left &&
			     ((struct pair *)hp)->p_right > ((struct pair *)jp)->p_right)) {
				if (ip == lp) {
					hp += sizeof(struct pair);
					tmp = *((struct pair *)ip);
					*((struct pair *)ip) = *((struct pair *)jp);
					*((struct pair *)jp) = *((struct pair *)hp);
					*((struct pair *)hp) = tmp;
					ip = lp += sizeof(struct pair);
					goto again;
				}
				tmp = *((struct pair *)ip);
				*((struct pair *)ip) = *((struct pair *)jp);
				*((struct pair *)jp) = tmp;
				jp -= sizeof(struct pair);
				ip += sizeof(struct pair);
				continue;
			}
			jp -= sizeof(struct pair);
			goto again;
		}

		if (ip == lp) {
			if (lp - firstp >= lastp - hp) {
				pqsort(hp + sizeof(struct pair), lastp);
				lastp = lp;
			}
			else {
				pqsort(firstp, lp);
				firstp = hp + sizeof(struct pair);
			}
			goto restart;
		}

		lp -= sizeof(struct pair);
		tmp = *((struct pair *)jp);
		*((struct pair *)jp) = *((struct pair *)ip);
		*((struct pair *)ip) = *((struct pair *)lp);
		*((struct pair *)lp) = tmp;
		jp = hp -= sizeof(struct pair);
	}
}	/* end of pqsort() */
