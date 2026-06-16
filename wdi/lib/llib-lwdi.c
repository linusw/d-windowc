/* llib-lwdi.c */

/*
 * This file contains the LINT library for the WDI library.
 */

/* 1986-01-14, Peter Andersson, Dataindustrier DIAB AB */


/*LINTLIBRARY*/

#ifdef __STDC__
#undef __STDC__
#endif /* __STDC__ */

#define volatile /* as empty */

#include	<wdi.h>
#include	<wdidraw.h>


void
v_init(cfp)
config	*cfp;
{ return; }

int
v_wopen(winp)
window	*winp;
{ return(0); }

int
v_nxtwn()
{ return(0); }

void
v_wclose(wn)
int	wn;
{ return; }

int
v_walter(wn, winp)
int	wn;
window	*winp;
{ return(0); }

int
v_wlevel(wn)
int	wn;
{ return(0); }

int
v_wstat(wn, winp)
int	wn;
window	*winp;
{ return(0); }

int
v_wflags(wn, flags)
int	wn;
word	flags;
{ return(0); }

int
v_whead(wn, cp, sgn, flags)
int		wn;
unsigned char	*cp;
int		sgn;
word		flags;
{ return(0); }

int
v_wicon(wn, icp)
int	wn;
icon	*icp;
{ return(0); }

int
v_rmicon(wn)
int	wn;
{ return(0); }

int
v_rm1icon(wn, id)
int	wn;
int	id;
{ return(0); }

int
v_levact(wn, tfp, ntfp)
int	wn;
int	(*tfp)();
int	(*ntfp)();
{ return(0); }

int
v_chact(wn, cfp)
int	wn;
int	(*cfp)();
{ return(0); }

int
v_clact(wn, cfp)
int	wn;
int	(*cfp)();
{ return(0); }

void
v_bground(bpp, bcol, fcol, ccol)
word	*bpp;
col_t	bcol;
col_t	fcol;
col_t	ccol;
{ return; }

void
v_drawbg()
{ return; }

int
v_mpnt(wn, mpp)
int	wn;
mouse	*mpp;
{ return(0); }

int
v_mpglbl(wn)
int	wn;
{ return(0); }

int
v_mvmous(wn, xp, yp)
int	wn;
int	*xp;
int	*yp;
{ return(0); }

void
v_mpenble()
{ return; }

void
v_mpdisble()
{ return; }

int
v_restore()
{ return; }

int
v_wtol(wn)
int	wn;
{ return(0); }

int
v_opncnt()
{ return(0); }

void
v_mousch(type, x, y)
int	type;
int	x;
int	y;
{ return; }

void
v_kbputs(cp, len)
char	*cp;
int	len;
{ return; }

int
v_defsgen(sghp)
symbghd	*sghp;
{ return(0); }

int
v_defsymb(sgn, mincode, maxcode, sbpp)
int	sgn;
int	mincode;
int	maxcode;
word	*sbpp;
{ return(0); }

int
v_freesgen(sgn)
int	sgn;
{ return(0); }

unsigned char *
v_gcptxt(wn)
int	wn;
{ return((unsigned char *)0); }

void
v_dcptxt(wn)
int	wn;
{ return; }

int
v_bmstat(wn, wp, hp, bp)
int	wn;
int	*wp;
int	*hp;
int	*bp;
{ return(0); }

int
v_bmdump(wn, xorg, yorg, xsz, ysz, bp)
int		wn;
int		xorg;
int		yorg;
int		xsz;
int		ysz;
unsigned char	*bp;
{ return(0); }

void
v_cblink()
{ return; }



int
v_pdraw(wn)
int	wn;
{ return(0); }

void
v_edraw()
{ return; }

int
v_swrit(sp, len)
unsigned char	*sp;
int		len;
{ return(0); }

int
v_scroll(down, up, step)
int	down;
int	up;
int	step;
{ return(0); }

int
v_mvscur(x, y)
pix_d	x;
pix_d	y;
{ return(0); }

int
v_gscur(xp, yp)
int	*xp;
int	*yp;
{ return(0); }

int
v_sgincr(xincr, yincr)
pix_d	xincr;
pix_d	yincr;
{ return(0); }

int
v_symcol(bcol, fcol)
col_t	bcol;
col_t	fcol;
{ return(0); }

int
v_srot(rot)
int	rot;
{ return(0); }

int
v_ulon()
{ return(0); }

int
v_uloff()
{ return(0); }

int
v_scon()
{ return(0); }

int
v_scoff()
{ return(0); }

int
v_onscbl()
{ return(0); }

int
v_offscbl()
{ return(0); }

int
v_sgchange(sgn)
int	sgn;
{ return(0); }

int
v_gmouse(xp, yp)
int	*xp;
int	*yp;
{ return(0); }

int
v_onmp()
{ return(0); }

int
v_offmp()
{ return(0); }

int
v_hcross(x, y, xsize, ysize)
int	x;
int	y;
int	xsize;
int	ysize;
{ return(0); }

int
v_ghcross(xp, yp, wp, hp)
int	*xp;
int	*yp;
int	*wp;
int	*hp;
{ return(0); }

int
v_dot(x, y)
int	x;
int	y;
{ return(0); }

int
v_cdot(x, y, col)
int	x;
int	y;
col_t	col;
{ return(0); }

int
v_getdot(x, y, colp)
int	x;
int	y;
col_t	*colp;
{ return(0); }

int
v_line(x1, y1, x2, y2)
int	x1;
int	y1;
int	x2;
int	y2;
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
v_rect(x1, y1, x2, y2)
int	x1;
int	y1;
int	x2;
int	y2;
{ return(0); }

int
v_polyl(n, bp)
int	n;
pix_d	*bp;
{ return(0); }

int
v_polyg(n, bp)
int	n;
pix_d	*bp;
{ return(0); }

int
v_fcirc(xc, yc, r)
int	xc;
int	yc;
int	r;
{ return(0); }

int
v_circ(xc, yc, r)
int	xc;
int	yc;
int	r;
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
v_polyfill(fpp, bflag)
union	fpolydt	*fpp;
int		bflag;
{ return(0); }

int
v_fill(x1, y1, x2, y2)
int	x1;
int	y1;
int	x2;
int	y2;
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
v_paint(x, y, edgc, eflg)
int	x;
int	y;
col_t	edgc;
int	eflg;
{ return(0); }

int
v_pxwrt(xs, xe, y, colp)
int	xs;
int	xe;
int	y;
col_t	*colp;
{ return(0); }

int
v_clrall()
{ return(0); }

int
v_clear(left, right, down, up)
int	left;
int	right;
int	down;
int	up;
{ return(0); }

int
v_onep()
{ return(0); }

int
v_offep()
{ return(0); }

int
v_bplanes(mask)
col_t	mask;
{ return(0); }

int
v_pattern(start, n, bp)
int	start;
int	n;
word	*bp;
{ return(0); }

int
v_sparea(psx, psy, pex, pey)
int	psx;
int	psy;
int	pex;
int	pey;
{ return(0); }

int
v_scpp(ppx, ppy)
int	ppx;
int	ppy;
{ return(0); }

int
v_sopmod(opm)
int	opm;
{ return(0); }

int
v_scolmod(colm)
int	colm;
{ return(0); }

int
v_smodes(opm, col)
int	opm;
int	col;
{ return(0); }

int
v_sbcolr(bcol)
col_t	bcol;
{ return(0); }

int
v_sfcolr(fcol)
col_t	fcol;
{ return(0); }

int
v_scolrs(bcol, fcol)
col_t	bcol;
col_t	fcol;
{ return(0); }

int
v_invmsk(imsk)
col_t	imsk;
{ return(0); }

int
v_sccmp(ccmp)
col_t	ccmp;
{ return(0); }

int
v_scarea(x, y, xsize, ysize)
int	x;
int	y;
int	xsize;
int	ysize;
{ return(0); }



void
v_cpmem(sp, dp, size)
char	*sp;
char	*dp;
int	size;
{ return; }
