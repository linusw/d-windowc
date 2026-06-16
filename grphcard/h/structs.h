/* structs.h */

/*
 * This file contains a structure containing addresses to different ports on
 * the graphic card.
 */

struct	gcaddr {
	volatile unsigned short	*p_leds;	/* LED port */
	volatile unsigned short	*p_padr;	/* palette chip address register */
	volatile unsigned short	*p_pdta;	/* palette chip data register */
	volatile unsigned short	*p_pcmd;	/* palette chip command register */
	volatile unsigned short	*p_stat;	/* status port */
	volatile unsigned short	*p_areg;	/* address register of ACRTC */
	volatile unsigned short	*p_sreg;	/* status register of ACRTC */
	volatile unsigned short	*p_cwreg;	/* data register of ACRTC (write) */
	volatile unsigned short	*p_crreg;	/* data register of ACRTC (read) */
	volatile unsigned short	*p_drd;		/* DMA read port */
};
