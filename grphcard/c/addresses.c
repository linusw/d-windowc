/* addresses.c */

/*
 * This function maps in the I/O ports used to access the graphic card and
 * computes addresses to the different I/O ports.
 * It returns a non-zero value if it fails to map the I/O memory, otherwise
 * it returns zero.
 */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */


#include	<dnix/fcodes.h>
#include	<grphcard.h>
#include	"../h/defs.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


struct	gcaddr	Gg_addr;		/* structure to hold addresses */

int
gc_addr(gcno, ap)
int			gcno;	/* graphic card number */
Register struct	acrtcp	*ap;	/* where to put ACRTC addresses */
{
	Register unsigned short	 *wp;	/* pointer to I/O ports area */
	Register struct	  gcaddr *gcp;	/* pointer to internal address save area */
	struct	mapseg {
		struct {
			char	*lad;
			int	size;
		} ms_1;
		struct {
			char	*lad;
			int	size;
		} ms_2;
	} mapbuf;

	if (dnix(F_SEGP, &mapbuf, sizeof(struct mapseg), 3, 0) != sizeof(struct mapseg)) {
		return(1);
	}
	wp = (unsigned short *)(mapbuf.ms_1.lad + PORTOFFS + gcno * PORTDIFF);
	gcp = &Gg_addr;
	gcp->p_leds = wp + P_LEDS / sizeof(unsigned short);
	gcp->p_padr = wp + P_PADR / sizeof(unsigned short);
	gcp->p_pdta = wp + P_PDTA / sizeof(unsigned short);
	gcp->p_pcmd = wp + P_PCMD / sizeof(unsigned short);
	gcp->p_stat = ap->ap_dstatp = wp + P_STAT / sizeof(unsigned short);
	gcp->p_areg = ap->ap_aregp = wp + P_AOFFS / sizeof(unsigned short);
	gcp->p_sreg = ap->ap_sregp = wp + P_SOFFS / sizeof(unsigned short);
	gcp->p_cwreg = ap->ap_cwregp = wp + P_CWOFFS / sizeof(unsigned short);
	gcp->p_crreg = ap->ap_crregp = wp + P_CROFFS / sizeof(unsigned short);
	gcp->p_drd = ap->ap_drdp = wp + P_DRD / sizeof(unsigned short);

	return(0);
}	/* end of gc_addr() */
