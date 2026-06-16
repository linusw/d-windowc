/* grphcard.h */

/*
 * This file contains things for communication with the graphic card modules.
 */

/* 1986-05-27, Diab Data AB */



/*
 * Structure containing all the parameters which are received from an
 * external file.
 */
struct	extdata {
	unsigned short	ed_hsr;		/* the value of the HSR register of the ACRTC */
	unsigned short	ed_hdr;		/* the value of the HDR register of the ACRTC */
	unsigned short	ed_vsr;		/* the value of the VSR register of the ACRTC */
	unsigned short	ed_vdr;		/* the value of the VDR register of the ACRTC */
	unsigned short	ed_rsm;		/* raster scan mode (ACRTC) */
	unsigned short	ed_xorg;	/* x origin of visible area */
	unsigned short	ed_yorg;	/* y origin of visible area */
	unsigned short	ed_xsiz;	/* width of visible area */
	unsigned short	ed_ysiz;	/* height of visible area */
};

/*
 * Structure used to receive all the addresses to the ACRTC I/O ports.
 */
struct	acrtcp {
	unsigned short	*ap_aregp;	/* pointer to address register */
	unsigned short	*ap_sregp;	/* pointer to status register */
	unsigned short	*ap_cwregp;	/* command register (write) */
	unsigned short	*ap_crregp;	/* command register (read) */
	unsigned short	*ap_drdp;	/* DMA read port */
	unsigned short	*ap_dstatp;	/* DMA read status flags */
};
