/* llib-ltvdi */

/*
 * This file contains the LINT library for the TVDI library.
 */

/* 1987-09-30, Diab Data AB */


/*LINTLIBRARY*/

#define volatile /* as empty */

#include	<vmehr1/tvdi.h>
#include	<vmehr1/tvdidraw.h>


v_init(p)
config	*p;
{ return; }

int
v_defsgen(p)
symbghd *p;
{ return(0); }

int
v_defsymb(sgn, mincode, maxcode, sbpp)
int	sgn;
int	mincode;
int	maxcode;
word	*sbpp;
{ return(0); }

v_pdraw()
{ return; }

v_edraw()
{ return; }

int
v_freesgen(sgn)
int	sgn;
{ return(0); }

v_mousch(type, x, y)
int	type;
int	x;
int	y;
{ return; }

v_mpdisble()
{ return; }

v_mpenble()
{ return; }

int
v_mpnt(mpp)
mouse	*mpp;
{ return(0); }



int
v_arc(xc, yc, xs, ys, xe, ye, dir)
int	xc;
int	yc;
int	xs;
int	ys;
int	xe;
int	ye;
int	dir;
{ return(0); }

int
v_bplanes(mask)
col_t	mask;
{ return(0); }

int
v_cdot(x, y, col)
int	x;
int	y;
col_t	col;
{ return(0); }

int
v_cfill(x1, y1, x2, y2, col)
int	x1;
int	y1;
int	x2;
int	y2;
col_t	col;
{ return(0); }

int
v_circ(xc, yc, r)
int	xc;
int	yc;
int	r;
{ return(0); }

int
v_clear(left, right, down, up)
int	left;
int	right;
int	down;
int	up;
{ return(0); }

int
v_cline(x1, y1, x2, y2, col)
int	x1;
int	y1;
int	x2;
int	y2;
col_t	col;
{ return(0); }

int
v_clrall()
{ return(0); }

int
v_dot(x, y)
int	x;
int	y;
{ return(0); }

int
v_earc(a, b, xc, yc, xs, ys, xe, ye, dir)
int	a;
int	b;
int	xc;
int	yc;
int	xs;
int	ys;
int	xe;
int	ye;
int	dir;
{ return(0); }

int
v_ellip(xc, yc, a, b, dx)
int	xc;
int	yc;
int	a;
int	b;
int	dx;
{ return(0); }

int
v_onep()
{ return(0); }

int
v_offep()
{ return(0); }

int
v_fcirc(xc, yc, r)
int	xc;
int	yc;
int	r;
{ return(0); }

int
v_fill(x1, y1, x2, y2)
int	x1;
int	y1;
int	x2;
int	y2;
{ return(0); }

int
v_gmouse(xp, yp)
int	*xp;
int	*yp;
{ return(0); }

int
v_gscur(xp, yp)
int	*xp;
int	*yp;
{ return(0); }

int
v_hcross(x, y, xsize, ysize)
int	x;
int	y;
int	xsize;
int	ysize;
{ return(0); }

int
v_invmsk(imsk)
col_t	imsk;
{ return(0); }

int
v_larc(xc, yc, xs, ys, len, xep, yep)
int	xc;
int	yc;
int	xs;
int	ys;
int	len;
int	*xep;
int	*yep;
{ return(0); }

int
v_line(x1, y1, x2, y2)
int	x1;
int	y1;
int	x2;
int	y2;
{ return(0); }

int
v_mvscur(x, y)
int	x;
int	y;
{ return(0); }

int
v_paint(x, y, edgc, eflg)
int	x;
int	y;
col_t	edgc;
int	eflg;
{ return(0); }

int
v_pattern(start, n, bp)
int	start;
int	n;
word	*bp;
{ return(0); }

int
v_polyfill(fpp, bflag)
union	fpolydt	*fpp;
int		bflag;
{ return(0); }

int
v_polyg(n, bp)
int	n;
pix_d	*bp;
{ return(0); }

int
v_polyl(n, bp)
int	n;
pix_d	*bp;
{ return(0); }

int
v_pxwrt(xs, xe, y, colp)
int	xs;
int	xe;
int	y;
col_t	*colp;
{ return(0); }

int
v_rect(x1, y1, x2, y2)
int	x1;
int	y1;
int	x2;
int	y2;
{ return(0); }

int
v_sbcolr(bcol)
col_t	bcol;
{ return(0); }

int
v_onscbl()
{ return(0); }

int
v_offscbl()
{ return(0); }

int
v_scarea(x, y, xsize, ysize)
int	x;
int	y;
int	xsize;
int	ysize;
{ return(0); }

int
v_sccmp(ccmp)
col_t	ccmp;
{ return(0); }

int
v_scolmod(colm)
int	colm;
{ return(0); }

int
v_scolrs(bcol, fcol)
col_t	bcol;
col_t	fcol;
{ return(0); }

int
v_scpp(ppx, ppy)
int	ppx;
int	ppy;
{ return(0); }

int
v_scroll(down, up, step)
int	down;
int	up;
int	step;
{ return(0); }

int
v_scon()
{ return(0); }

int
v_scoff()
{ return(0); }

int
v_sfcolr(fcol)
col_t	fcol;
{ return(0); }

int
v_sgchange(sgn)
int	sgn;
{ return(0); }

int
v_sgincr(xincr, yincr)
int	xincr;
int	yincr;
{ return(0); }

int
v_smodes(opm, col)
int	opm;
int	col;
{ return(0); }

int
v_sopmod(opm)
int	opm;
{ return(0); }

int
v_sparea(psx, psy, pex, pey)
int	psx;
int	psy;
int	pex;
int	pey;
{ return(0); }

int
v_srot(rot)
int	rot;
{ return(0); }

int
v_swrit(sp, len)
unsigned char	*sp;
int		len;
{ return(0); }

int
v_symcol(bcol, fcol)
col_t	bcol;
col_t	fcol;
{ return(0); }



v_cpmem(sp, dp, size)
char	*sp;
char	*dp;
int	size;
{ return; }
