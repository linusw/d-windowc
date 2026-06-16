/* adm3a.h */

/*
 * This file contains flags representing the switches on a Lear Siegler ADM-3A
 * terminal. These flags shall be set appropriately when a ADM-3A window shall
 * be opened.
 */

/* 1986-07-20, Diab Data AB */



#define		A3_FDX		(1 << 0)	/* full duplex */
#define		A3_CURCTL	(1 << 1)	/* cursor control enabled */
#define		A3_AUTONL	(1 << 2)	/* automatic newline */
#define		A3_BEEP		(1 << 3)	/* beep enabled */
#define		A3_CLRSCR	(1 << 4)	/* clear screen enabled */
#define		A3_ADV		(1 << 5)	/* space advances between CR and LF */
#define		A3_LOCK		(1 << 6)	/* possible to lock keyboard */
