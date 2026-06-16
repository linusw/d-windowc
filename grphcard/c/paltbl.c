/* paltbl.c */

/*
 * This function sets up the palette using the supplied table.
 */

/* 1986-05-26, Peter Andersson, Dataindustrier DIAB AB */


#include	"../h/defs.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

extern	struct	gcaddr	Gg_addr;


gc_tpal(paldp)
Register unsigned char	*paldp;		/* pointer to palette data table */
{
	Register volatile unsigned short *pdta;	/* pointer to palette data register */
	Register	  unsigned short val;	/* value read from port */
	Register		   int	 i;	/* loop index */

	pdta = Gg_addr.p_pdta;
	i = 3 * 256;
	val = INW(Gg_addr.p_stat);
	if (val & S_MEMSZ) {
		i = 3 * 16;		/* only 16 colours */
	}
	OUTW(0, Gg_addr.p_padr);
	do {
		OUTW(*paldp++, pdta);
	} while (--i > 0);

	return;
}	/* end of gc_tpal() */
