/* grinit.c */

/*
 * This function makes all the initializations of the graphic card.
 * The number of colours per pixel is returned (16 or 256).
 */

/* 1986-05-26, Peter Andersson, Dataindustrier DIAB AB */


#include	<grphcard.h>
#include	"../h/defs.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

extern	struct	gcaddr	Gg_addr;


int
gc_init(edp, paldp)
struct	 extdata *edp;		/* pointer to external parameters */
unsigned char	 *paldp;	/* pointer to data used to set up the palette */
{
	Register unsigned short	val;	/* value read from port */
	Register	  int	cols;	/* number of colours (16 or 256) */
	Register	  int	clrcol;	/* colour used to clear the frame buffer */

	/*
	 * Light the green LED and reset the graphic card.
	 */
	OUTW(L_GRN | L_RESET, Gg_addr.p_leds);
	OUTW(L_GRN, Gg_addr.p_leds);

	/*
	 * Find out if 16 or 256 colours per pixel.
	 */
	val = INW(Gg_addr.p_stat);
	if ((val & S_MEMSZ) == 0) {
		cols = 256;
		clrcol = 0;
	}
	else {
		cols = 16;
		clrcol = (240 << 8) | 240;
	}

	/*
	 * Initialize the Palette chip.
	 */
	palinit(cols);

	/*
	 * Set up the ACRTC.
	 */
	gc_acrtc(edp, clrcol);

	/*
	 * Initialize the palette.
	 */
	gc_tpal(paldp);

	return(cols);
}	/* end of gc_init() */



/*
 * Initialize the Palette chip.
 */

static
palinit(cols)
int	cols;		/* number of colours supported by the card */
{
	Register volatile unsigned short *padr;	/* address register address */
	Register volatile unsigned short *pcmd;	/* command register address */

	padr = Gg_addr.p_padr;
	pcmd = Gg_addr.p_pcmd;
	OUTW(PC_RMSK, padr);
	if (cols == 16) {
		OUTW(0x0f, pcmd);
	}
	else {
		OUTW(0xff, pcmd);
	}
	OUTW(PC_BMSK, padr);
	OUTW(0, pcmd);
	OUTW(PC_CREG, padr);
	OUTW(CR6, pcmd);

	return;
}	/* end of palinit() */
