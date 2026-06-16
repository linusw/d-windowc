/* usersupplied.c */

/*
 * This file contains user supplied functions for the Picture Object Code
 * Interpreter and the Memory Management Routines (MMR).
 */

/* 1986-04-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	uo_echk()
 *	uo_pdot()
 *	uo_ppaint()
 *	uo_pstring()
 *	uo_pline()
 *	uo_pbox()
 *	uo_pfillbox()
 *	uo_pellipse()
 *	u_sbrk()
 */

#include	<dwinc.h>
#include	"../h/defs.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function is called by the Picture Object Code Interpreter to check if
 * any floating point errors or if the timeout has been activated.
 * A zero value is returned if no errors, otherwise a non-zero value.
 */

int
uo_echk()
{
	extern	int	errno;

	if (Intperr != OK || errno != 0) {
		if (errno != 0) {
			Intperr = FLOATERR;
		}
		return(1);	/* an error has occured */
	}

	return(0);		/* no error */
}	/* end of uo_echk() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed a dot primitive.
 */

uo_pdot(x, y, col)
int	x;		/* x coordinate of dot */
int	y;		/* y coordinate of dot */
int	col;		/* colour */
{
	Register struct	dotpr	*dpp;	/* pointer to dot save structure */
	static	 struct	dotpr	*dppsav;/* save of next entry */
	char			*m_alloc();

#ifdef DEBUG
	printf("dot:\t %d, %d, %d\n", x, y, col);
#endif
	if ((Prcntp->pc_dot % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((dppsav = (struct dotpr *)m_alloc((long)(PRIMBLK * sizeof(struct dotpr)),
		     MR_DOT, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_dot++;
	dpp = dppsav;
	dpp->dp_x = x;
	dpp->dp_y = y;
	dpp->dp_col = col;
	dppsav = dpp + 1;

	return;
}	/* end of uo_pdot() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed a paint primitive.
 */

uo_ppaint(x, y, col)
int	x;		/* x coordinate of start of paint */
int	y;		/* y coordinate of start of paint */
int	col;		/* colour */
{
	Register struct	paintpr	*ppp;	/* pointer to paint save structure */
	static	 struct	paintpr	*pppsav;/* save of next entry */
	char			*m_alloc();

#ifdef DEBUG
	printf("paint:\t %d, %d, %d\n", x, y, col);
#endif
	if ((Prcntp->pc_paint % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((pppsav = (struct paintpr *)m_alloc((long)(PRIMBLK * sizeof(struct paintpr)),
		     MR_PAINT, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_paint++;
	ppp = pppsav;
	ppp->pp_x = x;
	ppp->pp_y = y;
	ppp->pp_col = col;
	pppsav = ppp + 1;

	return;
}	/* end of uo_ppaint() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed a string primitive.
 */

uo_pstring(x, y, col, font, index, vcnt, vp)
int	x;		/* x coordinate of lower left corner of value */
int	y;		/* y coordinate of lower left corner of value */
int	col;		/* colour */
int	font;		/* character font to use */
int	index;		/* index to string */
int	vcnt;		/* value count */
double	*vp;		/* pointer to array of values */
{
	Register char	*spp;	/* pointer to string save structure */
	Register double	*vp2;	/* pointer to destination of values */
	static	 char	*sppsav;/* save of next entry */
	char		*m_alloc();

#ifdef DEBUG
	printf("string:\t %d, %d, %d, %d, %d, %d\n", x, y, col, font, index, vcnt);
#endif
	if ((Prcntp->pc_str % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((sppsav = m_alloc((long)(PRIMBLK * Svalsz), MR_STRING, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_str++;
	spp = sppsav;
	((struct strpr *)spp)->sp_x = x;
	((struct strpr *)spp)->sp_y = y;
	((struct strpr *)spp)->sp_col = col;
	((struct strpr *)spp)->sp_font = font;
	((struct strpr *)spp)->sp_index = index;
	((struct strpr *)spp)->sp_vcnt = vcnt;

	/*
	 * Copy the values.
	 */
	vp2 = (double *)(spp + sizeof(struct strpr));
	while (--vcnt >= 0) {
		*vp2 = *vp;
		vp2++;
		vp++;
	}

	sppsav = spp + Svalsz;

	return;
}	/* end of uo_pstring() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed a line primitive.
 */

uo_pline(x1, y1, x2, y2, col)
int	x1;		/* x coordinate of start of line */
int	y1;		/* y coordinate of start of line */
int	x2;		/* x coordinate of end of line */
int	y2;		/* y coordinate of end of line */
int	col;		/* colour */
{
	Register struct	linepr	*lpp;	/* pointer to line save structure */
	static	 struct	linepr	*lppsav;/* save of next entry */
	char			*m_alloc();

#ifdef DEBUG
	printf("line:\t %d, %d, %d, %d, %d\n", x1, y1, x2, y2, col);
#endif
	if ((Prcntp->pc_line % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((lppsav = (struct linepr *)m_alloc((long)(PRIMBLK * sizeof(struct linepr)),
		     MR_LINE, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_line++;
	lpp = lppsav;

	/*
	 * If x1 == x2 make y1 <= y2 or if y1 == y2 make x1 <= x2.
	 * If both x1 != x2 and y1 != y2 make x1 < x2.
	 */
	if ((pix_d)x1 == (pix_d)x2) {
		lpp->lp_x1 = lpp->lp_x2 = x1;
		if ((pix_d)y1 <= (pix_d)y2) {
			lpp->lp_y1 = y1;
			lpp->lp_y2 = y2;
		}
		else {
			lpp->lp_y1 = y2;
			lpp->lp_y2 = y1;
		}
	}
	else if ((pix_d)y1 == (pix_d)y2) {
		lpp->lp_y1 = lpp->lp_y2 = y1;
		if ((pix_d)x1 <= (pix_d)x2) {
			lpp->lp_x1 = x1;
			lpp->lp_x2 = x2;
		}
		else {
			lpp->lp_x1 = x2;
			lpp->lp_x2 = x1;
		}
	}
	else {
		if ((pix_d)x1 < (pix_d)x2) {
			lpp->lp_x1 = x1;
			lpp->lp_y1 = y1;
			lpp->lp_x2 = x2;
			lpp->lp_y2 = y2;
		}
		else {
			lpp->lp_x1 = x2;
			lpp->lp_y1 = y2;
			lpp->lp_x2 = x1;
			lpp->lp_y2 = y1;
		}
	}
	lpp->lp_col = col;
	lppsav = lpp + 1;

	return;
}	/* end of uo_pline() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed a box primitive.
 */

uo_pbox(x1, y1, x2, y2, col)
int	x1;		/* x coordinate of corner 1 */
int	y1;		/* y coordinate of corner 1 */
int	x2;		/* x coordinate of corner 2 */
int	y2;		/* y coordinate of corner 2 */
int	col;		/* colour */
{
	Register struct	boxpr	*bpp;	/* pointer to box save structure */
	static	 struct	boxpr	*bppsav;/* save of next entry */
	char			*m_alloc();

#ifdef DEBUG
	printf("box:\t %d, %d, %d, %d, %d\n", x1, y1, x2, y2, col);
#endif
	if ((Prcntp->pc_box % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((bppsav = (struct boxpr *)m_alloc((long)(PRIMBLK * sizeof(struct boxpr)),
		     MR_BOX, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_box++;
	bpp = bppsav;

	/*
	 * Make sure that x1,y1 is the lower left corner and x2,y2 is the
	 * upper right corner.
	 */
	if ((pix_d)x1 <= (pix_d)x2) {
		bpp->bp_x1 = x1;
		bpp->bp_x2 = x2;
	}
	else {
		bpp->bp_x1 = x2;
		bpp->bp_x2 = x1;
	}
	if ((pix_d)y1 <= (pix_d)y2) {
		bpp->bp_y1 = y1;
		bpp->bp_y2 = y2;
	}
	else {
		bpp->bp_y1 = y2;
		bpp->bp_y2 = y1;
	}
	bpp->bp_col = col;
	bppsav = bpp + 1;

	return;
}	/* end of uo_pbox() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed a fillbox primitive.
 */

uo_pfillbox(x1, y1, x2, y2, col)
int	x1;		/* x coordinate of corner 1 */
int	y1;		/* y coordinate of corner 1 */
int	x2;		/* x coordinate of corner 2 */
int	y2;		/* y coordinate of corner 2 */
int	col;		/* colour */
{
	Register struct	fboxpr	*fpp;	/* pointer to fillbox save structure */
	static	 struct	fboxpr	*fppsav;/* save of next entry */
	char			*m_alloc();

#ifdef DEBUG
	printf("fillbox: %d, %d, %d, %d, %d\n", x1, y1, x2, y2, col);
#endif
	if ((Prcntp->pc_fbox % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((fppsav = (struct fboxpr *)m_alloc((long)(PRIMBLK * sizeof(struct fboxpr)),
		     MR_FBOX, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_fbox++;
	fpp = fppsav;

	/*
	 * Make sure that x1,y1 is the lower left corner and x2,y2 is the
	 * upper right corner.
	 */
	if ((pix_d)x1 <= (pix_d)x2) {
		fpp->fp_x1 = x1;
		fpp->fp_x2 = x2;
	}
	else {
		fpp->fp_x1 = x2;
		fpp->fp_x2 = x1;
	}
	if ((pix_d)y1 <= (pix_d)y2) {
		fpp->fp_y1 = y1;
		fpp->fp_y2 = y2;
	}
	else {
		fpp->fp_y1 = y2;
		fpp->fp_y2 = y1;
	}
	fpp->fp_col = col;
	fppsav = fpp + 1;

	return;
}	/* end of uo_pfillbox() */



/*
 * This function is called by the Picture Object Code Interpreter when it has
 * computed an ellipse primitive.
 */

uo_pellipse(xc, yc, xs, ys, col)
int	xc;		/* x coordinate of center */
int	yc;		/* y coordinate of center */
int	xs;		/* x size */
int	ys;		/* y size */
int	col;		/* colour */
{
	Register struct	ellippr	*epp;	/* pointer to ellipse save structure */
	static	 struct	ellippr	*eppsav;/* save of next entry */
	char			*m_alloc();

#ifdef DEBUG
	printf("ellipse: %d, %d, %d, %d, %d\n", xc, yc, xs, ys, col);
#endif
	if ((Prcntp->pc_ellip % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((eppsav = (struct ellippr *)m_alloc((long)(PRIMBLK * sizeof(struct ellippr)),
		     MR_ELLIP, Pictno)) == NULL) {
			Intperr = MEMERR;
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_ellip++;
	epp = eppsav;
	epp->ep_xc = xc;
	epp->ep_yc = yc;
	epp->ep_xs = xs;
	epp->ep_ys = ys;
	epp->ep_col = col;
	eppsav = epp + 1;

	return;
}	/* end of uo_pellipse() */



/*
 * Allocate memory.
 */

char *
u_sbrk(size)
long	size;
{
	char	*p;		/* pointer */
	char	*sbrk();

	if ((int)(p = sbrk((int)size)) < 0) {
		return((char *)NULL);
	}

	return(p);
}	/* end of u_sbrk() */
