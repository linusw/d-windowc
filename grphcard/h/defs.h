/* defs.h */

/*
 * This file contains constant definitions and macros for the routines
 * to access the graphic card.
 */

/* 1986-05-26, Peter Andersson, Dataindustrier DIAB AB */

#ifndef __STDC__
#ifndef volatile
#define volatile /* as empty */
#endif
#endif



/*
 * Offsets from the obtained address (when mapping in the I/O ports to the
 * graphic card) to the ports (in unit of bytes).
 */
#ifdef NS32032
#define		PORTOFFS	0x030000	/* offset from start of inmappe memory */
#elif M68030
#define		PORTOFFS	0x1000000	/* offset from start of inmappe memory */
#elif M68020
#define		PORTOFFS	0x1000000	/* offset from start of inmappe memory */
#else  M68010
#define		PORTOFFS	0x3f0000	/* offset from start of inmappe memory */
#endif NS32032/M68030/M68020/M68010

#define		PORTDIFF	0x000400	/* offset between the different cards */
#define		P_LEDS		0x080		/* LED port */
#define		P_PADR		0x0a0		/* palette address register */
#define		P_PDTA		0x0a4		/* palette data register */
#define		P_PCMD		0x0a8		/* palette command register */
#define		P_STAT		0x0b0		/* status port */
#define		P_AOFFS		0x100		/* ACRTC address register */
#define		P_SOFFS		0x140		/* ACRTC status register */
#define		P_CWOFFS	0x120		/* ACRTC command register (write) */
#define		P_CROFFS	0x160		/* ACRTC command register (write) */
#define		P_DRD		0x180		/* DMA read port */

/*
 * Flags in the status word of the graphic card.
 */
#define		S_BLANK		(1 << 0)	/* 1 = blank */
#define		S_VSYNC		(1 << 1)	/* 0 = vsync */
#define		S_MEMSZ		(1 << 2)	/* 1 = 4 bit / pixel */

/*
 * Bits in the LED word of the graphic card.
 */
#define		L_RED		(1 << 0)	/* light red LED if set */
#define		L_GRN		(1 << 1)	/* light green LED if set */
#define		L_RESET		(1 << 2)	/* set and clear this bit to reset the card */

/*
 * Read and write one word macros.
 */
#define		INW(addr)	(*((volatile unsigned short *)addr))
#define		OUTW(val, addr)	(*((volatile unsigned short *)addr) = ((unsigned short)val))

/*
 * Constants describing the organization of the frame buffer.
 */
#ifdef SCA
# define	MEMWIDTH	512		/* frame buffer memory width */
# define	ORGADDR		((256 - 1) * 512)	/* address of origin */
# define	FWIDTH		1024		/* width of frame buffer (pixels) */
# define	FHEIGHT		1024		/* height of frame buffer (pixels) */
# define	VWIDTH		640		/* width of visible area */
# define	VHEIGHT		256		/* width of visible area */
# define	PIXWORD		2		/* number of pixels per word */
#else
# define	MEMWIDTH	512		/* frame buffer memory width */
# define	ORGADDR		((768 - 1) * 512)	/* address of origin */
# define	FWIDTH		1024		/* width of frame buffer (pixels) */
# define	FHEIGHT		1024		/* height of frame buffer (pixels) */
# define	VWIDTH		1024		/* width of visible area */
# define	VHEIGHT		768		/* width of visible area */
# define	PIXWORD		2		/* number of pixels per word */
#endif /* SCA */

/*
 * Constants concerning the ACRTC.
 */
#define		FE		0x00		/* FIFO Entry */
#define		CCR		0x02		/* Command Control Register */
#define		OMR		0x04		/* Operation Mode Register */
#define		DCR		0x06		/* Display Control Register */
#define		HSR		0x82		/* Horizontal Sync Register */
#define		HDR		0x84		/* Horizontal Display Register */
#define		VSR		0x86		/* Vertical Sync Register */
#define		VDR		0x88		/* Vertical Display Register */
#define		SSW		0x8a		/* Split screen width */
#define		RAR1		0xc8		/* Raster Address Register (base screen) */
#define		MWR1		0xca		/* Memory Width Register (base screen) */
#define		SAR1		0xcc		/* Start Address Register (base screen) */
#define		ZFR		0xea		/* Zoom Factor Register */

#define		ABT		(1 << 15)	/* abort (CCR) */
#define		MS		(1 << 15)	/* Master/Slave (OMR) */
#define		STR		(1 << 14)	/* start (OMR) */
#define		ACM_I		(0x02 << 2)	/* interleaved access mode */
#define		GAI_2		(0x01 << 4)	/* incr by 2 every display cycle */
#define		GBM_8		(0x03 << 8)	/* 8 bits/pixel (CCR) */
#define		SE1		(1 << 14)	/* split enable (base screen) */

#define		ORG		0x0400		/* Origin command */
#define		WPR		0x0800		/* Write Parameter Register command */
#define		CLR		0x5800		/* Clear command */

#define		MASK		0x04		/* mask register */
#define		RWPH		0x0c		/* Read Write Pointer High */
#define		RWPL		0x0d		/* Read Write Pointer Low */

#define		DN_BASE		(0x01 << 14)	/* base screen number */

/*
 * Constants concerning the palette chip.
 */
#define		PC_RMSK		4		/* read mask register address */
#define		PC_BMSK		5		/* blink mask register address */
#define		PC_CREG		6		/* command register address */
#define		PC_TREG		7		/* test register address */

#define		CR0		(1 << 0)	/* OL0 display enable */
#define		CR1		(1 << 1)	/* OL1 display enable */
#define		CR2		(1 << 2)	/* OL0 blink enable */
#define		CR3		(1 << 3)	/* OL1 blink enable */
#define		CR4		(1 << 4)	/* blink rate selection LSB */
#define		CR5		(1 << 5)	/* blink rate selection MSB */
#define		CR6		(1 << 6)	/* RAM enable */
#define		CR7		(1 << 7)	/* multiplex select */
