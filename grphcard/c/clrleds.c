/* clrleds.c */

/*
 * This function unlights the green and read LED's on the graphic card.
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


gc_cleds()
{
	OUTW(0, Gg_addr.p_leds);
	return;
}	/* end of gc_cleds() */
