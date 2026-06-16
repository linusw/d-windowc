/* bmapdump.h */

/*
 * Definitions and declarations used to read the bitmap contents of a graphic
 * device.
 */

/* 1987-06-02, Diab Data AB */



/*
 * I/O-control command codes.
 */
#define		BIODUMP		(('b' << 8) | 0)
#define		BIOSTAT		(('b' << 8) | 1)

/*
 * Bitmap status structure.
 */
struct	bmapstat {
	short	bs_mwidth;	/* maximal pixel width */
	short	bs_mheight;	/* maximal pixel height */
	int	bs_bpp;		/* bits per pixel */
};

/*
 * Bitmap dump parameter header.
 */
struct	bmappar {
	short	bm_xorg;	/* lower left corner, x coordinate */
	short	bm_yorg;	/* lower left corner, y coordinate */
	short	bm_xsz;		/* width */
	short	bm_ysz;		/* height */
};

/*
 * The bitmap dump I/O-control request shall supply a pointer to a structure
 * of the format:
 *
 *	struct	bitmap {
 *		struct	 bmappar a;
 *		unsigned char	 b[SIZE];
 *	};
 *
 * where the size of b[] shall be large enough to hold the requested bitmap.
 */
