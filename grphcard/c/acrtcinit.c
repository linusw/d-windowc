/* acrtcinit.c */

/*
 * This function initializes the ACRTC.
 */

/* 1986-05-22, Peter Andersson, Dataindustrier DIAB AB */

#include	<grphcard.h>
#include	"../h/defs.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

extern	struct	gcaddr	Gg_addr;


gc_acrtc(edp, clrcol)
Register struct	  extdata *edp;		/* pointer to external parameters */
unsigned	  short	  clrcol;	/* colour used to clear frame buffer */
{
	Register volatile unsigned short *areg;		/* pointer to address register */
	Register volatile unsigned short *cwreg;	/* pointer to command register (write) */
	Register	  	   int	 z;		/* zero value */
	Register		   int	 i;		/* loop counter */
	Register 	  	   long	 tmp;		/* temporary */

	areg = Gg_addr.p_areg;
	cwreg = Gg_addr.p_cwreg;
	z = 0;		/* use this to avoid the CLR instruction of the M68K */

	/*
	 * Set all registers to zero so we always start from a known state.
	 */
	i = 2;
	do {
		OUTW(i, areg);
		OUTW(z, cwreg);
		i += 2;
	} while (i < 256);

	/*
	 * Set up the ACRTC.
	 */
	OUTW(OMR, areg);
	OUTW(z, cwreg);
	OUTW(CCR, areg);
	OUTW(ABT, cwreg);
	OUTW(HSR, areg);
	OUTW(edp->ed_hsr, cwreg);
	/* OUTW(HDR, areg); */
	OUTW(edp->ed_hdr, cwreg);
	/* OUTW(VSR, areg); */
	OUTW(edp->ed_vsr, cwreg);
	/* OUTW(VDR, areg); */
	OUTW(edp->ed_vdr, cwreg);
	OUTW(OMR, areg);
	OUTW(MS | STR | ACM_I | GAI_2 | (edp->ed_rsm & 0x3), cwreg);
	OUTW(CCR, areg);
	OUTW(GBM_8, cwreg);
	OUTW(DCR, areg);
	OUTW(SE1, cwreg);
	OUTW(RAR1, areg);
	OUTW(z, cwreg);
	/* OUTW(MWR1, areg); */
	OUTW(MEMWIDTH, cwreg);
	/* OUTW(SAR1, areg); */
	tmp = edp->ed_yorg * MEMWIDTH + edp->ed_xorg / PIXWORD;
	OUTW((tmp >> 16) & 0x07, cwreg);
	OUTW(tmp, cwreg);
	OUTW(ZFR, areg);
	OUTW(z, cwreg);
	OUTW(FE, areg);		/* choose the FIFO entry */
	OUTW(WPR | MASK, cwreg);
	OUTW(~0, cwreg);
	OUTW(ORG, cwreg);
	OUTW(DN_BASE | (ORGADDR >> 12), cwreg);
	OUTW((ORGADDR & 0xfff) << 4, cwreg);
	OUTW(WPR | RWPH, cwreg);
	OUTW(DN_BASE, cwreg);
	OUTW(WPR | RWPL, cwreg);
	OUTW(z, cwreg);

	/*
	 * Clear the frame buffer.
	 */
	OUTW(CLR, cwreg);
	OUTW(clrcol, cwreg);
	OUTW(FWIDTH / PIXWORD - 1, cwreg);
	OUTW(-(FHEIGHT - 1), cwreg);

	return;
}	/* end of gc_acrtc() */
