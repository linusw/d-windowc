/* pal1col.c */

/*
 * This function changes one colour in the palette.
 */

/* 1986-06-16, Peter Andersson, Dataindustrier DIAB AB */


#include	"../h/defs.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

extern	struct	gcaddr	Gg_addr;


gc_1pal(colno, red, grn, blu)
Register unsigned short	colno;		/* colour number to change */
unsigned	  short	red;		/* red intensity */
unsigned	  short	grn;		/* green intensity */
unsigned	  short	blu;		/* blue intensity */
{
	Register struct	  gcaddr *gcp;		/* pointer to addresses */
	Register unsigned short	 val;		/* value read from port */

	gcp = &Gg_addr;
	val = INW(gcp->p_stat);
	if (val & S_MEMSZ) {
		if (colno >= 16) {
			return;
		}
	}
	if (colno < 256) {
		OUTW(colno, gcp->p_padr);
		OUTW(red, gcp->p_pdta);
		OUTW(grn, gcp->p_pdta);
		OUTW(blu, gcp->p_pdta);
	}

	return;
}	/* end of gc_1pal() */
