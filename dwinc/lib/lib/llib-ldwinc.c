/* llib-ldwinc */

/*
 * This file contains the LINT library for the DWINC library.
 */

/* 1987-09-19, Diab Data AB */

#include	<stdio.h>
#include	<dwinc/dwinc.h>
#include	<dwinc/vg100io.h>

/*LINTLIBRARY*/


int
winalter(fd, waltp)
int		fd;
struct	waltdat	*waltp;
{ return(0); }

int
winccmt(fd, cmapp)
int		fd;
struct	colmap	*cmapp;
{ return(0); }

int
wincfmt(fd, fmapp)
int		fd;
struct	fontmap	*fmapp;
{ return(0); }

int
winchbg(fd, bgp)
int		fd;
struct	bgdata	*bgp;
{ return(0); }

int
wincnt(fd, wcp)
int		fd;
struct	opnstat	*wcp;
{ return(0); }

int
wincreat(fd, winp)
int		fd;
struct	windat	*winp;
{ return(0); }

int
winflgs(fd, flagp)
int		fd;
struct	flgdata	*flagp;
{ return(0); }

int
winhead(fd, headp)
int		fd;
struct	headata	*headp;
{ return(0); }

int
winhtst(fd)
int	fd;
{ return(0); }

int
winicon(fd, iconp)
int		fd;
struct	icondat	*iconp;
{ return(0); }

int
winksig(fd, sig)
int	fd;
int	sig;
{ return(0); }

int
winlevel(fd)
int	fd;
{ return(0); }

int
winmpnt(fd, mpp)
int		fd;
struct	mousdat	*mpp;
{ return(0); }

int
winoff(fd)
int	fd;
{ return(0); }

int
winon(fd)
int	fd;
{ return(0); }

int
winrm1ic(fd, id)
int	fd;
int	id;
{ return(0); }

int
winrmic(fd)
int	fd;
{ return(0); }

int
winrpal(fd, palp)
int		fd;
unsigned char	*palp;
{ return(0); }

int
winrstor(fd)
int	fd;
{ return(0); }

int
winstat(fd, winp)
int		fd;
struct	windat	*winp;
{ return(0); }

int
wintest(fd)
int	fd;
{ return(0); }

int
winwpal(fd, palp)
int		fd;
unsigned char	*palp;
{ return(0); }

int
winelog(fd)
int	fd;
{ return(0); }

int
windlog(fd)
int	fd;
{ return(0); }

int
winszrel(fd, wszp)
int		fd;
struct	wszrel	*wszp;
{ return(0); }

int
winfnkey(fd, wfkp)
int		fd;
struct	wfnkey	*wfkp;
{ return(0); }



int
wopen(mfp, winp)
char		*mfp;
struct	windat	*winp;
{ return(0); }



int
fwinalter(fp, waltp)
FILE		*fp;
struct	waltdat	*waltp;
{ return(0); }

int
fwinccmt(fp, cmapp)
FILE		*fp;
struct	colmap	*cmapp;
{ return(0); }

int
fwincfmt(fp, fmapp)
FILE		*fp;
struct	fontmap	*fmapp;
{ return(0); }

int
fwinchbg(fp, bgp)
FILE		*fp;
struct	bgdata	*bgp;
{ return(0); }

int
fwincnt(fp, wcp)
FILE		*fp;
struct	opnstat	*wcp;
{ return(0); }

int
fwincreat(fp, winp)
FILE		*fp;
struct	windat	*winp;
{ return(0); }

int
fwinflgs(fp, flagp)
FILE		*fp;
struct	flgdata	*flagp;
{ return(0); }

int
fwinhead(fp, headp)
FILE		*fp;
struct	headata	*headp;
{ return(0); }

int
fwinhtst(fp)
FILE	*fp;
{ return(0); }

int
fwinicon(fp, iconp)
FILE		*fp;
struct	icondat	*iconp;
{ return(0); }

int
fwinksig(fp, sig)
FILE	*fp;
int	sig;
{ return(0); }

int
fwinlevel(fp)
FILE	*fp;
{ return(0); }

int
fwinmpnt(fp, mpp)
FILE		*fp;
struct	mousdat	*mpp;
{ return(0); }

int
fwinoff(fp)
FILE	*fp;
{ return(0); }

int
fwinon(fp)
FILE	*fp;
{ return(0); }

int
fwinrm1ic(fp, id)
FILE	*fp;
int	id;
{ return(0); }

int
fwinrmic(fp)
FILE	*fp;
{ return(0); }

int
fwinrpal(fp, palp)
FILE		*fp;
unsigned char	*palp;
{ return(0); }

int
fwinrstor(fp)
FILE	*fp;
{ return(0); }

int
fwinstat(fp, winp)
FILE		*fp;
struct	windat	*winp;
{ return(0); }

int
fwintest(fp)
FILE	*fp;
{ return(0); }

int
fwinwpal(fp, palp)
FILE		*fp;
unsigned char	*palp;
{ return(0); }

int
fwinelog(fp)
FILE	*fp;
{ return(0); }

int
fwindlog(fp)
FILE	*fp;
{ return(0); }

int
fwinszrel(fp, wszp)
FILE		*fp;
struct	wszrel	*wszp;
{ return(0); }

int
fwinfnkey(fp, wfkp)
FILE		*fp;
struct	wfnkey	*wfkp;
{ return(0); }

FILE *
fwopen(mfp, type, winp)
char		*mfp;
char		*type;
struct	windat	*winp;
{ return((FILE *)0); }



WINDOW *
wastream(fd, bp, size)
int	fd;
char	*bp;
int	size;
{ return((WINDOW *)0); }

warc(wp, xc, yc, xe, ye)
WINDOW	*wp;
int	xc;
int	yc;
int	xe;
int	ye;
{ return; }

wcbt(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcha(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcht(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcircle(wp, r)
WINDOW	*wp;
int	r;
{ return; }

wclip(wp, x, y, xs, ys)
WINDOW	*wp;
int	x;
int	y;
int	xs;
int	ys;
{ return; }

wclrall(wp)
WINDOW	*wp;
{ return; }

wcnl(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcpl(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcrdmod(wp, op)
WINDOW	*wp;
int	op;
{ return; }

wctc(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wcub(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcud(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcuf(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wcup(wp, row, col)
WINDOW	*wp;
int	row;
int	col;
{ return; }

wcuu(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wdefptn(wp, hmask, vmask, shift, op)
WINDOW		*wp;
unsigned int	hmask;
unsigned int	vmask;
int		shift;
int		op;
{ return; }

wdl(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wdsr(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wech(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

wed(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wel(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wellipse(wp, xr, yr)
WINDOW	*wp;
int	xr;
int	yr;
{ return; }

wempty(wp)
WINDOW	*wp;
{ return; }

wepaint(wp, x, y, edge)
WINDOW	*wp;
int	x;
int	y;
int	edge;
{ return; }

wfcircle(wp, x, y, r)
WINDOW	*wp;
int	x;
int	y;
int	r;
{ return; }

wfgen(wp, fno)
WINDOW	*wp;
int	fno;
{ return; }

wfill(wp, x, y)
WINDOW	*wp;
int	x;
int	y;
{ return; }

wflush(wp)
WINDOW	*wp;
{ return; }

int
wgetc(wp)
WINDOW	*wp;
{ return(0); }

int
wgetchr()
{ return(0); }

wgorg(wp, x, y)
WINDOW	*wp;
int	x;
int	y;
{ return; }

wil(wp, cnt)
WINDOW	*wp;
int	cnt;
{ return; }

witoa(wp, val)
WINDOW	*wp;
int	val;
{ return; }

wline(wp, x, y)
WINDOW	*wp;
int	x;
int	y;
{ return; }

wmove(wp, x, y)
WINDOW	*wp;
int	x;
int	y;
{ return; }

wmrep(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wmvacur(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wmvmous(wp, x, y)
WINDOW	*wp;
int	x;
int	y;
{ return; }

woffhc(wp)
WINDOW	*wp;
{ return; }

wonhc(wp, x, y, xs, ys)
WINDOW	*wp;
int	x;
int	y;
int	xs;
int	ys;
{ return; }

wpaint(wp, x, y)
WINDOW	*wp;
int	x;
int	y;
{ return; }

wpalette(wp, red, grn, blu)
WINDOW	*wp;
int	red;
int	grn;
int	blu;
{ return; }

wpdsr(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wpoint(wp, x, y, op)
WINDOW	*wp;
int	x;
int	y;
int	op;
{ return; }

wprm(wp, mode)
WINDOW	*wp;
int	mode;
{ return; }

wpsm(wp, mode)
WINDOW	*wp;
int	mode;
{ return; }

wputstr(wp, s)
WINDOW	*wp;
char	*s;
{ return; }

int
wrdfsz(wp, xszp, yszp)
WINDOW	*wp;
int	*xszp;
int	*yszp;
{ return(0); }

int
wrd2fsz(wpin, wpout, xszp, yszp)
WINDOW	*wpin;
WINDOW	*wpout;
int	*xszp;
int	*yszp;
{ return(0); }

int
wrdmous(wp, type, xp, yp, buttonp)
WINDOW	*wp;
int	type;
int	*xp;
int	*yp;
int	*buttonp;
{ return(0); }

int
wrd2mous(wpin, wpout, type, xp, yp, buttonp)
WINDOW	*wpin;
WINDOW	*wpout;
int	type;
int	*xp;
int	*yp;
int	*buttonp;
{ return(0); }

int
wrdhca(wp, xp, yp, wdp, htp)
WINDOW	*wp;
int	*xp;
int	*yp;
int	*wdp;
int	*htp;
{ return(0); }

int
wrd2hca(wpin, wpout, xp, yp, wdp, htp)
WINDOW	*wpin;
WINDOW	*wpout;
int	*xp;
int	*yp;
int	*wdp;
int	*htp;
{ return(0); }

wrm(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wsbgrc(wp, bcol, fcol)
WINDOW	*wp;
int	bcol;
int	fcol;
{ return; }

wscbgfg(wp, bcol, fcol)
WINDOW	*wp;
int	bcol;
int	fcol;
{ return; }

wsgopm(wp, opm)
WINDOW	*wp;
int	opm;
{ return; }

wsgr(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wsm(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

wssbgfg(wp, bcol, fcol)
WINDOW	*wp;
int	bcol;
int	fcol;
{ return; }

wstbm(wp, top, bottom)
WINDOW	*wp;
int	top;
int	bottom;
{ return; }

wstcur(wp, x, y, selector)
WINDOW	*wp;
int	x;
int	y;
int	selector;
{ return; }

wsterm(wp)
WINDOW	*wp;
{ return; }

wtbc(wp, selector)
WINDOW	*wp;
int	selector;
{ return; }

int
wungetc(c, wp)
int	c;
WINDOW	*wp;
{ return(0); }

wvpa(wp, row)
WINDOW	*wp;
int	row;
{ return; }

int
wwinalter(wp, waltp)
WINDOW		*wp;
struct	waltdat	*waltp;
{ return(0); }

int
wwinccmt(wp, cmapp)
WINDOW		*wp;
struct	colmap	*cmapp;
{ return(0); }

int
wwincfmt(wp, fmapp)
WINDOW		*wp;
struct	fontmap	*fmapp;
{ return(0); }

int
wwinchbg(wp, bgp)
WINDOW		*wp;
struct	bgdata	*bgp;
{ return(0); }

int
wwincnt(wp, wcp)
WINDOW		*wp;
struct	opnstat	*wcp;
{ return(0); }

int
wwincreat(wp, winp)
WINDOW		*wp;
struct	windat	*winp;
{ return(0); }

int
wwinflgs(wp, flagp)
WINDOW		*wp;
struct	flgdata	*flagp;
{ return(0); }

int
wwinhead(wp, headp)
WINDOW		*wp;
struct	headata	*headp;
{ return(0); }

int
wwinhtst(wp)
WINDOW	*wp;
{ return(0); }

int
wwinicon(wp, iconp)
WINDOW		*wp;
struct	icondat	*iconp;
{ return(0); }

int
wwinksig(wp, sig)
WINDOW	*wp;
int	sig;
{ return(0); }

int
wwinlevel(wp)
WINDOW	*wp;
{ return(0); }

int
wwinmpnt(wp, mpp)
WINDOW		*wp;
struct	mousdat	*mpp;
{ return(0); }

int
wwinoff(wp)
WINDOW	*wp;
{ return(0); }

int
wwinon(wp)
WINDOW	*wp;
{ return(0); }

int
wwinrm1ic(wp, id)
WINDOW	*wp;
int	id;
{ return(0); }

int
wwinrmic(wp)
WINDOW	*wp;
{ return(0); }

int
wwinrpal(wp, palp)
WINDOW		*wp;
unsigned char	*palp;
{ return(0); }

int
wwinrstor(wp)
WINDOW	*wp;
{ return(0); }

int
wwinstat(wp, winp)
WINDOW		*wp;
struct	windat	*winp;
{ return(0); }

int
wwintest(wp)
WINDOW	*wp;
{ return(0); }

int
wwinwpal(wp, palp)
WINDOW		*wp;
unsigned char	*palp;
{ return(0); }

int
wwinelog(wp)
WINDOW	*wp;
{ return(0); }

int
wwindlog(wp)
WINDOW	*wp;
{ return(0); }

int
wwinszrel(wp, wszp)
WINDOW		*wp;
struct	wszrel	*wszp;
{ return(0); }

int
wwinfnkey(wp, wfkp)
WINDOW		*wp;
struct	wfnkey	*wfkp;
{ return(0); }

WINDOW *
wwopen(mfp, winp, bp, size)
char		*mfp;
struct	windat	*winp;
char		*bp;
int		size;
{ return((WINDOW *)0); }



char *
sarc(s, xc, yc, xe, ye, pno, col)
char	*s;
int	xc;
int	yc;
int	xe;
int	ye;
int	pno;
int	col;
{ return((char *)0); }

char *
scbt(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scha(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scht(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scircle(s, r, pno, col)
char	*s;
int	r;
int	pno;
int	col;
{ return((char *)0); }

char *
sclip(s, x, y, xs, ys)
char	*s;
int	x;
int	y;
int	xs;
int	ys;
{ return((char *)0); }

char *
sclrall(s)
char	*s;
{ return((char *)0); }

char *
scnl(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scpl(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scrdmod(s, op, pno, cno)
char	*s;
int	op;
int	pno;
int	cno;
{ return((char *)0); }

char *
sctc(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
scub(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scud(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scuf(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
scup(s, row, col)
char	*s;
int	row;
int	col;
{ return((char *)0); }

char *
scuu(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
sdefptn(s, pno, hmask, vmask, shift, op)
char		*s;
int		pno;
unsigned int	hmask;
unsigned int	vmask;
int		shift;
int		op;
{ return((char *)0); }

char *
sdl(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
sdsr(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
sech(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
sed(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
sel(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
sellipse(s, xr, yr, pno, col)
char	*s;
int	xr;
int	yr;
int	pno;
int	col;
{ return((char *)0); }

char *
sepaint(s, x, y, pno, col, edge)
char	*s;
int	x;
int	y;
int	pno;
int	col;
int	edge;
{ return((char *)0); }

char *
sfcircle(s, x, y, r, pno, col)
char	*s;
int	x;
int	y;
int	r;
int	pno;
int	col;
{ return((char *)0); }

char *
sfgen(s, fno)
char	*s;
int	fno;
{ return((char *)0); }

char *
sfill(s, x, y, pno, col)
char	*s;
int	x;
int	y;
int	pno;
int	col;
{ return((char *)0); }

char *
sgorg(s, x, y)
char	*s;
int	x;
int	y;
{ return((char *)0); }

char *
sil(s, cnt)
char	*s;
int	cnt;
{ return((char *)0); }

char *
sitoa(s, val)
char	*s;
int	val;
{ return((char *)0); }

char *
sline(s, x, y, pno, col)
char	*s;
int	x;
int	y;
int	pno;
int	col;
{ return((char *)0); }

char *
smove(s, x, y)
char	*s;
int	x;
int	y;
{ return((char *)0); }

char *
smrep(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
smvacur(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
smvmous(s, x, y)
char	*s;
int	x;
int	y;
{ return((char *)0); }

char *
soffhc(s)
char	*s;
{ return((char *)0); }

char *
sonhc(s, x, y, xs, ys)
char	*s;
int	x;
int	y;
int	xs;
int	ys;
{ return((char *)0); }

char *
spaint(s, x, y, col)
char	*s;
int	x;
int	y;
int	col;
{ return((char *)0); }

char *
spalette(s, col, red, grn, blu)
char	*s;
int	col;
int	red;
int	grn;
int	blu;
{ return((char *)0); }

char *
spdsr(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
spoint(s, x, y, op, col)
char	*s;
int	x;
int	y;
int	op;
int	col;
{ return((char *)0); }

char *
sprm(s, mode)
char	*s;
int	mode;
{ return((char *)0); }

char *
spsm(s, mode)
char	*s;
int	mode;
{ return((char *)0); }

char *
srm(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
ssbgrc(s, bcol, fcol)
char	*s;
int	bcol;
int	fcol;
{ return((char *)0); }

char *
sscbgfg(s, bcol, fcol)
char	*s;
int	bcol;
int	fcol;
{ return((char *)0); }

char *
ssgopm(s, opm)
char	*s;
int	opm;
{ return((char *)0); }

char *
ssgr(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
ssm(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
sssbgfg(s, bcol, fcol)
char	*s;
int	bcol;
int	fcol;
{ return((char *)0); }

char *
sstbm(s, top, bottom)
char	*s;
int	top;
int	bottom;
{ return((char *)0); }

char *
sstcur(s, x, y, selector)
char	*s;
int	x;
int	y;
int	selector;
{ return((char *)0); }

char *
ssterm(s)
char	*s;
{ return((char *)0); }

char *
stbc(s, selector)
char	*s;
int	selector;
{ return((char *)0); }

char *
svpa(s, row)
char	*s;
int	row;
{ return((char *)0); }
