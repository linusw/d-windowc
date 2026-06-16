/* llib-lgcard */

/*
 * This file contains the LINT library for the graphic card support library.
 */

/* 1987-09-30, Diab Data AB */


/*LINTLIBRARY*/

#include	<vmehr1/grphcard.h>


int
gc_rdpar(fd, edp)
int		fd;
struct	extdata	*edp;
{ return(0); }

int
gc_addr(gcno, ap)
int		gcno;
struct	acrtcp	*ap;
{ return(0); }

int
gc_init(edp, paldp)
struct	 extdata *edp;
unsigned char	 *paldp;
{ return(0); }

gc_tpal(paldp)
unsigned char	*paldp;
{ return; }

gc_1pal(colno, red, grn, blu)
unsigned short	colno;
unsigned short	red;
unsigned short	grn;
unsigned short	blu;
{ return; }

gc_pan1(xo, yo, edp)
int		xo;
int		yo;
struct	extdata *edp;
{ return; }

gc_pan2(mx, my, edp)
int		mx;
int		my;
struct	extdata	*edp;
{ return; }

gc_cleds()
{ return; }
