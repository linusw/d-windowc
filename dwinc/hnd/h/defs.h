/* defs.h */

/*
 * This file contains constant declarations for the D-WindowC window handler.
 */

/* 1986-02-18, Peter Andersson, Dataindustrier DIAB AB */

#ifndef __STDC__
#ifndef volatile
#define volatile /* as empty */
#endif
#ifndef const
#define const /* as empty */
#endif
#endif


/*
 * Mnemonic constants.
 */
#ifndef NULL
#define		NULL		0	/* null pointer */
#endif  NULL
#define		STDOUT		1	/* standard output */
#define		STDERR		2	/* standard error output */
#define		NEWREQ		0	/* new request */
#define		OLDREQ		1	/* old request */
#define		NO		0
#define		YES		1
#define		OK		0
#define		ERROR		1
#define		OFF		0
#define		ON		1
#define		NOTDEF		0	/* not known yet */
#ifdef PICTINT
#define		TERMWIN		0	/* "Terminal Window" */
#define		PICTWIN		1	/* "Picture Window" */
#define		D_PART1		0	/* dynamic part 1 */
#define		D_PART2		1	/* dynamic part 2 */
#endif PICTINT

/*
 * Different lu's.
 */
#define		MNTDIRLU	0	/* the lu returned by mount */
#define		TTY_LU		1	/* the lu of the TTY */
#define		MOUS_LU		2	/* the lu of the mouse device */

/*
 * Sizes of different arrays.
 */
#define		CMAPSZ		256	/* size of colour map table */
#define		FMAPSZ		256	/* size of font map table */
#define		TTYHOG		256	/* size of keyboard input buffer */
#define		WRBUFSZ		512	/* size of buffer used to serve write requests */
#define		MAXLOC		16	/* maximal number of locate opens */
#define		INBUFSZ		128	/* size of buffer used to read the console */
#define		TP_PER_EL	(8 * sizeof(byte))
					/* number of tab stop markers that can
					   be held in one element */

#define		TSTOPSZ		32	/* size of array holding tab stops (VG100) */
#define		MAXCOLS		(TSTOPSZ * 8 * sizeof(byte))
					/* max. number of character columns in
					   a virtual screen (VG100) */
#define		MAXEPARA	16	/* max # of parameters in escape sequence (VG100) */
#define		MAXPATT		16	/* maximal number of different graphic patterns (VG100) */

#define		TEKTSSZ		16	/* size of array holding tab stops (T4105) */
#define		DL_COLS		(TEKTSSZ * 8 * sizeof(byte))
					/* max number of character columns in the dialog area (T4105) */
#define		MAXCALEN	64	/* length of character array buffers (T4105) */
#define		MAXIALEN	16	/* length of integer array buffers (T4105) */
#define		MAXAPLEN	32	/* length of ANSI param. buffer (T4105) */
#define		GRCOLS		16	/* no. of colors in graphic area (T4105) */
#define		TXTCOLS		8	/* no. of colors in dialog area (T4105) */
#ifdef PICTINT
#define		PRIMBLK		32	/* number of primitives in each allocated block */
#define		MAXSFBUF	256	/* size of string format buffer */
#endif PICTINT

/*
 * Various constants.
 */
#define		CMASK		127	/* to mask out a 7 bit character */

/*
 * The different mouse buttons.
 */
#define		MB_LEFT		(1 << 0)	/* left button */
#define		MB_MID		(1 << 1)	/* middle button */
#define		MB_RIGHT	(1 << 2)	/* right button */

/*
 * Size of the mouse button changes FIFO.
 */
#define		MBFIFOSZ	16

/*
 * Constants defining which characters that can expand a key macro (T4105).
 */
#define		KMACMIN		0
#define		KMACMAX		127

/*
 * The highest allowed font number (the lowest allowed number is 0).
 */
#define		FMAXNO		9999

#ifdef PICTINT

/*
 * The highest allowed graphic font number.
 */
#define		GFMAXNO		9999

#endif PICTINT

/*
 * The default name of the handler.
 */
#ifdef PICTINT
#define		HNDNAME		"DWindowP"
#else
#define		HNDNAME		"DWindowC"
#endif PICTINT

/*
 * The default keyboard baudrate, i.e. the baudrate used by the keyboard
 * supplied by DIAB.
 */
#define		DFLTBAUD	B600

/*
 * Constants concerning the character fonts.
 */
#define		CGENAME		"/usr/lib/DWindowC/fonts/b/f0000"
#define		CGENLEN		31	/* length of font file name */

/*
 * Magic number for character generator.
 */
#define		CG_MAGIC	((short)0xffdd)

/*
 * Max. length of the font generator description string.
 */
#define		CGNAMLEN	32

#ifdef PICTINT

/*
 * Constants concerning the graphic symbol fonts.
 */
#define		GSGENAME	"/usr/lib/DWindowC/fonts/g/f0000"
#define		GSGENLEN	31	/* length of symbol file name */

/*
 * Magic number for graphic symbol generator.
 */
#define		GS_MAGIC	((short)0xffdc)

/*
 * The names of the Picture Files library and the Picture Data Programs
 * library.
 */
#define		PICTLIB		"/usr/lib/pis/pict/______________"
#define		PICTLLEN	18
#define		PDPLIB		"/usr/lib/pis/pdp/______________"
#define		PDPLLEN		17

#endif PICTINT

/*
 * I/O control commands to manipulate windows etc.
 */
#define		WIOC		('w' << 8)
#define		WIOON		(WIOC | 96)	/* enable window mode */
#define		WIOOFF		(WIOC | 97)	/* disable window mode */
#define		WIOCREAT	(WIOC | 98)	/* create a window */
#ifdef PICTINT
#define		WIOPCREAT	(WIOC | 99)	/* create picture window */
#endif PICTINT
#define		WIOALTER	(WIOC | 100)	/* alter a window */
#define		WIOLEVEL	(WIOC | 101)	/* change level of window */
#define		WIOSTAT		(WIOC | 102)	/* get status of window */
#define		WIOHEAD		(WIOC | 103)	/* insert window header */
#define		WIOICON		(WIOC | 104)	/* define an icon */
#define		WIORMIC		(WIOC | 105)	/* remove all icons */
#define		WIORM1IC	(WIOC | 106)	/* remove 1 icon */
#define		WIOFLGS		(WIOC | 107)	/* change window flags */
#define		WIOMPNT		(WIOC | 108)	/* define new mouse pointer */
#define		WIOTEST		(WIOC | 109)	/* test window mode enabled */
#define		WIOCNT		(WIOC | 110)	/* get number of open windows */
#define		WIOCHBG		(WIOC | 111)	/* change background pattern */
#define		WIOCMAP		(WIOC | 112)	/* set up colour map table */
#define		WIOFMAP		(WIOC | 113)	/* set up font map table */
#define		WIORSTOR	(WIOC | 114)	/* restore screen */
#define		WIOWPAL		(WIOC | 115)	/* write palette table */
#define		WIORPAL		(WIOC | 116)	/* read palette table */
#define		WIOKSIG		(WIOC | 117)	/* keyboard signal */
#define		WIOHTST		(WIOC | 118)	/* test if window handler */
#define		WIOELOG		(WIOC | 119)	/* enable log window */
#define		WIODLOG		(WIOC | 120)	/* disable log window */
#define		WIOSZREL	(WIOC | 121)	/* set "size hint" for window */
#define		WIOFNKEY	(WIOC | 122)	/* top row function key programming */

/*
 * Signals used to detect if there is something to read from the keyboard
 * and if the mouse has changed.
 */
#define		SIGKBD		SIGUSR1
#define		SIGMOUS		SIGUSR2

/*
 * Different terminal types.
 */
#define		T_VG100		0	/* VG100 (ANSI/VT100) */
#define		T_VG200		1	/* VG200 (ANSI/VT200) */
#define		T_T4105		2	/* Tektronix 4105 */
#define		T_T4010		3	/* Tektronix 4010 */
#define		T_ADM3A		4	/* Lear Siegler ADM-3A */
#define		T_DC2		5	/* DataColor 2 */
#define		T_MAXTRM	5	/* code for last terminal */

/*
 * Flags in the status word of the window terminal status structure.
 */
#define		CREATED		(1 << 0)	/* window is created */
#define		TTSTOP		(1 << 1)	/* output stopped by CTRL-S */
#define		TXTSAV		(1 << 2)	/* text contents saved window */
#define		CPTEXT		(1 << 3)	/* there are text to copy (from another window) */

/*
 * Flags used to keep track of the mouse button status.
 */
#define		MS_LPRESS	(1 << 0)	/* left button is pressed */
#define		MS_MPRESS	(1 << 1)	/* right button is pressed */

/*
 * Different values of the 'wfn_kstat' member of the 'wfnkey' structure.
 */
#define		WFN_N		0	/* not shift, not control */
#define		WFN_S		1	/* shift, not control */
#define		WFN_C		2	/* not shift, control */
#define		WFN_SC		3	/* shift, control */

/*
 * Different types allocated using the MMR routines.
 */
#define		MRT_TMP1	MR_LISTS	/* temporary constant */
#define		MR_WTERM	MRT_TMP1	/* "Terminal Window" data */
#define		MR_FONT		(MRT_TMP1 + 1)	/* font status headers */
#define		MR_COLMAP	(MRT_TMP1 + 2)	/* colour map table */
#define		MR_FNTMAP	(MRT_TMP1 + 3)	/* font map table */
#define		MR_TEMP		(MRT_TMP1 + 4)	/* temporary area */
#define		MR_PALTAB	(MRT_TMP1 + 5)	/* palette data for a window */
#define		MR_FLASH	(MRT_TMP1 + 6)	/* colour flash table */
#define		MR_FNKEY	(MRT_TMP1 + 7)	/* function key programming */
#define		MR_ARRAY	(MRT_TMP1 + 8)	/* array parameters (T4105) */
#define		MR_DIALG	(MRT_TMP1 + 9)	/* dialog area (T4105) */
#define		MR_MACRO	(MRT_TMP1 + 10)	/* volatile macros (T4105) */
#define		MR_NMACRO	(MRT_TMP1 + 11)	/* nonvolatile macros (T4105) */
#define		MR_PANEL	(MRT_TMP1 + 12)	/* panel boundary points */
#define		MR_UDK		(MRT_TMP1 + 13)	/* user defined keys (VG100) */
#define		MR_UDKTMP	(MRT_TMP1 + 14)	/* temporary for above (VG100) */
#define		MR_FPOLY	(MRT_TMP1 + 15)	/* polygon fill data (VG100) */
#define		MR_LCNT1	16

#ifdef DATACOLOR
#define		MRT_TMP2	(MR_LISTS + MR_LCNT1)
#define		MR_DC2		(MRT_TMP2 + 0)	/* work area */
#define		MR_DOS		(MRT_TMP2 + 1)	/* DataColor Operative String */
#define		MR_TREND	(MRT_TMP2 + 2)	/* trend curve data */
#ifdef SCA
#define		MR_PROTF	(MRT_TMP2 + 3)  /* Prottected field data */
#define		MR_LCNT2	4
#else
#define		MR_LCNT2	3
#endif
#else
#define		MR_LCNT2	0
#endif DATACOLOR

#ifdef PICTINT
#define		MRT_TMP3	(MR_LISTS + MR_LCNT1 + MR_LCNT2)
#define		MR_WPICT	(MRT_TMP3 + 0)	/* "Picture Window" data */
#define		MR_GFONT	(MRT_TMP3 + 1)	/* graphic font data headers */
#define		MRP_CNT		7		/* number of primitive types */
#define		MRO_DOT		0		/* offset to dot primitives */
#define		MRO_PNT		1		/* offset to paint */
#define		MRO_STR		2		/* offset to string */
#define		MRO_LINE	3		/* offset to line */
#define		MRO_BOX		4		/* offset to box */
#define		MRO_FBOX	5		/* offset to fillbox */
#define		MRO_ELLP	6		/* offset to ellipse */
#define		MR_STAT		(MRT_TMP3 + 2)		/* start of static */
#define		MR_DYN1		(MR_STAT + MRP_CNT)	/* start of dynamic 1 */
#define		MR_DYN2		(MR_DYN1 + MRP_CNT)	/* start of dynamic 2 */
#define		MR_PDIFF	(MR_DYN2 + MRP_CNT)	/* start of primitive difference */
#define		MR_LCNT3	(2 + 4 * MRP_CNT)
#else
#define		MR_LCNT3	0
#endif PICTINT

/*
 * Total number of lists needed.
 */
#define		MR_LCNT		(MR_LISTS + MR_LCNT1 + MR_LCNT2 + MR_LCNT3)

/*
 * The different states of the handler.
 */
#define		ST_SLEEP	0	/* sleep state */
#define		ST_TERM		1	/* terminal state */
#define		ST_WIN		2	/* window state */

/*
 * Error codes returned from I/O-control requests (the ones returned from the
 * WDI are also used).
 */
#define		V_ALRCR		(V_LAST - 1)	/* window already created */
#define		V_NOTCR		(V_LAST - 2)	/* window not created yet */
#ifdef PICTINT
#define		V_NOPICT	(V_LAST - 3)	/* no such picture file */
#define		V_ILPICT	(V_LAST - 4)	/* illegal format of picture file */
#define		V_NOPDP		(V_LAST - 5)	/* no Picture Data Program */
#define		V_ILOWN		(V_LAST - 6)	/* illegal owner of P.D.P. */
#define		V_SHM		(V_LAST - 7)	/* shared memory failure */
#define		V_FORK		(V_LAST - 8)	/* failed to fork */
#endif PICTINT

/*
 * Panic error codes.
 */
#define		HE_TTY		1	/* failed to open keyboard TTY device */
#define		HE_MOUS		2	/* failed to open mouse device */
#define		HE_MMR		3	/* failed to init MMR */
#define		HE_MOUNT	4	/* unable to mount */
#define		HE_MAP		5	/* cannot map in I/O pages */
#define		HE_RQUE		6	/* cannot read request queue */
#define		HE_RHINFO	7	/* cannot read handler info */
#define		HE_WHINFO	8	/* cannot write handler info */
#define		HE_RRRQ		9	/* cannot reread request queue */
#define		HE_TERM		10	/* failed to go to terminal mode */
#define		HE_FONT		11	/* missing font or illegal format */

/*
 * Macro which restores a dimmed screen if necessary.
 */
#define		DIMCHECK()	{ if (G_dim.dcs_dim != NO) { onscreen(); } \
				  G_dim.dcs_cnt = G_dim.dcs_time; }
