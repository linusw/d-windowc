/* fonted_type.h */

/*
 * This file contains structure declarations for the "fonted" font editor.
 */

/* 1986-10-30, Peter Andersson, Dataindustrier DIAB AB */



/*
 * This header structure is used to hold information about the bitmap for
 * one symbol.
 */
struct	syminfo {
	struct {
		pix_d	p_x;
		pix_d	p_y;
	} si_org;		/* origin of symbol relative lower left corner of bitmap */
	struct {
		pix_d	s_x;
		pix_d	s_y;
	} si_bmsz;		/* pixel size of allocated bitmap */
	short	si_code;	/* symbol code */
};

/*
 * This structure is used to hold data for all the icons.
 */
struct	iconlst {
	struct {
		pix_d	p_x;
		pix_d	p_y;
	} il_org;		/* origin of icon */
	struct {
		pix_d	s_x;
		pix_d	s_y;
	} il_size;		/* size of icon */
	word	il_flags;	/* icon flags */
	short	il_code;	/* code to be sent by icon */
	int	il_pflg;	/* position and size flag */
};
