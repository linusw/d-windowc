/* datacolor.c */

/*
 * Functions in this file:
 *	init()
 *	free_all()
 *	get_2()
 *	x_magnify()
 *	y_magnify()
 *	x_antimagnify()
 *	y_antimagnify()
 *	direction()
 *	fix_step()
 *	set_stp()
 *	get_sclfont()
 *	dc_loadfn()
 *	set_gen()
 *	gennew()
 *	gendef_char()
 *	gendef_symbol()
 *	exec()
 *	mode_set()
 *	set_curs()
 *	position()
 *	push()
 *	pop()
 *	print_symbol()
 *	symwrit()
 *	rel_count()
 *	dc_mvchcur()
 *	dc_getchcur()
 *	print_char()
 *	dc_flash()
 *	do_arc()
 *	dc_getpix()
 *	dc_line()
 *	dc_dashline()
 *	next_dash()
 *	circ()
 *	get_dist()
 *	dsqrt()
 *	dc_alarm()
 *	dc2_print()
 *	dc2pipesig()
 *	dc2dump()
 *	command()
 *	process()
 *	more_mr_dos()
 *	dc2_out()
 *	dc2itrm()
 *	dc2creat()
 *	dc2crfail()
 *	dc2close()
 *	dc2kybrd()
 *	cursor_cmd()
 *	move_lin()
 *	dc_backspace()
 *	dc_cancel()
 *	set_keyb()
 *	putbuffer()
 *	output()
 *	dc_trendcmd()
 *	dc_findcurve()
 *	dc_curvdef()
 *	dc_curvdat()
 *	dc_drawcurve()
 *	dc_update()
 *	dc_remove()
 *	dc_shiftcurve()
 *	dc_deflin()
 *	dc_lin()
 *	dc_report()
 *	dc_unlin()
 *	dc_lin2()
 *	dc_plot()
 *	getcurvdot()
 *	dc_dolin()
 */

/*#define LOG*/	/* Set to get debug prints in /tmp/dc2XXXXXX */ 
#ifdef LOG
static char logbuf[256];
static int logfd;
#endif

#include	<mmr.h>
#include	"../h/terminal.h"
#include	<signal.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<sys/types.h>
#include	<sys/termio.h>
#include	<sys/errno.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	<math.h>
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"
#include	"../h/dc2defs.h"

/*
 * Define the KBDMOD constant if the incompatible modification (the DC2
 * emulation behaves different than a true DC terminal) suggested by
 * Modo-Chemitics shall be used.
 */
#define		KBDMOD		/* as empty */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

#define SYMSIZE	30

extern col_t	ts_mapcol();
extern byte	*ts_fnkey();
extern int	ts_mvmous();
extern 		ts_paltab();
extern 		getrgb();
extern int	ts_flash();
extern 		ts_putchrs();
extern int	ts_gfont();

/*eject*/
#ifdef LOG
/*
*	Dump a message on the format:
*	<type>,<len>,<data>
*	where:
*	- type 		one character code.
*	- len		len of data in binary format.
*	- data		any data.'
*/
static
logdump(c, buf)
char *c, *buf;
{
	static int len;
	
	write(logfd, c, 1);	/* type field */
	len = strlen(buf);
	write(logfd, &len, sizeof(len));
	write(logfd, buf, len);
}
#endif


/*eject*/
/*
** Init parameters
*/
static
init(tsp)
Register struct	wtermin	*tsp;
{
	Register	int	    i;
	Register	byte	    *s;
	Register struct char_symbol *chp;
#ifndef SCA
	chp = &tsp->t_t.t_dc.Genr[1];
	for (i = 1; i < 15; i++) {
		chp->dc_maxcnt  = 0;
		chp->dc_sgn = -1;
		chp++;
	}
#endif
	s = &tsp->t_t.t_dc.HrdCp[0];
	for (i = 0; i < 16; i++) {
		*s++ = i;	/* Init HardCopy map color table */
	}
	*s++ = 3;		/* Init HardCopy DefRibb table */
	*s++ = 1;
	*s++ = 2;
	*s++ = 0;

	*s++ = 0;		/* Init Left Margin */
	
	tsp->t_t.t_dc.flag &= DC_MAGN;	/* Reset all flags except magnify */
	/*
	** Use font ZERO
	*/
#ifndef SCA
	tsp->t_t.t_dc.flag |= DC_FONT0;
#endif /* not SCA */
	chp = &tsp->t_t.t_dc.Genr[0];
	tsp->t_t.t_dc.sgn = chp->dc_sgn;
	tsp->t_t.t_dc.Dsp.dc_xstp = chp->dc_xstp;
	tsp->t_t.t_dc.Dsp.dc_ystp = chp->dc_ystp;
	tsp->t_t.t_dc.Dsp.dc_gen = 0;
	tsp->t_t.t_dc.Dsp.dc_dir = 0;
	tsp->t_t.t_dc.Dsp.dc_cur.p_x = 0;
	tsp->t_t.t_dc.Dsp.dc_cur.p_y = tsp->t_virt.s_y - 1;
	tsp->t_t.t_dc.Dsp.dc_xscl = 1;
	tsp->t_t.t_dc.Dsp.dc_yscl = 1;
	tsp->t_t.t_dc.Term = 255;		/* Imposible term mode */
	tsp->t_t.t_dc.curstp = 1;		/* Default Haircross cursor step */
	tsp->t_t.t_dc.Dsp.dc_bgcol = tsp->t_bcol;
	tsp->t_t.t_dc.Dsp.dc_fgcol = tsp->t_fcol;
	tsp->t_t.t_dc.nrpush = 0;		/* # push's done */
	tsp->t_t.t_dc.nrdos = 0;		/* wrk area # byte's */
	return;
}

/*eject*/
static
free_all(tsp)
Register struct	wtermin	*tsp;
{
	Register int		    i;
	Register struct	char_symbol *chp;

	/*
	 * Free character generators 1 - 3
	 */
#ifndef SCA	 
	chp = &tsp->t_t.t_dc.Genr[1];
	for (i = 1; i < 4;i++) {
		if (chp->dc_sgn >= 0) {
 			v_freesgen(chp->dc_sgn);
			chp->dc_sgn = -1;
			chp++;
		}
	}
#endif	
	m_free(MR_TREND, tsp->t_wn);	/* free Trend Curve */
#ifndef SCA	
	m_free(MR_DC2, tsp->t_wn);	/* free all symbol gen. strings, */
#endif	
					/* figdef strings, push - pop area */
#ifdef SCA
	m_free(MR_PROTF, tsp->t_wn);	/* free area for protected field */
#endif
	return;
}

/*eject*/
/*
 * Get an integer (12 bits) value in datacolor format:
 * ----------
 * ! byte 1 !   loworder 6 bits with a displacement of 040.
 * ----------
 * ! byte 2 !   highorder 6 bits with a displacement of 040.
 * ----------
 */
static int
get_2(str)
Register byte	*str;
{
	return((*str - 040) | ((*(str + 1) - 040) <<6));
}


/*
* magnify coordinate values.
*/
static int
x_magnify(tsp, x)
Register struct	wtermin	*tsp;
Register	int	x;
{
#ifndef SCA
	if (tsp->t_t.t_dc.flag & DC_MAGN) {
		return((2 * x * tsp->t_virt.s_x + tsp->t_t.t_dc.mag_x) /
			 (2 * tsp->t_t.t_dc.mag_x));
	}
#endif
	return(x);
}



static int
y_magnify(tsp, y)
Register struct	wtermin	*tsp;
Register	int	y;
{
#ifdef SCA
int retval;

	if (tsp->t_t.t_dc.flag & DC_MAGN) {
		return y / 2;
/*		retval = (2 * y * (tsp->t_virt.s_y) + tsp->t_t.t_dc.mag_y) /
			 (2 * tsp->t_t.t_dc.mag_y);
			 if(retval > 255){
			 	return(255);
			 }
			 else{
			 	return(retval);
			 }
*/
	}
#else	
	if (tsp->t_t.t_dc.flag & DC_MAGN) {
		return((2 * y * tsp->t_virt.s_y + tsp->t_t.t_dc.mag_y) /
			 (2 * tsp->t_t.t_dc.mag_y));
	}
#endif	
	return(y);
}



static int
x_antimagnify(tsp, x)
Register struct wtermin	*tsp;
Register	int	x;
{
#ifndef SCA
	if (tsp->t_t.t_dc.flag & DC_MAGN) {
		return((2 * x * tsp->t_t.t_dc.mag_x + tsp->t_virt.s_x) /
			 (2 * tsp->t_virt.s_x));
	}
#endif
	return(x);
}



static int
y_antimagnify(tsp, y)
Register struct wtermin	*tsp;
Register	int	y;
{
	if (tsp->t_t.t_dc.flag & DC_MAGN) {
#ifdef SCA
		return y * 2;
#else
		return((2 * y * tsp->t_t.t_dc.mag_y + tsp->t_virt.s_y) /
			 (2 * tsp->t_virt.s_y));
#endif
	}
	return(y);
}

/*eject*/
static
direction(tsp, dir)
Register struct wtermin	*tsp;
byte			dir;
{
	/*
	 * changes rotation and direction
	 */

	switch (dir & 0x03) {			/* Catch rotation from bit 0 and bit 1 */
	case 0:
		v_srot(0);
		break;
	case 1:
		v_srot(270);
		break;
	case 2:
		v_srot(180);
		break;
	case 3:
		v_srot(90);
		break;
	}
	return;
}


/*eject*/
/*
**  Load & set character step
*/
static
fix_step(tsp, gen)
Register struct	wtermin	*tsp;
Register	int	gen;
{
	Register struct	char_symbol *chp;

	if (gen >= 0 && gen <= 19) {
		chp = &tsp->t_t.t_dc.Genr[gen];
		if (chp->dc_sgn >= 0) {
			tsp->t_t.t_dc.Dsp.dc_xstp = chp->dc_xstp;
			tsp->t_t.t_dc.Dsp.dc_ystp = chp->dc_ystp;
			if (gen < 16) {
				set_stp(tsp, tsp->t_t.t_dc.Dsp.dc_dir, chp->dc_xstp, chp->dc_ystp);
			}
		}
	}
	return;
}


/*eject*/
/*
 * Sets current stp values acording to current direction and rotation.
 */
static
set_stp(tsp, dir, x, y)
Register struct wtermin	*tsp;
Register 	int	dir;		/* Direction 0 - 3 */
Register 	int	x;		/* New x step */
Register 	int	y;		/* New y step */
{
	Register int	xstp;
	Register int	ystp;

	switch (dir & 0x0f) {
	case 0:
		xstp = x;
		ystp = 0;
		break;
	case 1:
		xstp = 0;
		ystp = -x;
		break;
	case 2:
		xstp = -x;
		ystp = 0;
		break;
	case 3:
		xstp = 0;
		ystp = x;
		break;
	case 4:
		xstp = 0;
		ystp = -y;
		break;
	case 5:
		xstp = -y;
		ystp = 0;
		break;
	case 6:
		xstp = 0;
		ystp = y;
		break;
	case 7:
		xstp = y;
		ystp = 0;
		break;
	case 8:
		xstp = -x;
		ystp = 0;
		break;
	case 9:
		xstp = 0;
		ystp = x;
		break;
	case 10:
		xstp = x;
		ystp = 0;
		break;
	case 11:
		xstp = 0;
		ystp = x;
		break;
	case 12:
		xstp = 0;
		ystp = y;
		break;
	case 13:
		xstp = y;
		ystp = 0;
		break;
	case 14:
		xstp = 0;
		ystp = -y;
		break;
	case 15:
		xstp = -y;
		ystp = 0;
		break;
	default:
		xstp = x;
		ystp = 0;
		break;
	}
#if 0 /*SCA*/
{
	char tmpbuf[160];
	
	sprintf(tmpbuf, "echo sgincr x %d y %d >/dev/console", xstp, ystp);
	system(tmpbuf);
}	
#endif
	v_sgincr(xstp, ystp);
	return;
}

/*eject*/
/*
** Get scaled font
** Valid for generator 0
*/
#ifdef SCA
static char font0tab [3][3] = {
	{ 0, 0, 0 },
	{ 0, 0, 0 },
	{ 0, 12, 0 }
};
static char font1tab [11][11] = {
	{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  7,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  4,  8,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  5,  9,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  6, 10,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
	{  1,  1,  1,  1,  1, 11,  1,  1,  1,  1,  1 }
};
#endif	
	
static int
get_sclfont(tsp, xscl, yscl, font)
Register struct wtermin		*tsp;
Register int	xscl, yscl, font;
{
#ifdef SCA
    switch(font){
      case 1:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 11:
	if(xscl <= 10 || yscl <= 10){
		return font1tab[xscl][yscl];
	}
	else{
		return 1;
	}
	break;
      case 0:
      case 12:
	if(xscl <= 2 || yscl <= 10){
		return font0tab[xscl][yscl];
	}
	else{
		return 0;
	}
	break;
      default:
        return font;
    }
	
#else
Register int	x_diff, y_diff, tmp_x, tmp_y, i, gen;
Register struct char_symbol	*chp;

	chp = &tsp->t_t.t_dc.Genr[0];
	xscl *= chp->dc_xstp;
	yscl *= chp->dc_ystp;
	x_diff = abs(xscl - chp->dc_xstp);
	y_diff = abs(yscl - chp->dc_ystp);
	gen = 0;
	chp += 4;	/* Start with gen 4 */
	for (i = 4; i < 16; i++) {
		if (chp->dc_sgn < 0) {
			break;
		}
		tmp_x = abs(xscl - chp->dc_xstp);
		tmp_y = abs(yscl - chp->dc_ystp);
		if ((tmp_x < x_diff) || (tmp_y < y_diff)) {
			x_diff = tmp_x;
			y_diff = tmp_y;
			gen = i;
		}
		chp++;
	}
	return(gen);
#endif
}


/*eject*/
/*
** Load font number 4 - 15, used as scaled fonts to font zero
*/
static
dc_loadfn(tsp)
Register struct wtermin	*tsp;
{
Register int	i;
Register struct char_symbol	*chp;
Register struct ichrgen		*cgenp;

	chp = &tsp->t_t.t_dc.Genr[1];

	for (i = 1; i < 13; i++) {
		if ((ts_gfont(tsp, i) != 0) || /* Bug was <0 900227 */
		    (cgenp = (struct ichrgen *)m_find(MR_FONT, i)) == NULL) {
		    	chp->dc_sgn = -1;
			chp++;
			continue;
		}
		chp->dc_sgn = cgenp->ic_cgn;
		chp->dc_xstp = tsp->t_font.f_bsiz.s_x;
		chp->dc_ystp = tsp->t_font.f_bsiz.s_y;
		chp->dc_maxcnt = tsp->t_font.f_maxc;
		chp++;
	}
	tsp->t_t.t_dc.flag |= DC_SFNLD;	/* Set font loaded flag */
	return;
}


/*eject*/
/*
**  changes current symbol generator to gen,
**  keep current rotation
*/
static
set_gen(tsp, gen)
Register struct wtermin		*tsp;
Register int			gen;
{
Register int	tmp;

	if (gen >= 0 && gen <= 15) {
		tsp->t_t.t_dc.flag &= ~DC_SYMBGEN;
		/*
		** Make tmp point to WDI font
		*/
		if ((tmp = tsp->t_t.t_dc.Genr[gen].dc_sgn) != tsp->t_t.t_dc.sgn) {
			if (v_sgchange(tmp) == DRW_OK) {
				tsp->t_t.t_dc.sgn = tmp;
#ifdef SCA
				tsp->t_t.t_dc.dc_adj = tsp->t_t.t_dc.Genr[gen].dc_ystp - 1;
#else
				tsp->t_t.t_dc.dc_adj = tsp->t_t.t_dc.Genr[gen].dc_ystp;
#endif
			}
		}
	}
	else if (gen < 20) {
		tsp->t_t.t_dc.flag |= DC_SYMBGEN;
	}
	return;
}

/*eject*/
/*
** Generate a new generator
*/
static
gennew(tsp, s)
Register struct wtermin		*tsp;
Register byte			*s;
{
Register struct char_symbol *p;
symbghd		 sghp;
Register int	width, height;
Register int	gen;

	gen = *s++ - 040;
	if ((gen >= 0 && gen < 4) || (gen >15 && gen < 20)) {
		p = &tsp->t_t.t_dc.Genr[gen];
		p->dc_maxcnt = *s++;
		width	     = *s++ - 040;
		height	     = *s++ - 040;
		p->dc_xstp   = *s++ - 040;
		p->dc_ystp   = *s   - 040;
		if ( gen < 4 ) {
			sghp.sh_fbs.s_x = width;
			sghp.sh_fbs.s_y = height;
			sghp.sh_min     = 040;
			sghp.sh_max     = p->dc_maxcnt;
			v_edraw();
			p->dc_sgn       = v_defsgen(&sghp);
			v_pdraw(tsp->t_wn);
		}
	}
	return;
}


/*eject*/
/*
**  Define character generator
*/
static int
gendef_char(tsp, str, len)
Register struct wtermin		*tsp;
Register byte			*str;
Register int			len;
{
	Register int	x;
	int		i, c, g;
	Register word	*s;
	word		bitmap[SYMSIZE];
/*
** str contains atleast {GENDEF, gen, code, count}
*/
	g  = *(str + 1) - 040;		/* generator */
	c  = *(str + 2);		/* code */
	x  = *(str + 3) - 040;		/* count : */
	i = 2 * x + 4;			/* # char's that should be processed */
	if (len < i) {
		return(0);
	}
	s  = bitmap + x - 1;		/* turn string out side in */
	str += 4;
	for ( ; x > 0 ; x--) {
		*s    = ((*str++ & 0x0f) <<4);
		*s-- += (*str++ & 0x0f);
	}
	v_edraw();
	v_defsymb(tsp->t_t.t_dc.Genr[g].dc_sgn, c, c, bitmap);
	v_pdraw(tsp->t_wn);
	return(i);
}


/*eject*/
/*
** Define symbol generator
*/
static int
gendef_symbol(tsp, str, len)
struct wtermin	*tsp;
Register byte	*str;
Register int	len;
{
	Register byte	*s;
	Register int	x;
	Register int	c, g, i;

#ifdef SCA
	g  = *(str + 1) - 040 + 1;	/* generator TMP fix !!! */
#else	
	g  = *(str + 1) - 040;		/* generator */
#endif
	c  = *(str + 2) - 040;		/* code */
	x  = *(str + 3) - 040;		/* count : */
	i = 2 * x + 4;			/* # byte's that should be processed */
	if (len < i) {
		return(0);
	}
	if ((s = (byte *)m_alloc((long)(x + 2), MR_DC2, tsp->t_wn)) != NULL) {
		*s++ = c;			/* insert header, 2 bytes */
		*s++ = g;
		str += 4;
		for (; x > 0 ; x--) {			/* copy data */
			*s   = ((*str++ & 0x0f) <<4);
			*s++ |= (*str++ & 0x0f);
		}
	}
	return(i);
}


/*eject*/
static int
exec(tsp, str, len)
Register struct wtermin		*tsp;
Register byte			*str;
int				len;
{
	Register int	i, patt;
	Register int	tmp;
	Register byte	*bp, *bpbak;
	short		x, y;
/*
** str contains atleast {EXEC, count}
** Returns # byte's "processed".
*/
	if ((i = *(str + 1) - 040) < 0) {		/* count */
		return(1);
	}
	if (len < (i * 2 + 2)) {
		return(0);
	}
	len = i * 2 + 2;		/* Remember n:o char processed */

	if (!(tsp->t_t.t_dc.flag & DC_SYMBGEN)) {	/* Character string */
		y = tsp->t_t.t_dc.Dsp.dc_cur.p_y;
		for ( ; i > 0; i--) {
			str +=2;
			x = tsp->t_t.t_dc.Dsp.dc_cur.p_x;
			patt = (*str <<4) + (*(str+1) & 0x0f);
			for (tmp = 0x080; tmp > 0; tmp >>=1) {
				if (patt & tmp) {
					v_dot(x, y);
				}
				x++;
			}
			y--;
		}
	}
	else {		/* Symbol string */
		if ((bp = (byte *)m_alloc((long)(i + 2), MR_DC2, tsp->t_wn)) != NULL) {
			bpbak = bp;
			*bp++ = 0;		/* Header 2 bytes */
			*bp++ = 15;
			for (; i > 0; i--) {
				*bp = ((*str++ & 017) <<4);
				*bp |= (*str++ & 017);
				bp++;
			}
			x = x_antimagnify(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x);
			y = y_antimagnify(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_y);
			tmp = tsp->t_t.t_dc.Dsp.dc_gen;
			tsp->t_t.t_dc.Dsp.dc_gen = 15;
			print_symbol(tsp, 0, &x, &y, &tsp->t_t.t_dc.Dsp, NO);
			tsp->t_t.t_dc.Dsp.dc_gen = tmp;
			m_free1((char *)bpbak);
		}
	}
	return(len);
}


/*eject*/
/*
** Set Mode parameters
*/
static
mode_set(tsp, mode)
Register struct	wtermin		*tsp;
byte				mode;
{
	switch (mode) {
	case X640:
		break;
	case X320:
		break;
	case Y512:
		tsp->t_t.t_dc.flag &= ~DC_MY256;
		break;
	case Y256:
		/* This mode will include some "old datacolor" bugs */
		tsp->t_t.t_dc.flag |= DC_MY256;
		break;
	case INTERLACE:
		break;
	case NO_INTERLACE:
		break;
	case DOTTING:
		break;
	case NO_DOTTING:
		break;
	case AUTONEWL:
		break;
	case NO_AUTONEWL:
		break;
	case TRANSP:
#if SCA
		tsp->t_t.t_dc.flag |= DC_TRANSP;
#endif
		break;
	case NO_TRANSP:
#if SCA
		tsp->t_t.t_dc.flag &= ~DC_TRANSP;
#endif
		break;
	case CR:
		tsp->t_t.t_dc.flag |= DC_MCR;
		break;
	case NOCR:
		tsp->t_t.t_dc.flag &= ~DC_MCR;
		break;
	case SPEC:
		tsp->t_t.t_dc.flag |= DC_MSPEC;
		break;
	case NOSPEC:
		tsp->t_t.t_dc.flag &= ~DC_MSPEC;
		break;
	default:
		break;
	}
	return;
}


/*eject*/
/*
** Set Cursor parameters
*/
static int
set_curs(tsp, str, len)
Register struct wtermin		*tsp;
Register byte			*str;
int				len;
{
	int	x, y;		/* temp variables */
	byte	tmp[9];

	switch (*(str+1) - 040) {
	case CUROFF:
		tsp->t_t.t_dc.flag &= ~DC_CURON;
		tsp->t_t.t_dc.flag &= ~DC_CURLOCK;
		if (tsp->t_t.t_dc.flag & DC_HAIRCROSS) {
			tsp->t_t.t_dc.flag &= ~DC_HAIRCROSS;
			v_hcross(0, 0, 0, 0);
		}
		return(2);
	case CURON:
		tsp->t_t.t_dc.flag |= DC_CURON;
		tsp->t_t.t_dc.flag &= ~DC_CURLOCK;
		return(2);
	case CURTRACK:
		tsp->t_t.t_dc.flag &= ~DC_CURLOCK;
		return(2);
	case CURLINE:
		tsp->t_t.t_dc.flag &= ~DC_CURLOCK;
		return(2);
	case CURHCROS:
		tsp->t_t.t_dc.flag |= DC_HAIRCROSS;
		v_hcross(0, 0, tsp->t_virt.s_x, tsp->t_virt.s_y);
		return(2);
	case CURNOHC:
		tsp->t_t.t_dc.flag &= ~DC_HAIRCROSS;
		v_hcross(0, 0, 0, 0);
		return(2);
	case CURHYST:
		if (len < 3) {
			return(0);
		}
		return(3);
	case CURLOCK:
		tsp->t_t.t_dc.curcol = tsp->t_t.t_dc.Dsp.dc_fgcol;
		tsp->t_t.t_dc.flag |= DC_CURLOCK;
		return(2);
	case CURREAD:
		v_gmouse(&x, &y);
		x = x_antimagnify(tsp, x);
		y = y_antimagnify(tsp, y);
		tmp[0] = (CURREAD + 040) | 0x80;
		tmp[1] = (G_mstat.ms_but & (MS_LPRESS | MS_MPRESS)) + 040;
		tmp[2] = (x & 0x3f) + 040;
		tmp[3] = ((x >>6) & 0x3f) + 040;
		tmp[4] = (y & 0x3f) + 040;
		tmp[5] = ((y >>6) & 0x3f) + 040;
		x = 6;		/* use x as number elements */
		if (tsp->t_t.t_dc.flag & DC_MSPEC) {
			tmp[6] = 040;
			tmp[7] = 0100;
			tmp[8] = 015;
			x = 9;
		}
		else if (tsp->t_t.t_dc.flag & DC_MCR) {
			tmp[6] = 015;
			x = 7;
		}
		v_edraw();
		ts_putchrs(tsp, &tmp[0], x);
		v_pdraw(tsp->t_wn);
		return(2);
	case CURPOSIT:
		if (len < 6) {
			return(0);
		}
		ts_mvmous(tsp, x_magnify(tsp, get_2(str+2)), y_magnify(tsp, get_2(str+4)));
		return(6);
	case CURCOPY:
		v_gmouse(&x, &y);
		tsp->t_t.t_dc.Dsp.dc_cur.p_x = x;
		tsp->t_t.t_dc.Dsp.dc_cur.p_y = y;
		return(2);
	case CURSET:
		ts_mvmous(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y);
		return(2);
	case CURSCALE:
		if (len < 10) {
			return(0);
		}
		return(10);
	case CURSTEP:
		if (len < 3) {
			return(0);
		}
		if ((tsp->t_t.t_dc.curstp = *(str+2) - 040) <= 0) {
			tsp->t_t.t_dc.curstp = 1;
		}
		return(3);
	default:
		break;
	}
	return(1);			/* Error */
}


/*eject*/
/*
** Position control cmds
*/
static
position(tsp, cmd)
Register struct wtermin		*tsp;
byte				cmd;
{
	switch (cmd) {
	case 010:
		tsp->t_t.t_dc.Dsp.dc_cur.p_x -= tsp->t_t.t_dc.Dsp.dc_xstp;
		break;
	case 012:
	case 022:
		tsp->t_t.t_dc.Dsp.dc_cur.p_y -= tsp->t_t.t_dc.Dsp.dc_ystp;
		break;
	case 014:
		tsp->t_t.t_dc.Dsp.dc_cur.p_x = 0;
		tsp->t_t.t_dc.Dsp.dc_cur.p_y = tsp->t_virt.s_y;
		break;
	case 015:
		tsp->t_t.t_dc.Dsp.dc_cur.p_x = 0;
		break;
	case 016:
		tsp->t_t.t_dc.Dsp.dc_cur.p_x = 0;
		tsp->t_t.t_dc.Dsp.dc_cur.p_y = tsp->t_virt.s_y;
		break;
	case 017:
		tsp->t_t.t_dc.Dsp.dc_cur.p_x += tsp->t_t.t_dc.Dsp.dc_xstp;
		break;
	case 024:
		tsp->t_t.t_dc.Dsp.dc_cur.p_y += tsp->t_t.t_dc.Dsp.dc_ystp;
		break;
	default:
		break;
	}
	return;
}


/*eject*/
/*
** Push parameters
*/
static
push(tsp)
Register struct wtermin		*tsp;
{
	Register int	x;
	Register byte	*s, *p;

	if ((p = (byte *)m_alloc((long)(sizeof(struct control) + 4), MR_DC2, tsp->t_wn)) == NULL) {
		return;
	}
	(tsp->t_t.t_dc.nrpush)++;
	*p++ = tsp->t_t.t_dc.nrpush;	/* Insert header */
	*p++ = 0;
	s = (byte *) &(tsp->t_t.t_dc.Dsp);
	for (x = sizeof(struct control); x > 0; x--) {
		*p++ = *s++;
	}
	/*
	** Save some flags
	*/
	x = tsp->t_t.t_dc.flag & (DC_MSPEC | DC_MCR | DC_SCALE | DC_FONT0 | DC_SYMBGEN);
	*p++ = x & 0x0ff;
	*p = (x >>8) & 0x0ff;
	return;
}


/*eject*/
/*
** Pop parameters
*/
static
pop(tsp)
Register struct wtermin	*tsp;
{
	Register int	x;
	Register byte	*s, *p, *pnt;

	if (tsp->t_t.t_dc.nrpush == 0 || (p = (byte *)m_find(MR_DC2, tsp->t_wn)) == NULL) {
		return;
	}

	while (*p != tsp->t_t.t_dc.nrpush || *(p+1) != 0) {
		if ((p = (byte *)m_fnext((char *)p)) == NULL) {
			return;
		}
	}
	(tsp->t_t.t_dc.nrpush)--;
	pnt = p;
	p += 2;
	s = (byte *)&tsp->t_t.t_dc.Dsp;
	for (x = sizeof(struct control); x > 0; x--) {
		*s++ = *p++;
	}
	/*
	** Restore saved flags
	*/
	tsp->t_t.t_dc.flag &= ~(DC_MSPEC | DC_MCR | DC_SCALE | DC_FONT0 | DC_SYMBGEN);
	tsp->t_t.t_dc.flag |= (*p & 0x0ff) + ((*(p+1) <<8) & 0x0ff00);

	m_free1((char *)pnt);
	if (tsp->t_t.t_dc.Dsp.dc_gen < 15) {
		x = tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Dsp.dc_gen].dc_sgn;
		tsp->t_t.t_dc.sgn = x;
#ifdef SCA
		tsp->t_t.t_dc.dc_adj = tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Dsp.dc_gen].dc_ystp - 1;
#else
		tsp->t_t.t_dc.dc_adj = tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Dsp.dc_gen].dc_ystp;
#endif
		v_sgchange(x);
	}
	x = G_wtowt[tsp->t_wn];
	if (tsp->t_t.t_dc.flag & DC_KBREADY) {
		v_symcol(ts_mapcol(x, tsp->t_t.t_dc.Kbc.bcol),
			 ts_mapcol(x, tsp->t_t.t_dc.Kbc.fcol));
	}
}


/*eject*/
/*
**  Print symbol string
*/
static
print_symbol(tsp, inx, xs, ys, status, flag)
Register struct wtermin	*tsp;
byte		inx;			/* symbol number */
short		*xs, *ys;		/* symbol start position, UNMAGNFIED */
struct control	*status;
int		flag;			/* Called from inside/outside symbol flag */
{
/*
*/
Register int		maxloop;	/* max symbol strlen */
	 short		x, y;		/* work position on display	*/
	 int		i, j;		/* temp. var.			*/
	 int		lu;
Register int		tmp, tmp1;
Register byte		*sp, *p;
	struct control	symbol;	/* symbol save area for Display data	*/
	col_t		dc_getpix();

	p = (byte *)status;
	sp = (byte *)&symbol;			/* initiate Display data	*/
	for (x = sizeof(struct control); x > 0; x--) {
		*sp++ = *p++;
	}
	symbol.dc_dir &= 0x03;
	x = *xs;
	y = *ys;
	if ((p = (byte *)m_find(MR_DC2, tsp->t_wn)) == NULL) {
		return;
	}
	while (*p != inx  ||  *(p+1) != symbol.dc_gen) {
		if ((p = (byte *)m_fnext((char *)p)) == NULL) {
			return;
		}
	}
	p += 2;
	lu = G_wtowt[tsp->t_wn];
	if ((flag == NO) && (tsp->t_t.t_dc.flag & DC_MY256)) {
		/*
		** If Not called from another symbol and mode = Y256
		** set double yscale, compability with DCI.
		*/
		symbol.dc_yscl *= 2;
	}
	for (maxloop = 130; maxloop > 0; maxloop--) {
		switch (*p) {
		case FCOL:
			symbol.dc_fgcol = tsp->t_t.t_dc.Dsp.dc_fgcol;
			v_sfcolr(ts_mapcol(lu, symbol.dc_fgcol));
			p++;
			break;			
		case BCOL:
			symbol.dc_fgcol = tsp->t_t.t_dc.Dsp.dc_bgcol;
#if 1 /*def SCA - modo also */
			/*!!!!BUG!!!*/
			v_sfcolr(ts_mapcol(lu, symbol.dc_fgcol));
#else
			v_sbcolr(ts_mapcol(lu, symbol.dc_fgcol));
#endif
			p++;
			break;			
		case PCOL:
			symbol.dc_fgcol = status->dc_fgcol;
			v_sfcolr(ts_mapcol(lu, symbol.dc_fgcol));
			p++;
			break;			
		case DIRBIAS0:
		case DIRBIAS1:
		case DIRBIAS2:
		case DIRBIAS3:
			symbol.dc_dir = (status->dc_dir + *p++ - DIRBIAS0) & 0x03;
			break;
		case MOVE_UP:
			tmp = *(p + 1) * symbol.dc_yscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				y += tmp;
				break;
			case 1:
				x += tmp;
				break;
			case 2:
				y -= tmp;
				break;
			case 3:
				x -= tmp;
				break;
			}
			break;
		case MOVE_RIGHT:
			tmp = *(p + 1) * symbol.dc_xscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				x += tmp;
				break;
			case 1:
				y -= tmp;
				break;
			case 2:
				x -= tmp;
				break;
			case 3:
				y += tmp;
				break;
			}
			break;
		case MOVE_DOWN:
			tmp = *(p + 1) * symbol.dc_yscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				y -= tmp;
				break;
			case 1:
				x -= tmp;
				break;
			case 2:
				y += tmp;
				break;
			case 3:
				x += tmp;
				break;
			}
			break;
		case MOVE_LEFT:
			tmp = *(p + 1) * symbol.dc_xscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				x -= tmp;
				break;
			case 1:
				y += tmp;
				break;
			case 2:
				x += tmp;
				break;
			case 3:
				y -= tmp;
				break;
			}
			break;
		case DOT_UP:
			tmp = *(p + 1) * symbol.dc_yscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				i = x;
				j = y + tmp;
				break;
			case 1:
				i = x + tmp;
				j = y;
				break;
			case 2:
				i = x;
				j = y - tmp;
				break;
			case 3:
				i = x - tmp;
				j = y;
				break;
			}
			v_line(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			break;
		case DOT_RIGHT:
			tmp = *(p + 1) * symbol.dc_xscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				i = x + tmp;
				j = y;
				break;
			case 1:
				i = x;
				j = y - tmp;
				break;
			case 2:
				i = x - tmp;
				j = y;
				break;
			case 3:
				i = x;
				j = y + tmp;
				break;
			}
			v_line(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			break;
		case DOT_DOWN:
			tmp = *(p + 1) * symbol.dc_yscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				i = x;
				j = y - tmp;
				break;
			case 1:
				i = x - tmp;
				j = y;
				break;
			case 2:
				i = x;
				j = y + tmp;
				break;
			case 3:
				i = x + tmp;
				j = y;
				break;
			}
			v_line(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			break;
		case DOT_LEFT:
			tmp = *(p + 1) * symbol.dc_xscl;
			p += 2;
			switch (symbol.dc_dir) {
			case 0:
				i = x - tmp;
				j = y;
				break;
			case 1:
				i = x;
				j = y + tmp;
				break;
			case 2:
				i = x + tmp;
				j = y;
				break;
			case 3:
				i = x;
				j = y - tmp;
				break;
			}
			v_line(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			break;
		case COLOR0:
		case COLOR1:
		case COLOR2:
		case COLOR3:
		case COLOR4:
		case COLOR5:
		case COLOR6:
		case COLOR7:
		case COLOR8:
		case COLOR9:
		case COLOR10:
		case COLOR11:
		case COLOR12:
		case COLOR13:
		case COLOR14:
		case COLOR15:
			symbol.dc_fgcol = *p - COLOR0;
			v_sfcolr(ts_mapcol(lu, symbol.dc_fgcol));
			p++;
			break;
		case SYMSCALE:	/* Multiply with externally defined scale */
			p++;
			symbol.dc_xscl = status->dc_xscl * ((*p >>4) & 0x0f);
			symbol.dc_yscl = status->dc_yscl * (*p & 0x0f);
			if (flag == NO && tsp->t_t.t_dc.flag & DC_MY256) {
				symbol.dc_yscl *= 2;
			}
			p++;
			break;
		case SYMPAINT:
			p++;
			v_sbcolr(254);
			tmp = x_magnify(tsp, x);
			tmp1 = y_magnify(tsp, y);
			v_paint(tmp, tmp1, dc_getpix(tsp, tmp, tmp1), 1);
			v_sbcolr(ts_mapcol(lu, symbol.dc_bgcol));
			break;
		case SYMCIRCLE:
			rel_count(x, y, *(p+1), *(p+2), &i, &j, &symbol);
			if (symbol.dc_xscl > 1 || symbol.dc_yscl > 1) {
				/*
				** Relative Y-center
				*/
				tmp = *((char *)(p+2));
				if (tsp->t_t.t_dc.flag & DC_MY256) {
					tmp *= 2;
				}
				/*
				**  Calculate given radius
				*/
				if ((tmp1 = get_dist(0, 0, *((char *)(p+1)), tmp)) <= 0) {
					/*
					** error radius
					*/
					break;
				}
				/*
				** Calculate scaled circle lenght
				*/
				tmp = (*((char *)(p+3)) * get_dist(x, y, i, j) + tmp1 / 2) / tmp1;
			}
			else {
				/*
				** Get circle lenght without scale
				*/
				tmp = *((char *)(p+3));
			}
			if (circ(tsp, x_magnify(tsp, x), y_magnify(tsp, y), &i, &j, -tmp) == DRW_OK) {
				x = x_antimagnify(tsp, i);
				y = y_antimagnify(tsp, j);
			}
			p += 4;
			break;
		case SYMARC:
			rel_count(x, y, *(p+1), *(p+2), &i, &j, &symbol);
			tmp  = i;
			tmp1 = j;
			rel_count(x, y, *(p+3), *(p+4), &i, &j, &symbol);
			v_arc(x_magnify(tsp, tmp), y_magnify(tsp, tmp1), x_magnify(tsp, x),
			      y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j), *p);
			x = x_antimagnify(tsp, i);
			y = y_antimagnify(tsp, j);
			p += 6;
			break;
		case MOVE:
			rel_count(x, y, *(p+1), *(p+2), &i, &j, &symbol);
			x = i;
			y = j;
			p += 3;
			break;
		case SYMLINE:
			rel_count(x, y, *(p+1), *(p+2), &i, &j, &symbol);
			v_line(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			p += 3;
			break;
		case SYMRECT:
			rel_count(x, y, *(p+1), *(p+2), &i, &j, &symbol);
			v_fill(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			p += 3;
			break;
		case SYMFRAME:
			rel_count(x, y, *(p+1), *(p+2), &i, &j, &symbol);
			v_rect(x_magnify(tsp, x), y_magnify(tsp, y), x_magnify(tsp, i), y_magnify(tsp, j));
			x = i;
			y = j;
			p += 3;
			break;
		case CALL:
			print_symbol(tsp, *(p+1), &x, &y, &symbol, YES);
			p += 2;
			break;
		case XCALL:
			p++;
			if ((tmp1 = *p) < 4) {
#ifdef SCA
				if (tmp1 == 1) {
#else					
				if (tmp1 == 0 || tmp1 == 0) {
#endif
					tmp = symbol.dc_yscl;
					if (tsp->t_t.t_dc.flag & DC_MY256) {
						/* Fonts should not have double y-scale */
						if ((tmp /= 2) == 0) {
							tmp = 1;
						}
					}
					tmp1 = get_sclfont(tsp, symbol.dc_xscl, tmp, tmp1);
				}
				set_gen(tsp, tmp1);
				tsp->t_t.t_dc.flag |= DC_SYMBGEN;	/* Restore flag */
				direction(tsp, symbol.dc_dir);
				set_stp (tsp, symbol.dc_dir, tsp->t_t.t_dc.Genr[tmp1].dc_xstp,
					tsp->t_t.t_dc.Genr[tmp1].dc_ystp);
				tmp = tsp->t_t.t_dc.dc_adj;
				v_mvscur(x_magnify(tsp, x), y_magnify(tsp, y) - tmp);
				v_symcol(ts_mapcol(lu, symbol.dc_bgcol),
					 ts_mapcol(lu, symbol.dc_fgcol));
				symwrit(tsp, p+2, (int)*(p+1));
				if (tsp->t_t.t_dc.flag & DC_MY256) {
					v_gscur(&i, &j);
					x = x_antimagnify(tsp, i);
					y = y_antimagnify(tsp, j + tmp);
				}
				if (tsp->t_t.t_dc.flag & DC_KBREADY) {
					v_symcol(ts_mapcol(lu, tsp->t_t.t_dc.Kbc.bcol),
						 ts_mapcol(lu, tsp->t_t.t_dc.Kbc.fcol));
					v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
				}
				p += *(p+1) + 2;	/* step p with count + (gen, count) */
			}
			else {
				symbol.dc_gen = *p++;
				for (i = *p++; i > 0; i--) {
						print_symbol(tsp, *p++, &x, &y, &symbol, YES);
				}
			}
			break;
		case SYMPOS:
			p++;
			rel_count(*xs, *ys, *p, *(p+1), &i, &j, &symbol);
			p += 2;
			x = i;
			y = j;
			*xs = (short)x;
			*ys = (short)y;
			break;
		case EOS:
			if ((tsp->t_t.t_dc.flag & DC_MY256) && flag) {
				/*
				** return position to symbol
				*/
				*xs = x;
				*ys = y;
			}
			v_scolrs(ts_mapcol(lu, status->dc_bgcol), ts_mapcol(lu, status->dc_fgcol));
			return;
			break;			
		default:
			p++;
			break;
		}
	}
	v_scolrs(ts_mapcol(lu, status->dc_bgcol), ts_mapcol(lu, status->dc_fgcol));
	return;
}


/*eject*/
/*
** Print character(s) from symbol generator
*/
static
symwrit(tsp, p, i)
Register struct wtermin	*tsp;
Register byte	*p;
Register int	i;
{
	Register int	x;
	Register byte	*tmp;
	byte		buf[40];
/*
**	Adds space ('\040') to printable char's and writes them on screen
*/
	if (i > 40) {
		i = 40;
	}
	tmp = &buf[0];
	for (x = i ; x > 0; x--) {
		*tmp++ = 040 + *p++;
	}
	v_swrit(&buf[0], i);
	return;
}


/*eject*/
/*
**  Count relative movement
*/
static
rel_count(xp, yp, xr, yr, xn, yn, symbol)
Register int	xp, yp;		/* start position	*/
Register char	xr, yr;		/* relative movement, declared char = signed byte */
	 int	*xn, *yn;	/* new position	*/
Register struct control	*symbol;
{
Register int	xscl, yscl;
/*
**  count new postion acording to current direction, relative movement and scl factor
*/
	xscl = symbol->dc_xscl;
	yscl = symbol->dc_yscl;
	switch (symbol->dc_dir) {
	case 0:
		*xn = xp + (xr * xscl);
		*yn = yp + (yr * yscl);
		break;
	case 1:
		*xn = xp + (yr * yscl);
		*yn = yp - (xr * xscl);
		break;
	case 2:
		*xn = xp - (xr * xscl);
		*yn = yp - (yr * yscl);
		break;
	case 3:
		*xn = xp - (yr * yscl);
		*yn = yp + (xr * xscl);
	}
	return;
}


/*eject*/
/*
**  Move character cursor position.
**  Adjust position 
*/
static
dc_mvchcur(adj, dir, x, y)
Register int	adj;		/* adjust value size */
Register int	dir;		/* Direction */
Register int	x, y;		/* Char position to be adjusted */
{

	switch (dir & 0x03) {
	case 0:		/* 0 degrees */
		y -= adj;
		break;
	case 1:		/* 270 degrees */
		x -= adj;
		break;
	case 2:		/* 180 degrees */
		y += adj;
		break;
	case 3:		/* 90 degrees */
		x += adj;
		break;
	}
	v_mvscur(x, y);
	return;
}


/*eject*/
/*
** Get adjusted character position
*/
static
dc_getchcur(tsp, xp, yp)
Register struct wtermin	*tsp;
	 int		*xp, *yp;
{
Register int	tmp;

	tmp = tsp->t_t.t_dc.dc_adj;
	v_gscur(xp, yp);
	switch(tsp->t_t.t_dc.Dsp.dc_dir & 0x03) {
	case 0:		/* 0 degrees */
		*yp += tmp;
		break;
	case 1:		/* 270 degrees */
		*xp += tmp;
		break;
	case 2:		/* 180 degrees */
		*yp -= tmp;
		break;
	case 3:		/* 90 degrees */
		*xp -= tmp;
		break;
	}
	return;
}

/*eject*/
/*
** Print character(s)
*/
static int
print_char(tsp, str, len)
struct wtermin		*tsp;
Register unsigned char	*str;
Register int		len;
{
/*
*  print character(s) on screen
*/
	Register int	lu, x;
	Register byte	*p;
	int		xp, yp;

	lu = G_wtowt[tsp->t_wn];
	set_gen(tsp, tsp->t_t.t_dc.Dsp.dc_gen);
	direction(tsp, tsp->t_t.t_dc.Dsp.dc_dir);
	set_stp(tsp, tsp->t_t.t_dc.Dsp.dc_dir, tsp->t_t.t_dc.Dsp.dc_xstp, tsp->t_t.t_dc.Dsp.dc_ystp);
	dc_mvchcur(tsp->t_t.t_dc.dc_adj, tsp->t_t.t_dc.Dsp.dc_dir, 
		   tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y);
	v_symcol(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_bgcol),
		 ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
	if ((tsp->t_t.t_dc.flag & DC_FONT0) && (tsp->t_t.t_dc.flag & DC_SCALE)) {
		tsp->t_t.t_dc.Dsp.dc_gen = get_sclfont(tsp, tsp->t_t.t_dc.Dsp.dc_xscl,
		                                       tsp->t_t.t_dc.Dsp.dc_yscl, tsp->t_t.t_dc.Dsp.dc_gen);
	}
	x = 0;
	p = str;
	while (x < len) {
		if (*p > 0177 || *p < 040) {
			break;
		}
		p++;
		x++;
	}
#ifdef SCA
	if(tsp->t_t.t_dc.flag & DC_TRANSP){
		v_smodes(WD_ORPL, WD_C1);
	}
#endif
	v_swrit(str, x);
#ifdef SCA
	if(tsp->t_t.t_dc.flag & DC_TRANSP){
		v_smodes(WD_ORPL, WD_C01);
	}
#endif
	dc_getchcur(tsp, &xp, &yp);
	tsp->t_t.t_dc.Dsp.dc_cur.p_x = xp;
	tsp->t_t.t_dc.Dsp.dc_cur.p_y = yp;
	if (tsp->t_t.t_dc.flag & DC_KBREADY) {
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
		v_symcol(ts_mapcol(lu, tsp->t_t.t_dc.Kbc.bcol),
			 ts_mapcol(lu, tsp->t_t.t_dc.Kbc.fcol));
	}
	return(x);
}


/*eject*/
/*
**  Setup flash condition
*/
static
dc_flash(tsp, col, tim)
Register struct wtermin		*tsp;
	 int	col;
	 int	tim;
{
unsigned long	time;
unsigned char	red1, grn1, blu1;
unsigned char	red2, grn2, blu2;

	col = ts_mapcol(G_wtowt[tsp->t_wn], col);
	time = (unsigned long)(tim * 100);
	ts_getrgb(tsp, col, &red1, &grn1, &blu1);
	ts_getrgb(tsp, (col + 16), &red2, &grn2, &blu2);
	ts_flash(tsp, col, time, red1, grn1, blu1, time, red2, grn2, blu2);
}


/*eject*/
/*
**  Draw an arc, str size = 9 byte's
*/
static
do_arc(tsp, str)
Register struct wtermin		*tsp;
Register byte			*str;
{
Register int	xe, ye;		/* Arc end point */
Register int	xc, yc;		/* Arc center point */

	xc = x_magnify(tsp, get_2(str));
	yc = y_magnify(tsp, get_2(str + 2));
	xe = x_magnify(tsp, get_2(str + 4));
	ye = y_magnify(tsp, get_2(str + 6));
	if (v_arc(xc, yc, tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y,
	    xe, ye, *(str + 8) - 040) == DRW_OK) {
		tsp->t_t.t_dc.Dsp.dc_cur.p_x = xe;
		tsp->t_t.t_dc.Dsp.dc_cur.p_y = ye;
	}
}

/*eject*/
static col_t
dc_getpix(tsp, x, y)
Register struct wtermin		*tsp;
	 int	x, y;
{
	col_t	col;

	if (v_getdot(x, y, &col) < 0) {
		col = ts_mapcol(G_wtowt[tsp->t_wn], tsp->t_t.t_dc.Dsp.dc_bgcol);
	}
	return(col);
}

/*eject*/
dc_line(tsp, xs, ys, xe, ye)
Register struct wtermin		*tsp;
Register int	xs, ys;		/* start point of line */
Register int	xe, ye;		/* end point of line */
{
Register int	i;
Register pix_d	*bp;
	 pix_d	polyp[MAX_POLYP * 4 + 2];	/* WDI Polyline command buffer */

	bp = &polyp[0];
	if (abs(xs - xe) > abs(ys - ye)) {
		if ((i = tsp->t_t.t_dc.Dsp.dc_yscl) <= 1) {
			v_line(xs, ys, xe, ye);
			return;
		}
		else if (i > MAX_POLYP) {
			i = MAX_POLYP;
		}
		for (  ; i > 0; i--) {
			if (i & 1) {
				*bp++ = xs;
				*bp++ = ys + i / 2;
				*bp++ = xe;
				*bp++ = ye + i / 2;
			}
			else {
				*bp++ = xe;
				*bp++ = ye - i / 2;
				*bp++ = xs;
				*bp++ = ys - i / 2;
			}
		}
	}
	else {
		if ((i = tsp->t_t.t_dc.Dsp.dc_xscl) <= 1) {
			v_line(xs, ys, xe, ye);
			return;
		}
		else if (i > MAX_POLYP) {
			i = MAX_POLYP;
		}
		for (  ; i > 0; i--) {
			if (i & 1) {
				*bp++ = xs + i / 2;
				*bp++ = ys;
				*bp++ = xe + i / 2;
				*bp++ = ye;
			}
			else {
				*bp++ = xe - i / 2;
				*bp++ = ye;
				*bp++ = xs - i / 2;
				*bp++ = ys;
			}
		}
	}
	v_polyl((int)(bp - &polyp[0]) / 2, &polyp[0]);
	return;
}

/*eject*/
/*
** Draw dashed line
*/
static
dc_dashline(tsp, xend, yend, fpix, bpix)
Register struct wtermin	*tsp;
Register int		xend, yend;
Register int		fpix, bpix;	/* Number of fore- and background pixels */
{
Register int	x, y;
	 int	xst, yst;
	 int	tmp;
	 int	flg;

	x = tsp->t_t.t_dc.Dsp.dc_cur.p_x;
	y = tsp->t_t.t_dc.Dsp.dc_cur.p_y;
	if (abs(xend - x) >= abs(yend - y)) {
		/*
		** Line in angle -45 to + 45 degrees
		*/
		fpix = x_magnify(tsp, fpix);
		bpix = x_magnify(tsp, bpix);
		if (xend < x) {
			tmp = xend;	/* Make x always less than xend */
			xend = x;
			x = tmp;
			tmp = yend;
			yend = y;
			y = tmp;
		}
		xst = x;	/* Remember start point */
		yst = y;
		flg = TRUE;
		tmp = y;
		while (x < xend && flg) {
			if ((x + fpix) > xend) {
				fpix = xend - x;
				tmp = yend;
				flg = FALSE;
			}
			else if (xst != xend) {
				y = tmp;
				tmp = next_dash(x + fpix, xst, yst, xend, yend);
			}
			dc_line(tsp, x, y, x + fpix, tmp);
			if (!flg) {
				break;
			}
			x += fpix;
			if ((x + bpix) > xend) {
				bpix = xend - x;
				tmp = yend;
				flg = FALSE;
			}
			else if (xst != xend) {
				y = tmp;
				tmp = next_dash(x + bpix, xst, yst, xend, yend);
			}
			v_sfcolr(tsp->t_t.t_dc.Dsp.dc_bgcol);
			dc_line(tsp, x, y, x + bpix, tmp);
			x += bpix;
			v_sfcolr(tsp->t_t.t_dc.Dsp.dc_fgcol);
		}
	}
	else {
		/*
		** Line in angle + 45 to +135 degrees
		*/
		fpix = y_magnify(tsp, fpix);
		bpix = y_magnify(tsp, bpix);
		if (tsp->t_t.t_dc.flag & DC_MY256) {
			fpix *= 2;
			bpix *= 2;
		}
		if (yend < y) {
			tmp = xend;	/* Make y always less than yend */
			xend = x;
			x = tmp;
			tmp = yend;
			yend = y;
			y = tmp;
		}
		xst = x;
		yst = y;
		flg = TRUE;
		tmp = x;
		while (y < yend && flg) {
			if ((y + fpix) > yend) {
				fpix = yend - y;
				tmp = xend;
				flg = FALSE;
			}
			else if (yst != yend) {
				x = tmp;
				tmp = next_dash(y + fpix, yst, xst, yend, xend);
			}
			dc_line(tsp, x, y, tmp, y + fpix);
			if (!flg) {
				break;
			}
			y += fpix;
			if ((y + bpix) > yend) {
				bpix = yend - y;
				tmp = xend;
				flg = FALSE;
			}
			else if (yst != yend) {
				x = tmp;
				tmp = next_dash(y + bpix, yst, xst, yend, xend);
			}
			v_sfcolr(tsp->t_t.t_dc.Dsp.dc_bgcol);
			dc_line(tsp, x, y, tmp, y + bpix);
			y += bpix;
			v_sfcolr(tsp->t_t.t_dc.Dsp.dc_fgcol);
		}
	}
	return;
}

/*
** Get next coordinate in a straight line, Use: y - y0 = k * (x - x0) ;
*/
static int
next_dash(x, x0, y0, x1, y1)
Register int	x;		/* Get the other coordinate pair to this one */
Register int	x0, y0;		/* First point on the line */
Register int	x1, y1;		/* Second point on the line */
{
	return(((((x - x0) * (y1 - y0)) + (x1 - x0) / 2) / (x1 - x0)) + y0);
}
#ifdef SCA
/*eject*/
static
comp_c_end(int l, int x0, int y0, int x1, int y1, int *x2, int *y2)
{
	double fx1, fy1, r, a, fl;
	int t;
	char tmpbuf[256];
	
	fx1 = (float )(x1 - x0);
	fy1 = (float )(y1 - y0);

	if((r = sqrt(fx1 * fx1 + fy1 * fy1)) < 6.0){  /* radius */
/*		sprintf(tmpbuf, "echo circ: l %d x0 %d y0 %d x1 %d y1 %d > /dev/console", l, x0, y0, x1, y1);
		system(tmpbuf);
		return FALSE; */
	}

	if( l < 0){	/* find out rotation */
		l = -l;
		t = 1;
	}
	else{
		t = 0;
	}
	if(l >= (r * 8)){	/* Full circle or larger */
		*x2 = x1;
		*y2 = y1;
	}
	else{
		fl = l;
		a = (fl * M_PI_4) / r;	 /* compute aproximate angle */
		
		if(t){
			*x2 = x0 + (int )(cos(a) * fx1 - sin(a) * fy1);
			*y2 = y0 + (int )(sin(a) * fx1 + cos(a) * fy1);
		}
		else{
			*x2 = x0 + (int )(cos(a) * fx1 + sin(a) * fy1);
			*y2 = y0 + (int )(cos(a) * fy1 - sin(a) * fx1);
		}
	}
	sprintf(tmpbuf, "echo circ: l %d x0 %d y0 %d x1 %d y1 %d x2 %d y2 %d > /dev/console", l, x0, y0, x1, y1, *x2, *y2);
	system(tmpbuf);
/*	sprintf(tmpbuf, "echo circ: large r %f > /dev/console", r);
	system(tmpbuf); */
	return FALSE;

}
#endif
/*eject*/
/*
** Circle suppurt funktion, returns DRW_OK or DRW_ERR
*/
static int
circ(tsp, x, y, xc, yc, l)
Register struct wtermin	*tsp;
Register	int	x, y;		/* Magnified Circle start pos */
		int	*xc, *yc;	/* Circle Center, not magnified */
Register	int	l;		/* Circle lenght, not magnified */
{
Register	int	xm, ym;		/* Magnified Center pos */
Register int	tmp;
#ifndef SCA
	xm = x_magnify(tsp, *xc);
	ym = y_magnify(tsp, *yc);
	
	if (tsp->t_t.t_dc.flag & DC_MAGN) {
		if ((tmp = get_dist(x_antimagnify(tsp, x), y_antimagnify(tsp, y), *xc, *yc)) == 0 ||
		       (l = (2 * l * get_dist(x, y, xm, ym) + tmp) / (2 * tmp)) == 0) {
			return(DRW_ERR);
		}
		
	}
#endif
	
#ifdef SCA */
	l = -l;		/* swap due to corrupted coordinat */
	xm = *xc;
	ym = *yc;
	x = x_antimagnify(tsp, x);
	y = y_antimagnify(tsp, y);
	if(0 /*comp_c_end(l, xm, ym, x, y, xc, yc) */){
		x = x_magnify(tsp, x);
		y = y_magnify(tsp, y);
		xm = x_magnify(tsp, xm); 
		ym = y_magnify(tsp, ym);
		*xc = x_magnify(tsp, *xc);
		*yc = y_magnify(tsp, *yc);
		if(l > 0){
			return v_earc(100, 25, xm, ym, *xc, *yc, x, y, 0);
		}
		else{
			return v_earc(100, 25, xm, ym, x, y, *xc, *yc, 0);
		}
	}
	else{ /* small circle */
		l = -l; /* swap back */
		tmp = v_larc(xm, ym, x, y, l, xc, yc);
		*xc = x_magnify(tsp, *xc);
		*yc = y_magnify(tsp, *yc);
		return tmp;
	}
#else
	return v_larc(xm, ym, x, y, l, xc, yc);
#endif
}



/*
** Get distance between points (x,y) and x2,y2)
*/
get_dist(x, y, x2, y2)
Register	int	x, y;
Register	int	x2, y2;
{

	if (x == x2 || y == y2) {
		return(abs(x - x2) + abs(y - y2));
	}
	else {
		x = abs(x - x2);
		y = abs(y - y2);
		return(dsqrt(x * x + y * y));
	}
}



dsqrt(i)
Register int	i;
{
Register int	loop, x, x1;

	x = 30;
	for (loop = 15; loop > 0; loop--) {
		if ((x1 = (1 + x + i / x) / 2) == x) {
			break;
		}
		x = x1;
	}
	return(x1);
}

/*eject*/
/*
** Set up user defined alarm signal
*/
static int
dc_alarm(tsp, str, len)
Register struct wtermin		*tsp;
Register byte			*str;
Register int			len;
{
Register int	tmp;
Register byte	*p;
	 byte	buf[203];

	if (len < 2)  {
		return(0);
	}
	p = &buf[0];
	*p++ = ESC;	/* WMUX Header */
	*p++ = '!';
	if (*(str+1) == 040) {
		/*
		** Set User Alarm cmd
		*/
		if (len < 3) {
			return(0);
		}
		for (tmp = 0; tmp < 200; tmp++) {
			if (*str == NULL) {
				break;
			}
			if (--len < 0) {
				return(0);	/* Not all char present */
			}
			*p++ = *str++;
		}
		*p = NULL;
		ts_putchrs(tsp, buf, tmp + 2);	/* Give away to WMUX */
		return(tmp);
	}
	else {
		/*
		** Clear User Alarm
		*/
		*p++ = *str++;
		*p++ = *str++;
		ts_putchrs(tsp, buf, 4);	/* Give away to WMUX */
		return(2);
	}
	return(1);		/* ERROR skip command */
}


/*eject*/
/*
** Handle Hardcopy command.
*/
dc2_print(tsp, str, len)
Register struct wtermin		*tsp;
Register	byte		*str;
Register	int		len;
{
Register int	i;
Register byte	*p;

	if (len < 2)
		return(0);
		
	switch (*(str +1)) {
	case DOCOPY:
		v_edraw();
		dc2dump(tsp, NULL, 0);	/* dump bitmap */
		v_pdraw(tsp->t_wn);
		 len = 2;
		 break;
	case DEFMIX:
		if (len < 18)
			len = 0;
		else {
			p = &tsp->t_t.t_dc.HrdCp[0];
			for (i = 16; i > 0; i--)
				*p++ = *str++ - 040;
			len = 18;
		}
		break;
	case MARGIN:
		if (len < 3)
			len = 0;
		else
			tsp->t_t.t_dc.HrdCp[20] = *str - 040;
			len = 3;
		break;
	case DEFRIBB:
		if (len < 6)
			len = 0;
		else {
			len = 6;
			p = &tsp->t_t.t_dc.HrdCp[16];
			for (i = 4; i > 0; i++)
				*p++ = *str++ - 040;
		}
		break;
	case DEFKEY:
		if (len < 3)
			len = 0;
		else {
			len = 3;
			tsp->t_t.t_dc.flag |= DC_DEFKEY;
			tsp->t_t.t_dc.docopy = *(str + 2);
		}
		break;
	case TXTETX:
		p = str;
		for (i = len; i > 0; i--) {
			if (*p++ == ETX)	/* Search for endmark */
				break;
		}
		if (i > 0) {
			len -= i;
			v_edraw();
			dc2dump(tsp, str, len);
			v_pdraw(tsp->t_wn);
		}
		else {
			len = 0;
		}
		break;
	case TXT60s:

	case TXTTIM:

	default:
		break;
	}
	return(len);
}



/*
**  Catch SIGPIPE, SIGCLD
*/
dc2pipesig()
{
}


/*eject*/
/*
**  Dump the bitmap OR text to Facit B3150 Driver.
**  If (len > 0 ) then it is text in str to be dumped.
*/
#define	DUMP_BUF	1100
dc2dump(tsp, str, len)
Register struct wtermin		*tsp;
	 byte			*str;
	 int			len;
{
	 int	pfd[2];		/* pipe filedescriptors */
	 int	ffd;		/* fork filedescriptor */
	 int	stat;
	 int	stat_loc;
Register int	bsize;		/* bitmap size */
Register int	y;
	 byte	bp[DUMP_BUF];
Register byte	*p;
	 char	*prt;
	 char	tmp1[8];
	 char	tmp2[8];
	 char	*itoa();
extern	 int	errno;

	if ((ffd = fork()) == 0) {
		/*
		** First Child
		** Ignore all signals not set to Default.
		*/
		for (y = 1; y < NSIG; y++) {
			if (signal(y, SIG_DFL) != SIG_DFL) {
				signal(y, SIG_IGN);
			}
		}
		if (pipe(pfd) >= 0) {
			if ((ffd = fork()) < 0) {
				exit(0);		/* Fork failed */
			}
			else if (ffd == 0) {
				/*
				** Child
				*/
				close(pfd[1]);
				close(0);
				dup(pfd[0]);
				/*
				** Set port
				*/
				prt = "/dev/tty0X";
				*(prt + 9) = tsp->t_t.t_dc.prnprt % 10;
				/*
				** Window size
				*/
				p = (byte *)itoa((int)(tsp->t_virt.s_x), &tmp1[0]);
				*p = NULL;
				p = (byte *)itoa((int)(tsp->t_virt.s_y), &tmp2[0]);
				*p = NULL;
				/*
				** Text or bit map
				*/
				if (len == 0)
					p = (byte *)"B";
				else
					p = (byte *)"T";
				execl(D_PPATH, D_PEXEC, prt, tmp1, tmp2, p, NULL);
				exit(-1);	/* execl failed */
			}
			else {
				/*
				** Father
				*/
				close(pfd[0]);
				signal(SIGPIPE, dc2pipesig);
				signal(SIGCLD, dc2pipesig);
				write(pfd[1], &(tsp->t_t.t_dc.HrdCp[0]), D_HEADLEN);
				if (len > 0 ) {
					/*
					** Text dump
					*/
					if (write(pfd[1], str, len) < 0) {
						kill(ffd, SIGKILL);
					}
				}
				else {
					/* 
					** Bitmap dump, one pixel row at a time
					*/
					if ((bsize = (int)(tsp->t_virt.s_x)) > DUMP_BUF) {
						bsize = DUMP_BUF;
					}
					for (y = tsp->t_virt.s_y - 1; y >= 0; y--) {
						if (v_bmdump(tsp->t_wn, 0, y, bsize, 1, bp) < 0) {
							break;	/* Error */
						}
						if (write(pfd[1], bp, bsize) < 0) {
							break;
						}
					}
					if ( y >= 0) {	/* for loop breaked = Error */
						kill(ffd, SIGKILL);
					}
				}
				close(pfd[1]);
				wait((int *)0);
			}	/* Second Fork */
		}	/* end if (pipe) */
		exit(0);	/* Second child */
	}	/* if (fork) */
	else if (ffd > 0) {
		/*
		** First Father, wait until child dead.
		*/
		for ( ; ; ) {
			if ((stat = wait(&stat_loc)) == ffd) {
				if (stat_loc == 0177) {
					continue;
				}
				else if(stat_loc == 0) {
					break;
				}
			}
			else if (stat < 0 && errno == EINTR) {
				continue;
			}
			break;
		}
	}
	return;
}


/*eject*/
static int
command(tsp, str, len)
Register struct wtermin		*tsp;
Register byte			*str;
Register int		len;
{
/*
**  sorts command into one of six groups using the translate table
**  and then interprets command
*/
	 static int	Translate[96][2]= TRANSLATE_TABLE;
	 int		temp_x, temp_y;
	 int		lu;
Register int		tmp;
Register byte		cmd;
	 col_t		dc_getpix();

#ifdef SCA
	int old_scx, old_scy;
#endif	

	if (*str == ESC) {
		if (--len < 1) {
			return(0);
		}
		str++;
		cmd = *str - 040;
	}
	else {
		cmd = *str - 0240;
	}
	lu = G_wtowt[tsp->t_wn];
	switch (Translate[cmd][0]) {
	case ZERO_BYTE:
		switch (Translate[cmd][1]) {
		case INIT:
			v_clrall();
			if (tsp->t_t.t_dc.flag & DC_HAIRCROSS) {
				v_hcross(0, 0, 0, 0);
			}
			set_gen(tsp, 0);
			direction(tsp, 0);
			fix_step(tsp, 0);
			set_stp(tsp, 0, tsp->t_t.t_dc.Dsp.dc_xstp, tsp->t_t.t_dc.Dsp.dc_ystp);
			v_symcol(ts_mapcol(lu, tsp->t_bcol), ts_mapcol(lu, tsp->t_fcol));
			v_scolrs(ts_mapcol(lu, tsp->t_bcol), ts_mapcol(lu, tsp->t_fcol));
			for (temp_x = 15; temp_x >= 0; temp_x--) {
				ts_flash(tsp, temp_x, 0, 0, 0, 0, 0, 0, 0, 0);
			}
			v_edraw();
			free_all(tsp);
			v_pdraw(tsp->t_wn);
			init(tsp);
			break;
		case CLEAR:
			v_clrall();
			break;
		case PUSH:
			push(tsp);
			break;
		case POP:
			pop(tsp);
			break;
		case PAINT:
			v_sbcolr((col_t)254);
			temp_x = tsp->t_t.t_dc.Dsp.dc_cur.p_x;
			temp_y = tsp->t_t.t_dc.Dsp.dc_cur.p_y;
			v_paint(temp_x, temp_y, dc_getpix(tsp, temp_x, temp_y), 1);
			v_sbcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_bgcol));
			break;
		default:
			break;
		}
		return(1);
		break;
	case ONE_BYTE:
		if (len < 2) {
			return(0);
		}
		str++;
		switch (Translate[cmd][1]) {
		case FGCOL:
			if ((tmp = *str - 040) >= 0 && tmp < 16) {
				tsp->t_t.t_dc.Dsp.dc_fgcol = tmp;
				v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
			}
			break;
		case BGCOL:
			if ((tmp = *str - 040) >= 0 && tmp < 16) {
				tsp->t_t.t_dc.Dsp.dc_bgcol = tmp;
				v_sbcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_bgcol));
			}
			break;
		case DIR:
			tsp->t_t.t_dc.Dsp.dc_dir = *str & 0x0f;	/* 4 LSB bits */
			direction(tsp, *str);
			set_stp(tsp, *str, tsp->t_t.t_dc.Dsp.dc_xstp, tsp->t_t.t_dc.Dsp.dc_ystp);
			break;
		case IOPAGE:
		case VIDEOPAGE:
		case FGPAGE:
		case BGPAGE:
			break;
		case GEN:
			/*
			** Change Generator & step, not dir!
			*/
			if ((tmp = *str - 040) < 0 || tmp > 19) {
				break;
			}
#ifdef SCA
			if (tmp == 1 || tmp == 0) {
#else
			if (tmp == 0) {
#endif /* SCA */
				tsp->t_t.t_dc.flag |= DC_FONT0;
				if (tsp->t_t.t_dc.flag & DC_SCALE) {
					tmp = get_sclfont(tsp,
					    tsp->t_t.t_dc.Dsp.dc_xscl, tsp->t_t.t_dc.Dsp.dc_yscl, tmp);
				}
			}
			else {
				tsp->t_t.t_dc.flag &= ~DC_FONT0;
			}
			set_gen(tsp, tmp);
			tsp->t_t.t_dc.Dsp.dc_gen = tmp;
			fix_step(tsp, tmp);
			break;
		case MODE:
			mode_set(tsp, *str - 040);
			break;
		default:
			return(1);
			break;
		}
		return(2);
		break;
	case TWO_BYTE:
		if (len < 3) {
			return(0);
		}
		temp_x = (*(str + 1) - 040);
		temp_y = (*(str + 2) - 040);
		str++;
		switch (Translate[cmd][1]) {
		case SCALE:
			if (temp_x < 1) {
				temp_x = 1;
			}
			if (temp_y < 1) {
				temp_y = 1;
			}
#ifdef SCA
			/* DCI Scale in 256 mode */
			temp_y = (temp_y + 1)/2;
			
			old_scx = tsp->t_t.t_dc.Dsp.dc_xscl;
			old_scy = tsp->t_t.t_dc.Dsp.dc_yscl;
#endif			
			tsp->t_t.t_dc.Dsp.dc_xscl = temp_x;
			tsp->t_t.t_dc.Dsp.dc_yscl = temp_y;
			if ((temp_x == 1) && (temp_y == 1)) {
				tsp->t_t.t_dc.flag &= ~DC_SCALE;
			}
			else {
				tsp->t_t.t_dc.flag |= DC_SCALE;
			}
			if (!(tsp->t_t.t_dc.flag & DC_SFNLD)) {	/* Fonts loaded ? */
				dc_loadfn(tsp);
			}
			if (tsp->t_t.t_dc.flag & DC_FONT0) {
				/*
				** Scale && font 0
				*/
				tmp = get_sclfont(tsp, temp_x, temp_y, tsp->t_t.t_dc.Dsp.dc_gen);
				tsp->t_t.t_dc.Dsp.dc_gen = tmp;
				set_gen(tsp, tmp);
#ifndef SCA
				fix_step(tsp, tmp);
#endif
			}
#ifdef SCA
			temp_x = tsp->t_t.t_dc.Dsp.dc_xstp / old_scx;
			temp_y = tsp->t_t.t_dc.Dsp.dc_ystp / old_scy;
#else
			break;
#endif
		case STEP:
#ifdef 0 /* SCA */
			tsp->t_t.t_dc.Dsp.dc_xstp = temp_x = x_magnify(tsp, temp_x);
			tsp->t_t.t_dc.Dsp.dc_ystp = temp_y = y_magnify(tsp, temp_y);
#else
			tsp->t_t.t_dc.Dsp.dc_xstp = temp_x = x_magnify(tsp, temp_x) * tsp->t_t.t_dc.Dsp.dc_xscl;
			tsp->t_t.t_dc.Dsp.dc_ystp = temp_y = y_magnify(tsp, temp_y) * tsp->t_t.t_dc.Dsp.dc_yscl;
#endif
			set_stp(tsp, tsp->t_t.t_dc.Dsp.dc_dir, temp_x, temp_y);
			break;
		case FLASH:
			/*
			**  Check if color within boundarys
			*/
			if (temp_x >= 0 && temp_x <= 15) {
				dc_flash(tsp, temp_x, temp_y);
			}
			break;
		case POSABS_4:
		case LINEABS_4:
		case RECTABS_4:
		case FRAMEABS_4:
			temp_x = x_magnify(tsp, temp_x * 4);
			temp_y = y_magnify(tsp, temp_y * 4);

			if ((tmp = Translate[cmd][1]) == LINEABS_4) {
				dc_line(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y);
			}
			else if (tmp == RECTABS_4) {
				v_fill(tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y);
			}
			else if (tmp == FRAMEABS_4) {
				v_rect(tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y);
			}
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			break;
		default:
			return(1);	/* Error skip command */
			break;
		}
		return(3);
		break;
	case FOUR_BYTE:
		if (len < 5) {
			return(0);
		}
		temp_x = get_2(str + 1);
		temp_y = get_2(str + 3);
		str++;
		switch (Translate[cmd][1]) {
		case MIX:
			/*
			**  Check if color wihtin boundarys
			*/
#ifdef SCA	
		/*BUG!!!!*/
		{
			static unsigned char palmap[8] = {
				0x00,
				0x03,
				0x07,
				0x0f,
				0x33,
				0x4f,
				0x8f,
				0xff
			};
			
			if ((temp_x = (*str - 040)) >= 0 && temp_x <= 31) {
				ts_paltab(tsp, ts_mapcol(lu, temp_x), palmap[(*(str + 1) - 040) & 7],
					palmap[(*(str + 2) - 040) & 7], palmap[(*(str + 3) - 040) & 7]);
			}
		}
#else
			if ((temp_x = (*str - 040)) >= 0 && temp_x <= 15) {
				ts_paltab(tsp, ts_mapcol(lu, temp_x), ((*(str + 1) - 040) * 255 / 7) & 0xff,
				       ((*(str + 2) - 040) * 255 / 7) & 0xff, ((*(str + 3) - 040) * 255 / 7) & 0xff);
			}
#endif
			
			break;
		case POSREL:
		case LINEREL:
		case RECTREL:
		case FRAMEREL:
			if (temp_x & 014000) {
				temp_x |= 077777770000;
			}
			if (temp_y & 014000) {
				temp_y |= 077777770000;
#ifdef SCA
				temp_y +=1;
#endif                                                          
			}
/*	Scaling should not influence on relative positions (880329)
**			if (tsp->t_t.t_dc.flag & DC_SCALE) {
**				temp_x *= tsp->t_t.t_dc.Dsp.dc_xscl;
**				temp_y *= tsp->t_t.t_dc.Dsp.dc_yscl;
**			}
*/
			/* FIX */
			temp_x = x_magnify(tsp, x_antimagnify(tsp,
					tsp->t_t.t_dc.Dsp.dc_cur.p_x) + temp_x);
			temp_y = y_magnify(tsp, y_antimagnify(tsp,
					tsp->t_t.t_dc.Dsp.dc_cur.p_y) + temp_y);

			if ((tmp = Translate[cmd][1]) == LINEREL) {
				dc_line(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x,
					tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y); 
			} else if (tmp == RECTREL) {
				v_fill(tsp->t_t.t_dc.Dsp.dc_cur.p_x,
					tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y); 
			} else if (tmp == FRAMEREL) {
				v_rect(tsp->t_t.t_dc.Dsp.dc_cur.p_x,
					tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y); 
			}
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			break;
		case POSABS:
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = x_magnify(tsp, temp_x);
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = y_magnify(tsp, temp_y);
			break;
		case LINEABS:
			temp_x = x_magnify(tsp, temp_x);
			temp_y = y_magnify(tsp, temp_y);
			dc_line(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y);
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			break;
		case RECTABS:
			temp_x = x_magnify(tsp, temp_x);
			temp_y = y_magnify(tsp, temp_y);
			v_fill(tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y);
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			break;
		case FRAMEABS:
			temp_x = x_magnify(tsp, temp_x);
			temp_y = y_magnify(tsp, temp_y);
			v_rect(tsp->t_t.t_dc.Dsp.dc_cur.p_x, tsp->t_t.t_dc.Dsp.dc_cur.p_y, temp_x, temp_y);
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			break;
		case MAGN:
			if ((tsp->t_t.t_dc.mag_x = temp_x) > 0 &&
			    (tsp->t_t.t_dc.mag_y = temp_y) > 0) {
				tsp->t_t.t_dc.flag |= DC_MAGN;
			}
			else {
				tsp->t_t.t_dc.flag &= ~DC_MAGN;
			}
			break;
		default:
			return(1);		/* Error skip command */
			break;
		}
		return(5);
		break;
	case SIX_BYTE:
		if (len < 7) {
			return(0);
		}
		str++;
		switch (Translate[cmd][1]) {
		case GENNEW:
			gennew(tsp, str);
			break;
		case CIRCLE:
			temp_x = get_2(str);
			temp_y = get_2(str + 2);
			tmp = get_2(str + 4);
			str += 6;
			if (tmp & 014000) {
				tmp |= 077777770000;
			}
			if (circ(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x,
			     tsp->t_t.t_dc.Dsp.dc_cur.p_y, &temp_x, &temp_y, -tmp) == DRW_OK) {
				tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
				tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			}
			break;
		case DASHLINE:
			temp_x = x_magnify(tsp, get_2(str));
			temp_y = y_magnify(tsp, get_2(str + 2));
			dc_dashline(tsp, temp_x, temp_y, *(str + 4) - 040, *(str + 5) - 040);
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = temp_x;
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = temp_y;
			break;
		default:
			return(1);		/* Error skip all */
			break;
		}
		return(7);
		break;
	case VAR_BYTE:
		switch (Translate[cmd][1]) {
		case ARC:
			if (len > 9) {
				do_arc(tsp, str + 1);
				return(10);
			}
			return(0);
			break;
		case GENDEF:
			if (len < 4) {
				return(0);
			}
			if (*(str+1) >= 060) {
				return(gendef_symbol(tsp, str, len));
			}
			else {
				return(gendef_char(tsp, str, len));
			}
			break;
		case EXEC:
			if (len < 2) {
				return(0);
			}
			return(exec(tsp, str, len));
			break;
		case CURS:
			if (len < 2) {
				return(0);
			}
			return(set_curs(tsp, str, len));
			break;
		case KEYB:
			if (len < 3) {
				return(0);
			}
			return(set_keyb(tsp, str, len));
			break;
#ifdef SCA
		case PROTF: 	/* Protected field */
		    if(len < 3){
		        return(0);
		    }
			
#if 0 /* SCA */
{
		char tmpbuf[160];
		sprintf(tmpbuf, "echo protf: func %d flag %x >/dev/console", str[1], tsp->t_t.t_dc.flag & DC_PROTFX);
		system(tmpbuf);
}
#endif		
		    switch(str[1]){
		    	struct protf_s {
		    		int	len;
		    		unsigned char buf[1];	/* make room for null byte */
		    	};
		        unsigned char *tmp_str;
		        int pf_len;
		        int tmp_len;
		        unsigned char *old_p, *tmp_p;
			struct protf_s *old_pfp, *new_pfp;

			case 040: /* Define protected field */
			    tmp = len;
                            tmp_str = str + 3; /* skip 371,40,40 */
                           
			    do{
			        str++;
			        tmp--;
			    } while(*str && tmp);

			    if(*str){ /* End not found */
			        return(0);
			    }
			    else{				
			      tmp = len - tmp; /* taken command length */
			      /* Do not allow recursive call */
			      if((tsp->t_t.t_dc.flag & DC_PROTFX) == 0){
			      	if(pf_len = tmp - 3){
			          if(old_pfp =(struct protf_s *) m_find(MR_PROTF,0)){ /* check if old buffer */
			            m_free1((char *)old_pfp);
			          }
			          if(new_pfp = (struct protf_s *)m_alloc(pf_len + sizeof(struct protf_s), MR_PROTF, 0)){
			            new_pfp->len = pf_len;
			            tmp_p = new_pfp->buf;
			            while(tmp_str <= str){ /* copy new */
			                *tmp_p++ = *tmp_str++;
			            }
			          }

				}
			      }
			    }
			    return(tmp);
			    break;
					
			case 041: /* Draw protected field, no recursion */
		            if((tsp->t_t.t_dc.flag & DC_PROTFX) == 0 && (old_pfp = (struct protf_s *)m_find(MR_PROTF,0))){
				tsp->t_t.t_dc.flag |= DC_PROTFX;
			        dc2_out(tsp, old_pfp->buf, old_pfp->len);
				tsp->t_t.t_dc.flag &= ~DC_PROTFX;
			    }
			    return(3);
			    break;
					
			case 051: /* Ruler off !!! */
			    return(dc_trendcmd(tsp, str, len));
			    break;
					
			default:
			    return(len); /*error*/
		    }
#else
		case SPEC0:
			/*
			**  Optional Cursor settings
			*/
			if (len < 2) {
				return(0);
			}
			return(set_curs(tsp, str, len));
			break;

#endif			
		case SPEC1:
			return(dc_trendcmd(tsp, str, len));
			break;
		case SPEC2:
			return(dc_alarm(tsp, str, len));
			break;
		case SPEC3:
			return(dc2_print(tsp, str, len));
			break;
		default:
			return(len);		/* Error skip all */
			break;
		}
		break;
	default:		/* ERROR: Not decodable cmd */
#if 0 /* TEST for modo */
{
	char tmpbuf[1024];
	sprintf(tmpbuf, "echo errcmd 0x%x len %d buf 0x", cmd, len);
	while(--len > 0){
		str++;
		sprintf(&tmpbuf[strlen(tmpbuf)], "%02x", *str);
	}
	sprintf(&tmpbuf[strlen(tmpbuf)], " >/dev/tty01");
	system(tmpbuf);
}
#endif
		return(1);
		break;
	}
}

/*eject*/
static int
process(tsp, str, len)
Register struct wtermin	*tsp;
Register byte		*str;
Register int		len;
{
	Register int	i;		/* # char's processed */
	short		x, y;		/* tmp variables */
/*
** return number byte's NOT "processed"
*/
	if (tsp->t_t.t_dc.flag & DC_CURLOCK) {
		v_sfcolr(tsp->t_t.t_dc.Dsp.dc_fgcol);
	}
	while (len > 0) {
#ifdef LOG
		sprintf(logbuf,"proc %x len %d", *str, len);
		logdump("M", logbuf);
#endif
		if (*str >= 0x80  ||  *str == ESC) {
			i = command(tsp, str, len);
			if (i != 0 && *str == ESC) {
				i++;
			}
		}
		else if (*str < '\040') {
			position(tsp, *str);
			i = 1;
		}
		else if (tsp->t_t.t_dc.flag & DC_SYMBGEN) {
			x = x_antimagnify(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_x);
			y = y_antimagnify(tsp, tsp->t_t.t_dc.Dsp.dc_cur.p_y);
			print_symbol(tsp, *str - 040, &x, &y, &tsp->t_t.t_dc.Dsp, NO);
			tsp->t_t.t_dc.Dsp.dc_cur.p_x = x_magnify(tsp, x);
			tsp->t_t.t_dc.Dsp.dc_cur.p_y = y_magnify(tsp, y);
			i = 1;
		}
		else {
			i = print_char(tsp, str, len);
		}
		if (i == 0) {
			if (tsp->t_t.t_dc.flag & DC_CURLOCK) {
				v_sfcolr(tsp->t_t.t_dc.curcol);
			}
			return(len);		/* len char's left to process next time */
		}
		len -= i;
		str += i;
	}
	if (tsp->t_t.t_dc.flag & DC_CURLOCK) {
		v_sfcolr(tsp->t_t.t_dc.curcol);
	}
	return(0);
}


/*eject*/
static byte *
more_mr_dos(tsp, md, len)
Register struct wtermin	*tsp;
Register byte		*md;
Register int		len;
{
	Register byte	*tmp1, *tmp2, *p;
	Register int	i;
/*
** Allocte and copy data into one buffer that is len times bigger.
*/
	tsp->t_t.t_dc.size = tsp->t_t.t_dc.nrdos + len;
	if ((p = (byte *)m_alloc((long)tsp->t_t.t_dc.size, MR_DOS, tsp->t_wn)) == NULL) {
		return(NULL);		/* No memory left */
	}
	tmp1 = p;
	tmp2 = md;
	for ( i = tsp->t_t.t_dc.nrdos; i > 0; i--) {
		*tmp1++ = *tmp2++;
	}
	m_free1((char *)md);		/* free old buffer */
	return(p);
}

/*eject*/
/*
 * Called from the handler with DC2 databuffer.
 */
dc2_out(tsp, str, len)
Register struct wtermin	*tsp;
Register byte		*str;		/* Datacolor command string */
Register int		len;		/* Length of str */
{
	Register byte	*md, *p;	/* Temp variables */
	Register int	i;
	Register byte	mem;		/* memory flag */
	byte		*more_mr_dos();

	mem = FALSE;
/*
** if byte's left copy input to work buffer, allocate more mem if necessary
*/
	if (tsp->t_t.t_dc.nrdos > 0) {	    /* byte's left since last time ? */
		if ((md = (byte *)m_find(MR_DOS, tsp->t_wn)) == NULL) {
			return;
		}
		if (tsp->t_t.t_dc.size - tsp->t_t.t_dc.nrdos < len) {	/* enough memory ? */
			if ((md = more_mr_dos(tsp, md, len)) == NULL) {
				return;		/* No memory left */
			}
		}
		p = md + tsp->t_t.t_dc.nrdos;	/* copy into new work buffer */
		for (i = len; i > 0; i--) {
			*p++ = *str++;
		}
		str = md;
		len += tsp->t_t.t_dc.nrdos;
	}
/*
** Now "process string.
*/
	if ((tsp->t_t.t_dc.nrdos = process(tsp, str, len)) > 0) {	/* Not all byte's "processed" ? */
		if ((md = (byte *)m_find(MR_DOS, tsp->t_wn)) == NULL) {
			tsp->t_t.t_dc.nrdos = 0;
			return;
		}

		if (tsp->t_t.t_dc.size < tsp->t_t.t_dc.nrdos) {	/* enough memory ? */
			p = md;
			md = (byte *)m_alloc((long)tsp->t_t.t_dc.nrdos, MR_DOS, tsp->t_wn);
			tsp->t_t.t_dc.size = tsp->t_t.t_dc.nrdos;
			mem = TRUE;
		}
		i = tsp->t_t.t_dc.nrdos;	/* save # byte's left. */
		str += len - i;
		for ( ; i > 0; i--) {		/* copy remaining byte's to */
			*md++ = *str++;		/* beginning of work buffer. */
		}
		if (mem == TRUE) {
			m_free1((char *)p);
		}
	}
}


/*eject*/
/*
 * Called at startup of emulator.
 */
dc2itrm(tsp, winp, fn)
Register struct wtermin		*tsp;	/* pointer to terminal window status */
Register struct windat		*winp;
Register int			fn;	/* font number */
{
Register struct ichrgen		*cgenp;
Register struct char_symbol *chp;
Register int i;

#ifdef SCA
	fn = 0;
#endif
	if (ts_gfont(tsp, fn) < 0) {
		fn = 0;
		ts_gfont(tsp, 0);
	}
	if ((cgenp = (struct ichrgen *)m_find(MR_FONT, fn)) == NULL) {
		dc2close(tsp);
	}

	tsp->t_t.t_dc.Genr[0].dc_sgn    = cgenp->ic_cgn;	/* WDI sgn # */
	tsp->t_t.t_dc.Genr[0].dc_maxcnt = tsp->t_font.f_maxc;
	tsp->t_t.t_dc.Genr[0].dc_xstp   = tsp->t_font.f_bsiz.s_x;
	tsp->t_t.t_dc.Genr[0].dc_ystp   = tsp->t_font.f_bsiz.s_y;
	tsp->t_t.t_dc.Genr[0].dc_ystp   = tsp->t_font.f_bsiz.s_y;
#ifdef SCA
	tsp->t_t.t_dc.dc_adj = tsp->t_font.f_bsiz.s_y - 1;
#else
	tsp->t_t.t_dc.dc_adj = tsp->t_font.f_bsiz.s_y;
#endif	
	tsp->t_t.t_dc.Dsp.dc_gen = 0;
	tsp->t_t.t_dc.prnprt = winp->wd_tflgs;	/* Hard Copy device #, /dev/ttyXX */
	tsp->t_t.t_dc.flag = 0;
	tsp->t_t.t_dc.size = DC_WRKSZ;		/* inital wrk area size */
	if (m_alloc((long)DC_WRKSZ, MR_DOS, tsp->t_wn) == NULL) {
		dc2close(tsp);
	}
	else {
		v_pdraw(tsp->t_wn);
		init(tsp);
		v_edraw();
	}
}


/*eject*/
dc2creat(lu, tsp, wdp)
Register int			lu;
Register struct wtermin		*tsp;
Register struct windat		*wdp;
{
#ifdef LOG
{
	extern char *mktemp();
	register char *s;
       	s = mktemp( "/tmp/dc2XXXXXX");
	logfd = creat(s, 0666);
	sprintf(logbuf, "Create lu %d\n", lu);
	logdump("M", logbuf);
}
#endif
	wdp->wd_wbcol = ts_mapcol(lu, wdp->wd_wbcol);
	wdp->wd_wfcol = ts_mapcol(lu, wdp->wd_wfcol);
	wdp->wd_imsk  = ts_mapcol(lu, wdp->wd_imsk);
	wdp->wd_flags &= ~(W_STEXT | W_CURON);
	return(0);
}



dc2crfail(lu)
int		lu;
{
	return;
}

dc2close(tsp)
struct wtermin	*tsp;
{
#ifdef LOG
	logdump("M", "Close");
	close(logfd);
	logfd = -1;
#endif	
	free_all(tsp);
	m_free(MR_DOS, tsp->t_wn);	/* free Datacolor Operative String */
}


/*eject*/
dc2kybrd(tsp, str, len, kflg)
Register struct wtermin		*tsp;
Register byte 			*str;
Register int    		len;
Register int			kflg;	/* NO DIAB keyboard, YES other (=MODO) */
{
/* str: keyboard characters, len: number of characters
*
*  if special keyboard character - interpret keyboard character
*  else	if accepted character save in keyboard buffer
*  else do nothing
*/
	 int		x, y;		/* mouse coordinates */
Register byte		tmp;		/* line has been moved flag & tmp var. */
	 byte		*bp;
Register struct curve	*p;
	 struct curve	*dc_findcurve();

	v_pdraw(tsp->t_wn);		/* prepare window for draw */
	for ( ;len > 0; len--, str++) {
		if (kflg == NO && (bp = ts_fnkey(tsp, (int)(*str), &x)) != NULL) {
			v_edraw();
			ts_putchrs(tsp, bp, x);
			v_pdraw(tsp->t_wn);
			continue;
		}
		tmp = FALSE;
		if ((p = (struct curve *)m_find(MR_TREND, tsp->t_wn)) != NULL) {
			do {
				if ((p->flag & TR_RULEMASK) == TR_RULEMASK) {
					if (p->lin.mpx == *str) {
						move_lin(tsp, p, 1);
						tmp = TRUE;
					}
					else if (p->lin.mnx == *str) {
						move_lin(tsp, p, -1);
						tmp = TRUE;
					}
				}
			} while ((p = (struct curve *)m_fnext((char *)p)) != NULL);
			if (tmp) {
				continue;	/* Not output char ! */
			}
		}
		/*
		** Save keyboard char in tmp
		*/
		tmp = *str;
		/*
		** Test if Hardcopy command.
		*/
		if (tsp->t_t.t_dc.flag & DC_DEFKEY) {
			if (tsp->t_t.t_dc.docopy == tmp) {
				v_edraw();
				dc2dump(tsp, NULL, 0);
				v_pdraw(tsp->t_wn);
				continue;
			}
		}
		if (cursor_cmd(tsp, tmp) > 0) {
			continue;
		}
		if (tmp == 010) {
			dc_backspace(tsp);
			continue;
		}
		if (tmp == 030) {
			dc_cancel(tsp);
			continue;
		}
		if (tsp->t_t.t_dc.Term == 0) {
			v_edraw();
			ts_putchrs(tsp, str, 1);	/* No Buff */
			v_pdraw(tsp->t_wn);
			continue;
		}
		if (!(tsp->t_t.t_dc.flag & DC_KBREADY)) {
			break;				/* Skip characters */
		}
#ifdef MODO
		/*
		 * Dirty fix to avoid greater BUG in the keyboard handling.
		 * DC_KBDREADY should only avoid echo and input field rect.
		 * Now it will skipp all input characters. The problem was
		 * 'solved' with the KBDMOD fix which never clear the 
		 * DC_KBDREADY flag.
		 */
		if(tmp == 043 || tmp == 044 ){
			continue;
		}
#endif
		switch (tsp->t_t.t_dc.Term) {		/* which terminalmode?	*/
		case 1:
			if (tmp >= '+' && tmp <= '9' && tmp != '/') {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp); 
			}
			break;
		case 2:
			if (tmp >= 040 && tmp <= 077) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 3:
			if (tmp >= 040 && tmp <= 0137) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 4:
			if (tmp >= 040 && tmp <= 0177) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 5:
			if (tmp >= 040 && tmp <= 0237) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 6:
			if (tmp >= 040 && tmp <= 0277) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 7:
			if (tmp >= 040 && tmp <= 0337) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 8:
			if (tmp >= 040 && tmp <= 0377) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 9:
			if (tmp != 015) {
				putbuffer(tsp, tmp);
			}
			else {
				output(tsp, tmp);
			}
			break;
		case 10:
			putbuffer(tsp, tmp);
			break;
		}
	}	/* end for ( ) */
	v_edraw();
	return;
}


/*eject*/
/*
** Test if move cursor command, returns 1 if OK else -1
*/
static int
cursor_cmd(tsp, ch)
Register struct wtermin	*tsp;
Register char		ch;
{
Register int	stp;
	 int	x, y;

	if (tsp->t_t.t_dc.flag & DC_CURON) {
		v_gmouse(&x, &y);
		stp = tsp->t_t.t_dc.curstp;
		switch (ch) {
		case 1:				/* cursor up 1 pixel	*/
			y += stp;
			break;
		case 2:				/* cursor up and right	*/
			x += stp;
			y += stp;
			break;
		case 3:				/* cursor right		*/
			x += stp;
			break;
		case 4:				/* cursor down and right*/
			x += stp;
			y -= stp;
			break;
		case 5:				/* cursor down		*/
			y -= stp;
			break;
		case 6:				/* cursor down and left	*/
			x -= stp;
			y -= stp;
			break;
		case 025:			/* cursor left		*/
			x -= stp;
			break;
		case 026:			/* cursor up and left	*/
			x -= stp;
			y += stp;
			break;
		case 036:			/* cursor home		*/
			x = 0;
			y = 0;
			break;
		default:
			return(-1);
			break;
		}
		ts_mvmous(tsp, x, y);
		return(1);
	}
	return(-1);
}


/*eject*/
static
move_lin(tsp, p, dir)
struct wtermin	*tsp;
struct curve	*p;	/* pointer to curve structure */
int		dir;	/* direction(+, -) and movement size */
{
	byte		lin[3];		/* String to light up line */
	short		i;		/* Temp var */

	if ((i = p->lin.linpos + dir) < 0 || i > p->datapoints) {
		return;		/* Outside defined space */
	}
	i = p->lin.linpos + dir;
	dc_unlin(tsp, p);
	lin[0] = p->nr;
	lin[1] = i & 0xff;
	lin[2] = (i >>8) & 0xff;
	dc_lin(tsp, lin, p);
	return;
}


/*eject*/
static
dc_backspace(tsp)
Register struct wtermin		*tsp;
{
int	tmp;

	if (tsp->t_t.t_dc.flag & DC_KBREADY && tsp->t_t.t_dc.Kbc.nrbyte > 0) {
		tmp = tsp->t_t.t_dc.flag;
		set_gen(tsp, tsp->t_t.t_dc.Kbc.gen);
		tsp->t_t.t_dc.flag = tmp;
		direction(tsp, 0);
#ifdef SCA
		tsp->t_t.t_dc.Kbc.dc_pos.p_x -= 12; /*Dirty fix*/
#else
		tsp->t_t.t_dc.Kbc.dc_pos.p_x -= tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Kbc.gen].dc_xstp;
#endif
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
		v_swrit((byte *)" ", 1);
		tsp->t_t.t_dc.Kbc.nrbyte--;
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
	}
}


/*eject*/
static
dc_cancel(tsp)
Register struct wtermin		*tsp;
{
Register int	x;
Register int	tmp;

	if (tsp->t_t.t_dc.flag & DC_KBREADY && tsp->t_t.t_dc.Kbc.nrbyte > 0) {
 		x = tsp->t_t.t_dc.flag;
		set_gen(tsp, tsp->t_t.t_dc.Kbc.gen);
		tsp->t_t.t_dc.flag = x;
		direction(tsp, 0);
#ifdef SCA
		set_stp(tsp, 0, 12, 0); /*Dirty fix!!!!*/
#else
		set_stp(tsp, 0, tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Kbc.gen].dc_xstp, 0);
#endif
		x = tsp->t_t.t_dc.Kbc.nrbyte;
#ifdef SCA
		tsp->t_t.t_dc.Kbc.dc_pos.p_x -= x * 12;
#else
		tsp->t_t.t_dc.Kbc.dc_pos.p_x -= x * tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Kbc.gen].dc_xstp;
#endif
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
		v_swrit((unsigned char *)("                                         "), x);
		tsp->t_t.t_dc.Kbc.nrbyte = 0;
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
	}
}


/*eject*/
static
set_keyb(tsp, str, len)
struct wtermin	*tsp;
Register byte	*str;
int		len;
{
/*
*  set keyboard parameters
*/
Register int	x, y;	/* Echo position */
Register int	gen, tmp;	/* Temp var */
Register int	lu;

	str++;
	tmp = *str++ - 040;
#if 0 /*def SCA*/
{
	char tmpbuf[160];
	sprintf(tmpbuf, "echo setkb %d >/dev/console", tmp);
	system(tmpbuf);
}
#endif
	switch (tmp) {
	case KBMODE:
		tsp->t_t.t_dc.Term = *str - 040;
#if 0 /*def SCA*/
{
	char tmpbuf[160];
	sprintf(tmpbuf, "echo KBMODE %d >/dev/console", tsp->t_t.t_dc.Term);
	system(tmpbuf);
}
#endif
		return(3);
	case KBECHO:
	case KBRECT:
		if (len < 9) {
			return(0);
		}
		x = get_2(str);
		y = get_2(str+2);
		str += 4;
		if ((tsp->t_t.t_dc.Kbc.bufsz = *str++ - 040) > 40) {
			tsp->t_t.t_dc.Kbc.bufsz = 40;
		}
#if 0 /*def SCA */
{
	char tmpbuf[160];
	sprintf(tmpbuf, "echo bufsz %d >/dev/console", tsp->t_t.t_dc.Kbc.bufsz);
	system(tmpbuf);
}
#endif
		tsp->t_t.t_dc.Kbc.bcol  = ((*str - 040) >>4) & 0x0f;
		tsp->t_t.t_dc.Kbc.fcol  = *str++ & 0x0f;
		tsp->t_t.t_dc.Kbc.xscl = *str & 017;
		tsp->t_t.t_dc.Kbc.yscl = ((*str++ - 040) >>4) & 0x0f;

#ifdef SCA
		gen = 1;
#else
		gen = 0;
#endif		
		if (tsp->t_t.t_dc.Kbc.xscl > 1 || tsp->t_t.t_dc.Kbc.yscl > 1) {
		   	if (!(tsp->t_t.t_dc.flag & DC_SFNLD)) {
		   		dc_loadfn(tsp);
		   	}
		   	gen = get_sclfont(tsp, tsp->t_t.t_dc.Kbc.xscl, tsp->t_t.t_dc.Kbc.yscl, gen);
		}
		tsp->t_t.t_dc.Kbc.gen  = gen;
		x = x_magnify(tsp, x);
		y = y_magnify(tsp, y);
#ifdef SCA
		y -= tsp->t_t.t_dc.Genr[gen].dc_ystp - 1;
#else
		y -= tsp->t_t.t_dc.Genr[gen].dc_ystp;
#endif
		tsp->t_t.t_dc.Kbc.dc_pos.p_x = x;
		tsp->t_t.t_dc.Kbc.dc_pos.p_y = y;
#ifdef KBDMOD
		tsp->t_t.t_dc.Kbc.dc_savpos = tsp->t_t.t_dc.Kbc.dc_pos;
#endif /* KBDMOD */

		tsp->t_t.t_dc.Kbc.nrbyte = 0;
		lu = G_wtowt[tsp->t_wn];
		v_symcol(ts_mapcol(lu, tsp->t_t.t_dc.Kbc.bcol),
			 ts_mapcol(lu, tsp->t_t.t_dc.Kbc.fcol));
		if (tmp == KBECHO) {
			v_mvscur(x, y);
			tsp->t_t.t_dc.flag |= DC_KBREADY;
			return(9);
		}
		else if (len < 12) {
			return(0);
		}
		else {
			v_sfcolr(ts_mapcol(lu, *(str+2) - 040));	/* colrect */
			v_mvscur(x, y);
			y += tsp->t_t.t_dc.Genr[gen].dc_ystp;
			tmp = y - (*(str+1) - 040) * 2;
			if (tsp->t_t.t_dc.flag & DC_MY256) {
				tmp *= 2;
			}
			v_fill(x, y, x - 1 + (*str - 040) * 2, tmp - 1);
			v_rect(x - 1, y + 1, x + (*str - 040) * 2, tmp);
			v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
			tsp->t_t.t_dc.flag |= DC_KBREADY;
			return(12);
		}
		break;
	}
}


/*eject*/
static
putbuffer(tsp, ch)
Register struct wtermin		*tsp;
byte				ch;
{
/*
**  echo character on display, put character in buffer and
**  if buffer full check terminate mode and write to host
*/
	 int	x, y;
Register int	nrc;

#if 0 /* def SCA */
#endif	
	if ((nrc = tsp->t_t.t_dc.Kbc.nrbyte) < tsp->t_t.t_dc.Kbc.bufsz) {
		tsp->t_t.t_dc.Kbc.kbdbuf[nrc] = ch;
		nrc++;
		tsp->t_t.t_dc.Kbc.nrbyte = nrc;
		x = tsp->t_t.t_dc.flag;
		set_gen(tsp, tsp->t_t.t_dc.Kbc.gen);
		tsp->t_t.t_dc.flag = x;
		direction(tsp, 0);
#ifdef SCA
		set_stp(tsp, 0, 12, 0); /* Dirty fix !!!!*/
#else
		set_stp(tsp, 0, tsp->t_t.t_dc.Genr[tsp->t_t.t_dc.Kbc.gen].dc_xstp, 0);
#endif
		v_swrit(&ch, 1);
		v_gscur(&x, &y);
		tsp->t_t.t_dc.Kbc.dc_pos.p_x = x;
		tsp->t_t.t_dc.Kbc.dc_pos.p_y = y;
#ifdef SCA
		if(nrc >= tsp->t_t.t_dc.Kbc.bufsz){
			ch = 0x80;
			goto sca_term;
		}
#endif
	}
	else {				/*  buffer full termination	*/
sca_term:
#ifdef KBDMOD
		tsp->t_t.t_dc.Kbc.nrbyte = 0;
		tsp->t_t.t_dc.Kbc.dc_pos = tsp->t_t.t_dc.Kbc.dc_savpos;
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
#else /* not KBDMOD */
		tsp->t_t.t_dc.flag &= ~DC_KBREADY;
#endif /* KBDMOD */
		if (tsp->t_t.t_dc.flag & DC_MSPEC) {
			tsp->t_t.t_dc.Kbc.kbdbuf[nrc++] = /*(ch & 077) +*/ 040;
			tsp->t_t.t_dc.Kbc.kbdbuf[nrc++] = /*(((ch >>6) & 0x03) + 1) | 0100*/ 0x45;
			tsp->t_t.t_dc.Kbc.kbdbuf[nrc++] = 015;
		}
		else if (tsp->t_t.t_dc.flag & DC_MCR) {
			tsp->t_t.t_dc.Kbc.kbdbuf[nrc++] = 015;
		}
		v_edraw();
		ts_putchrs(tsp, &tsp->t_t.t_dc.Kbc.kbdbuf[0], nrc);
		v_pdraw(tsp->t_wn);
	}
}


/*eject*/
static
output(tsp, ch)
Register struct wtermin		*tsp;
Register byte			ch;
{
/*
**  Check terminate mode and write characters to host
**  p = pointer to output buf, nrc = number of char's in p
*/
Register byte		*p;
Register int		nrc;

#if 0 /* def SCA */
	char tmpbuf[160];
	
	sprintf(tmpbuf, "echo output: nrc %d buf %d >/dev/console", tsp->t_t.t_dc.Kbc.nrbyte, tsp->t_t.t_dc.Kbc.bufsz);
	system(tmpbuf);
#endif	
#ifdef MODO
	if ((nrc = tsp->t_t.t_dc.Kbc.nrbyte) < 0) {
		nrc = 0;
	}
#ifdef KBDMOD
	tsp->t_t.t_dc.Kbc.nrbyte = 0;
	tsp->t_t.t_dc.Kbc.dc_pos = tsp->t_t.t_dc.Kbc.dc_savpos;
	v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
#else
	tsp->t_t.t_dc.flag &= ~DC_KBREADY;
#endif
	p = tsp->t_t.t_dc.Kbc.kbdbuf;
#else
	tsp->t_t.t_dc.flag &= ~DC_KBREADY;
	p = tsp->t_t.t_dc.Kbc.kbdbuf;
	if ((nrc = tsp->t_t.t_dc.Kbc.nrbyte) < 0) {
		nrc = 0;
	}
#endif
	if (tsp->t_t.t_dc.flag & DC_MSPEC) {
		*(p + nrc++) = (ch & 077) + 040;
		*(p + nrc++) = (((ch >>6) & 0x03) + 1) | 0100;
		*(p + nrc++) = 015;
	}
	else if (nrc > 0 && tsp->t_t.t_dc.flag & DC_MCR) {
		*(p + nrc++) = 015;
	}
	else {
		*(p + nrc++) = ch;
	}
	v_edraw();
	ts_putchrs(tsp, p, nrc);
	v_pdraw(tsp->t_wn);
	tsp->t_t.t_dc.Kbc.nrbyte = 0;
	return;
}


/*eject*/
static int
dc_trendcmd(tsp, str, len)
Register struct wtermin		*tsp;
Register byte			*str;
Register int			len;
{
/*
** Before processing string make sure all parameters are present,
** if not return ZERO, else return # byte's used.
*/
	Register struct curve	*p;
	struct curve		*dc_findcurve();

	if (len < 3) {
		return(0);
	}
	str += 2;
	p = dc_findcurve(tsp, *str);
	switch (*(str - 1)) {
	case CURVDEF:
#ifdef SCA
		if (len < 13) {
			return(0);
		}
		dc_curvdef(tsp, str, p);
		return(13);
#else
		if (len < 15) {
			return(0);
		}
		dc_curvdef(tsp, str, p);
		return(15);
#endif
	case CURVDAT:
		if (len < 4 || len < (*(str+1) * 2 + 4)) {
			return(0);
		}
		dc_curvdat(str, p, (int)*(str+1));
		return(*(str+1) * 2 + 4);
	case DRWCURV:
		dc_drawcurve(tsp, str, p);
		return(3);
	case UPDATE:
		if (len < 5) {
			return(0);
		}
		dc_update(str, p);
		return(5);
	case RMCURV:
		dc_remove(tsp, str, p);
		return(3);
	case SHIFT:
		if (len < 4) {
			return(0);
		}
		dc_shiftcurve(str, p);
		return(4);
	case LINDEF:
		if (len < 18) {
			return(0);
		}
		dc_deflin(tsp, str, p);
		return(18);
	case LIN:
		if (len < 5) {
			return(0);
		}
		if(p != NULL && (p->flag & TR_RULEDEF)){
			p->flag |= TR_RULEON;	/* Turn on ruler again */
		}
		dc_lin(tsp, str, p);
		return(5);
	case REPORT:
		dc_report(tsp, str, p);
		return(3);
	case UNLIN:
		dc_unlin(tsp, p);
#if 0  /*ndef SCA - modo also */
	/* Bug by PM !!!!*/
		if(p != NULL){		/* PM 890913 */
			p->flag &= ~TR_RULEDEF;
		}
#else
		if(p != NULL){
			p->flag &= ~TR_RULEON;	/* Switch of ruler */
		}
#endif
		return(3);
	case CURVDAT2:		/* # data = 2 * *(str+1) */
		if (len < 4 || len < (*(str+1) * 4 + 4)) {
			return(0);
		}
		dc_curvdat(str, p, (int)(*(str+1) * 2));
		return(*(str+1) * 4 + 4);
	case LIN2:
		if (len < 11 || len < (11 + *(str+8))) {
			return(0);
		}
		if(p != NULL && (p->flag & TR_RULEDEF)){
			p->flag |= TR_RULEON;	/* Turn on ruler again */
		}
		dc_lin2(tsp, str, p);
		return(11 + *(str+8));
	default:
		return(1);	/* ERROR, Not command: skip */
	}
}


/*eject*/
static struct curve *
dc_findcurve(tsp, nr)
Register struct wtermin	*tsp;
Register byte	nr;
{
	Register struct curve	*p;

	if ((p = (struct curve *)m_find(MR_TREND, tsp->t_wn)) != NULL) {
		while (p->nr != nr && (p = (struct curve *)(m_fnext((char *)(p)))) != NULL) {
			;
		}
	}
	return(p);
}


/*eject*/
static
dc_curvdef(tsp, str, p)
Register struct wtermin	*tsp;
Register byte		*str;
Register struct curve	*p;
{
/*
** Allocate mem for curve defintions and data storage (curve data and displayed data).
** initiate curve defs.
*/
Register byte		*tmp;

	if (p != NULL) {
		m_free1((char *)(p));
	}
	if ((tmp = (byte *)m_alloc((long)(sizeof(struct curve) + (*(str+1) * 8)), MR_TREND, tsp->t_wn)) != NULL) {
		p = (struct curve *)tmp;
		p->nr         = *str++;
		p->datapoints = *str++ * 2;
		p->maxheight  = *str++ * 2;
		p->xorigo     = *str++;
		p->xorigo    += *str++ <<8;
		p->yorigo     = *str++;
		p->yorigo    += *str++ <<8;
		p->bcol       = (*str >>4) & 0x0f;
		p->col1       = *str++ & 0x0f;
		p->col2       = *str++ & 0x0f;
		p->pixels     = *str++;
		p->shift      = *str & 0x0f;
		p->dir        = (*str++ >>4) & 0x0f;
#ifdef SCA
		p->col3       = 0;
		p->col4       = 0;
#else
		p->col3       = *str++ & 0x0f;
		p->col4       = *str & 0x0f;
#endif		
		p->flag       = 0;
		p->data.updatepos = 0;
		p->data.nrdisp  = 0;
	}
}


/*eject*/
/*
**  Put data in buffer.
*/
static
dc_curvdat(str, p, i)
Register byte		*str;
Register struct curve	*p;
Register int		i;	/* # data to copy */
{
	Register word	*d;

	if (p != NULL) {
		str += 2;
		if (i > p->datapoints) {
			i = p->datapoints;	/* Not more than there is space */
		}
		p->data.updatepos = i;
		d = (word *)(&p->nr + sizeof(struct curve));
		for ( ; i > 0; i--) {
			*d++ = *str + (*(str+1) <<8);
			str += 2;
		}
	}
	return;
}


/*eject*/
static
dc_drawcurve(tsp, str, p)
Register struct wtermin	*tsp;
Register byte		*str;
Register struct curve	*p;
{
	Register word	*d1;		/* pointer to data output. */
	Register word	*d2;		/* pointer to output copy. */
	Register short	i;		/* loop var. */
#if 1 /*def SCA - modo also */
	unsigned char lin[3];
#endif	

	if (p != NULL) {
		d1 = (word *)(&p->nr + sizeof(struct curve));	/* Data output. */
		d2 = d1 + p->datapoints;			/* Copy of output. */
		for (i = p->data.updatepos; i > 0; i--) {
			*d2++ = *d1++;
		}
		dc_plot(tsp, p, TRUE);
		p->flag |= TR_RULEDAT;			/* the curve is drawn */
		p->data.nrdisp = p->data.updatepos;	/* Save num dots displayed */
#if 1 /*def SCA - modo also */
		lin[0] = p->nr;
		lin[1] = p->lin.linpos & 0xff;
		lin[2] = (p->lin.linpos >>8) & 0xff;
		dc_lin(tsp, lin ,p);	/* update ruler value after plot */
#endif		
	}
	return;
}


/*eject*/
/*
**  Update curve with new datapoint.
*/
static
dc_update(str, p)
Register byte		*str;
Register struct curve	*p;
{
Register word		tmp;

	if (p == NULL || (p->data.updatepos >= p->datapoints)) {
		return;
	}
	tmp = *(str + 1);
	tmp += *(str + 2) <<8;
	*((word *)(&p->nr + sizeof(struct curve)) + p->data.updatepos) = tmp;
	(p->data.updatepos)++;
	return;
}


/*eject*/
/*
** Remove curve from display.
*/
static
dc_remove(tsp, str, p)
Register struct wtermin	*tsp;
Register byte		*str;
Register struct curve	*p;
{
Register int		lu;

	if (p != NULL) {
		lu = G_wtowt[tsp->t_wn];
		v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_bgcol));
		dc_plot(tsp, p, FALSE);
		v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
		dc_unlin(tsp, p);
		p->flag &= ~TR_RULEDAT;	/* the curve is not valid */
	}
	return;
}


/*eject*/
/*
** Shift data in datastring.
*/
static
dc_shiftcurve(str, p)
Register byte		*str;
Register struct curve	*p;
{
	Register short	i;
	Register word	*d1, *d2;

	if (p != NULL) {
		str++;
		if ((i = p->data.updatepos - *str) <= 0) {
			p->data.updatepos = 0;
			return;
		}
		p->data.updatepos = i;
		d1 = (word *)(&p->nr + sizeof(struct curve));	/* copy to */
		d2 = d1 + *str;					/* copy from */
		for ( ; i > 0; i--) {
			*d1++ = *d2++;
		}
	}
	return;
}


/*eject*/
static
dc_deflin(tsp, str, p)
Register struct wtermin		*tsp;
Register byte		*str;
Register struct curve	*p;
{
Register int	tmp;

	if (p == NULL) {
		return;
	}
	str++;
	p->lin.lbgcol  = *str & 0x0f;
	p->lin.lfgcol  = (*str++ >>4) & 0x0f;
	p->lin.mpx     = *str++;
	p->lin.mnx     = *str++;
	p->lin.xd      = *str++ & 0x0ff;
	p->lin.xd     += *str++ <<8;
	p->lin.yd      = *str++ & 0x0ff;
	p->lin.yd     += *str++ <<8;
	p->lin.dbgcol  = *str & 0x0f;
	p->lin.dfgcol  = (*str++ >>4) & 0x0f;
	p->lin.nrdec   = *str & 0x0f;
	p->lin.fw      = (*str++ >>4) & 0x0f;
	p->lin.xscl    = *str & 0x0f;
	p->lin.yscl    = (*str++ >>4) & 0x0f;
	p->lin.stp     = *str & 0x0f;
	p->lin.gen     = (*str++ >>4) & 0x0f;
	p->lin.slope   = *str++ & 0x0ff;
	p->lin.slope  += *str++ <<8;
	p->lin.intcpt  = *str++ & 0x0ff;
	p->lin.intcpt += *str <<8;
	p->flag       |= (TR_RULEDEF);

	if (p->lin.nrdec >= p->lin.fw) {
		/*
		** Field width always greater than number of decimals
		*/
		p->lin.nrdec = p->lin.fw - 1;
	}
	p->lin.xd = x_magnify(tsp, p->lin.xd);
	p->lin.yd = y_magnify(tsp, p->lin.yd);
	if (p->lin.gen < 0 || p->lin.gen > 3) {
		p->lin.gen = 0;
	}
#ifdef SCA
	if (p->lin.gen == 0 && (p->lin.xscl > 1 || p->lin.yscl > 1)) {
#else
	if (p->lin.gen == 0 && (p->lin.xscl > 1 || p->lin.yscl > 1)) {
#endif
		p->lin.gen = get_sclfont(tsp, p->lin.xscl, p->lin.yscl, p->lin.gen);
	}
	if ((tmp = tsp->t_t.t_dc.Genr[p->lin.gen].dc_xstp) > p->lin.stp) {
		p->lin.stp = tmp;
	}
	p->lin.yd -= tsp->t_t.t_dc.Genr[p->lin.gen].dc_ystp;	/* Adjust char pos */
	return;
}



/*eject*/
#define	CPSIZE	20		/* character output buffer size */

static
dc_lin(tsp, str, p)
Register struct wtermin	*tsp;
Register byte		*str;
Register struct curve	*p;
{
	Register int		x, sign;
	Register int		val;	/* 14 bit displayed value */
	Register byte		*tmp;
	byte			cp[CPSIZE];
	Register int		lu;
	Register int 		flg;

	if (p == NULL || ((p->flag & TR_RULEMASK) != TR_RULEMASK)) {
		return;
	}
	str++;
	lu = G_wtowt[tsp->t_wn];
	v_sccmp(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_bgcol));
	v_sopmod(WD_OCEQ);		/* draw only on background pixels */
	v_sfcolr(ts_mapcol(lu, p->lin.lfgcol));
	/*
	** save current pos
	*/
	if ((p->lin.linpos = *str + (*(str + 1) <<8)) >= p->datapoints) {
		p->lin.linpos = p->datapoints - 1;
	}
	else if (p->lin.linpos < 0) {
		p->lin.linpos = 0;
	}
	str += 2;
	dc_dolin(tsp, p);
	v_sopmod(WD_ORPL);			/* restore original op.mod */
	/*
	** display digital value.
	*/
	v_symcol(ts_mapcol(lu, p->lin.dbgcol), ts_mapcol(lu, p->lin.dfgcol));
	v_mvscur(p->lin.xd, p->lin.yd);
	val = tsp->t_t.t_dc.flag;
	set_gen(tsp, p->lin.gen);
	tsp->t_t.t_dc.flag = val;
	direction(tsp, 0);
	set_stp(tsp, 0, p->lin.stp, 0);

	tmp = &cp[CPSIZE - 1];
	sign = FALSE;
	val = *((word *)(&p->nr + sizeof(struct curve)) + p->datapoints + p->lin.linpos);
	if ((p->lin.linpos >= p->data.nrdisp) || !(val & 0x0c000)) {	/* changed > to >= /PAn */
		/*
		** Ruler points outside curve or invalid data,
		** clear digital value.
		*/
		for (x = p->lin.fw; x > 0; x--) {
			*--tmp = ' ';
		}
	}
	else {
		if ((val &= 0x03fff) > 8191) {
			val -= 16384;		/* Sign extend */
		}
		if ((val = ((val + p->lin.intcpt) * p->lin.slope) / 1024) < 0) {
			val = -val;		/* Save positiv value and */
			sign = TRUE;		/* set sign flag */
		}

		x = 0;
		flg = YES;
#ifdef SCA
		if(p->lin.nrdec == 0){ /* implemet bug and avoid print of 00 for value 0 */
			*--tmp = ' ';
			x++;
		}
#endif
		do {
			x++;
			*--tmp = val % 10 + '0';
			if (x == p->lin.nrdec) {
				*--tmp = '.';
				x++;
			}
			if (x > p->lin.fw) {	/* tst field width */
				tmp = &cp[CPSIZE - 1];
				for (x = 0; x < p->lin.fw; x++) {
					*--tmp = '*';		/* fill up with '*' */
				}
				sign = FALSE;
				flg = NO;
				break;
			}
		} while ((val /= 10) > 0);

		if (flg) {
			while (x <= (p->lin.nrdec + 1)) {
				*--tmp = '0';
				x++;
				if (x == p->lin.nrdec) {
					*--tmp = '.';
					x++;
				}
			}
			if (sign) {
				*--tmp = '-';
				x++;
			}
			while (x < p->lin.fw) {
				*--tmp = ' ';		/* fill up with spaces */
				x++;
			}
		}
	}
	v_swrit(tmp, p->lin.fw);
	/*
	** Time string defined - clear it !
	*/
	if (p->flag & TR_TIMESTR) {
		v_mvscur(p->lin.xt, p->lin.yt);
		v_swrit((byte *)"                    ", p->lin.lt);
	}

	v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
	if (tsp->t_t.t_dc.flag & DC_KBREADY) {
		v_symcol(ts_mapcol(lu, tsp->t_t.t_dc.Kbc.bcol), ts_mapcol(lu, tsp->t_t.t_dc.Kbc.fcol));
		v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
	}
	return;
}

#undef	CPSIZE


/*eject*/
/*
**  Report ruler position to host.
*/
static
dc_report(tsp, str, p)
Register struct wtermin	*tsp;
Register byte		*str;
Register struct curve	*p;
{
	byte	outbuf[7];
	Register byte	*tmp;

	tmp = outbuf;
#ifdef SCA
	if (p != NULL && ((p->flag & TR_RULEMASK) == TR_RULEMASK)) {
		*tmp++ = (p->lin.linpos & 077) + 040;
		*tmp++ = ((p->lin.linpos >>6) & 077) + 040;
	}
	else {
		/*
		** No RULER defined, answer with position 1.
		*/
		*tmp++ = 041;
		*tmp++ = 040;
	}
	if (tsp->t_t.t_dc.flag & DC_MSPEC) {
		*tmp++ = 041;
		*tmp++ = 0100;			/* special mode */
		*tmp++ = 015;
	}
	else if (tsp->t_t.t_dc.flag & DC_MCR) {
		*tmp++ = 015;			/* CR mode */
	}
#else	
	*tmp++ = '\250';			/* SubCode */
	if (p != NULL && ((p->flag & TR_RULEMASK) == TR_RULEMASK)) {
		*tmp++ = (p->lin.linpos & 077) + 040;
		*tmp++ = ((p->lin.linpos >>6) & 077) + 040;
	}
	else {
		/*
		** No RULER defined, answer with position 1.
		*/
		*tmp++ = 041;
		*tmp++ = 040;
	}
	if (tsp->t_t.t_dc.flag & DC_MSPEC) {
		*tmp++ = 041;
		*tmp++ = 0100;			/* special mode */
		*tmp++ = 015;
	}
	else if (tsp->t_t.t_dc.flag & DC_MCR) {
		*tmp++ = 015;			/* CR mode */
	}
#endif	
	v_edraw();
	ts_putchrs(tsp, outbuf, (int)(tmp - outbuf));
	v_pdraw(tsp->t_wn);
	return;
}


/*eject*/
/*
** Remove ruler from display.
*/
static
dc_unlin(tsp, p)
Register struct wtermin	*tsp;
Register struct curve	*p;
{
Register int	x;
Register int	lu;

	if (p != NULL && ((p->flag & TR_RULEMASK) == TR_RULEMASK)) {
		lu = G_wtowt[tsp->t_wn];
		v_sccmp(ts_mapcol(lu, p->lin.lfgcol));
		v_sopmod(WD_OCEQ);
		v_sfcolr(ts_mapcol(lu, p->lin.lbgcol));
		dc_dolin(tsp, p);
		v_sopmod(WD_ORPL);
		v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
	}
	return;
}

/*eject*/
static
dc_lin2(tsp, str, p)
Register struct wtermin	*tsp;
Register byte		*str;
Register struct curve	*p;
{
	Register pix_d	x, y;
	Register int	lu;

	if (p != NULL && ((p->flag & TR_RULEMASK) == TR_RULEMASK)) {
		dc_lin(tsp, str, p);
		/*
		** Now display time string
		*/
		x = tsp->t_t.t_dc.flag;
		set_gen(tsp, p->lin.gen);
		tsp->t_t.t_dc.flag = x;
		direction(tsp, 0);
		set_stp(tsp, 0, p->lin.stp, 0);
		str += 3;
		x = *str++;
		x += *str++ <<8;
		y = *str++;
		y += *str++ <<8;
		x = x_magnify(tsp, x);
		y = y_magnify(tsp, y) - tsp->t_t.t_dc.dc_adj;
		v_mvscur(x, y);
		lu = G_wtowt[tsp->t_wn];
		v_symcol(ts_mapcol(lu, *str & 0x0f), ts_mapcol(lu, (*str >>4) & 0x0f));
		str++;
		p->lin.xt = x;		/* Save time string pos */
		p->lin.yt = y;
		if ((p->lin.lt = *str) > 20) {	/* Save time string len */
			p->lin.lt = 20;
		}
		p->flag |= TR_TIMESTR;
		v_swrit(str+1, *str);
		/*
		** Restore color and position
		*/
		if (tsp->t_t.t_dc.flag & DC_KBREADY) {
			v_symcol(ts_mapcol(lu, tsp->t_t.t_dc.Kbc.bcol), ts_mapcol(lu, tsp->t_t.t_dc.Kbc.fcol));
			v_mvscur(tsp->t_t.t_dc.Kbc.dc_pos.p_x, tsp->t_t.t_dc.Kbc.dc_pos.p_y);
		}
		return;
	}
}


/*eject*/
/*
**	Plot curve data
*/
static
dc_plot(tsp, p, flag)
Register struct wtermin		*tsp;
Register struct curve		*p;
Register int			flag;	/* if TRUE plot curve else remove curve */
{
Register word	*d1;		/* pointer to curve data. */
	 short	x, y;		/* x position, y position */
Register int	x_tmp, y_tmp;
Register short	xst, yst;	/* x start position, y start position */
Register int	i;		/* loop var. */
Register int	col;		/* number of current color in use */
Register int	lu;

	lu = G_wtowt[tsp->t_wn];
	if (flag) {
		i = p->data.updatepos - 1;
		d1 = (word *)(&p->nr + sizeof(struct curve));		/* Data output. */
		col = *d1 & 0xc000;		/* Remember color in use = bit 14,15 */
		v_sfcolr(ts_mapcol(lu, *(&p->col4 + ((col >>14) & 0x03))));	/* set color. */
	}
	else {
		i = p->data.nrdisp - 1;
		d1 = (word *)(&p->nr + sizeof(struct curve)) + p->datapoints;
		v_sfcolr(ts_mapcol(lu, p->bcol));	/* Use background color */
	}
	x = p->xorigo;
	y = p->yorigo;
	getcurvdot(p, *d1, &x, &y);	/* Set y start value */
	/*
	** Horizontal or Vertical curve ?
	*/
	if ((p->dir & 0x01) == 0) {
		yst = y_magnify(tsp, y);
		xst = x_magnify(tsp, p->xorigo);
		x = p->xorigo;
	}
	else {
		yst = y_magnify(tsp, p->yorigo);
		xst = x_magnify(tsp, x);
		y = p->yorigo;
	}

	for ( ; i > 0; i--) {
		if (flag) {
			/*
			** if colors in use tst and set color.
			*/
			if ((*d1 & 0xc000) != col) {
				col = *d1 & 0x0c000;
				v_sfcolr(ts_mapcol(lu, *(&p->col4 + ((col >>14) & 0x03))));
			}
		}
		d1++;
#ifdef SCA
		if(flag && ((*d1 & 0xc000) == 0 || col == 0)){ /* point not visabel */

/*			char tmpbuf[160];
			
			sprintf(tmpbuf, "echo invisable point x %d y %d > /dev/console", x, y);
			system(tmpbuf);*/
			getcurvdot(p, *d1, &x, &y);
			x_tmp = x_magnify(tsp, x);
			y_tmp = y_magnify(tsp, y);
			xst = x_tmp;
			yst = y_tmp;
			continue;
		}
#endif
		getcurvdot(p, *d1, &x, &y);

		x_tmp = x_magnify(tsp, x);
		y_tmp = y_magnify(tsp, y);
		v_line(xst, yst, x_tmp, y_tmp);
		xst = x_tmp;
		yst = y_tmp;
	}
	v_sfcolr(ts_mapcol(lu, tsp->t_t.t_dc.Dsp.dc_fgcol));
}


/*eject*/
/*
** Get "fixed" curvheight
*/
static
getcurvdot(p, d, xa, ya)
Register struct curve	*p;
Register word		d;
	 word		*xa, *ya;
{
Register word	x, y;

#ifdef SCA
	char tmpbuf[160];
	
	if (d & 0x02000) {
/*		sprintf(tmpbuf, "echo negative curve, d %x >/dev/console", d);
		system(tmpbuf); */
		/*
		** it is a negativ value (14 bit signed binary)
		*/
		y = 0;
	} /* print only 12 bit's */
	else if ((y = (d & 0x0fff) >> p->shift) > p->maxheight) {
		y = p->maxheight;
	}
#else		
	if (d & 0x2000) {
		/*
		** it is a negativ value (14 bit signed binary)
		*/
		y = 0;
	}
	else if ((y = (d & 0x3fff) >> p->shift) > p->maxheight) {
		y = p->maxheight;
	}
#endif		
	/*
	**	Test plot direction.
	*/
	switch (p->dir & 0x03) {
	case 0:		/* Horizontal right positiv */
		y += p->yorigo;
		x  = *xa + p->pixels;
		break;
	case 1:		/* Vertical down positiv */
		x = p->xorigo + y;
		y = *ya - p->pixels;
		break;
	case 2:		/* Horizontal left positiv */
		y += p->yorigo;
		x  = *xa - p->pixels;
		break;
	case 3:		/* Vertical up positiv */
		x = p->xorigo + y;
		y = *ya + p->pixels;
		break;
	}
	*xa = x;
	*ya = y;
	return;
}


/*eject*/
static
dc_dolin(tsp, p)
Register struct wtermin	*tsp;
Register struct curve	*p;
{
	Register int	x;
	Register int	y;
	Register int	pos;

	pos = p->lin.linpos * p->pixels;
	switch (p->dir) {
	case 0:
		x = x_magnify(tsp, p->xorigo + pos);
		v_line(x, y_magnify(tsp, p->yorigo), x, y_magnify(tsp, p->yorigo + p->maxheight));
		break;
	case 1:
		x = y_magnify(tsp, p->yorigo - pos);
		v_line(x_magnify(tsp, p->xorigo), x, x_magnify(tsp, p->xorigo + p->maxheight), x);
		break;
	case 2:
		x = x_magnify(tsp, p->xorigo - pos);
		v_line(x, y_magnify(tsp, p->yorigo), x, y_magnify(tsp, p->yorigo + p->maxheight));
		break;
	case 3:
		x = y_magnify(tsp, p->yorigo + pos);
		v_line(x_magnify(tsp, p->xorigo), x, x_magnify(tsp, p->xorigo + p->maxheight), x);
		break;
	}
}
