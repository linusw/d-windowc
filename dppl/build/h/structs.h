/* structs.h */

/*
 * This file contains structure declarations for the Interactive Picture
 * Building program.
 */

/* 1986-04-16, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Structure containing font data for a font.
 */
struct	fontdt {
	short	f_no;		/* font number */
	short	f_width;	/* font width (pixels) */
	short	f_height;	/* font height (pixels) */
};

/*
 * Structure containing the number of graphic primitives for one sub-picture.
 */
struct	primcnt {
	int	pc_dot;		/* number of dot primitives */
	int	pc_paint;	/* number of paint primitives */
	int	pc_str;		/* number of string primitives */
	int	pc_line;	/* number of line primitives */
	int	pc_box;		/* number of box primitives */
	int	pc_fbox;	/* number of fillbox primitives */
	int	pc_ellip;	/* number of ellipse primitives */
};

/*
 * Structure holding a dot primitive.
 */
struct	dotpr {
	pix_d	dp_x;		/* x coordinate */
	pix_d	dp_y;		/* y coordinate */
	col_t	dp_col;		/* colour */
};

/*
 * Structure holding a paint primitive.
 */
struct	paintpr {
	pix_d	pp_x;		/* x coordinate */
	pix_d	pp_y;		/* y coordinate */
	col_t	pp_col;		/* colour */
};

/*
 * Structure holding a string primitive.
 */
struct	strpr {
	pix_d	sp_x;		/* x coordinate of lower left corner */
	pix_d	sp_y;		/* y coordinate */
	col_t	sp_col;		/* colour */
	short	sp_font;	/* font number */
	short	sp_flag;	/* set to YES if we succeeded to load the font */
	int	sp_index;	/* index to string */
	int	sp_vcnt;	/* value count */
};

/*
 * Structure holding a line primitive.
 */
struct	linepr {
	pix_d	lp_x1;		/* x coordinate of start of line */
	pix_d	lp_y1;		/* y coordinate of start of line */
	pix_d	lp_x2;		/* x coordinate of end of line */
	pix_d	lp_y2;		/* y coordinate of end of line */
	col_t	lp_col;		/* colour */
};

/*
 * Structure holding a box primitive.
 */
struct	boxpr {
	pix_d	bp_x1;		/* x coordinate of corner 1 */
	pix_d	bp_y1;		/* y coordinate of corner 1 */
	pix_d	bp_x2;		/* x coordinate of corner 2 */
	pix_d	bp_y2;		/* y coordinate of corner 2 */
	col_t	bp_col;		/* colour */
};

/*
 * Structure holding a fillbox primitive.
 */
struct	fboxpr {
	pix_d	fp_x1;		/* x coordinate of corner 1 */
	pix_d	fp_y1;		/* y coordinate of corner 1 */
	pix_d	fp_x2;		/* x coordinate of corner 2 */
	pix_d	fp_y2;		/* y coordinate of corner 2 */
	col_t	fp_col;		/* colour */
};

/*
 * Structure holding an ellipse primitive.
 */
struct	ellippr {
	pix_d	ep_xc;		/* x coordinate of center */
	pix_d	ep_yc;		/* y coordinate of center */
	pix_d	ep_xs;		/* x size */
	pix_d	ep_ys;		/* y size */
	col_t	ep_col;		/* colour */
};

/*
 * Structure holding data for one dot primitive in the drawing area.
 */
struct	dotdt {
	double	dd_x;		/* x coordinate (normalized) */
	double	dd_y;		/* y coordinate (normalized) */
	double	dd_col;		/* colour (normalized) */
};

/*
 * Structure holding data for one line primitive in the drawing area.
 */
struct	linedt {
	double	ld_x1;		/* x coordinate of starting point (normalized) */
	double	ld_y1;		/* y coordinate of starting point (normalized) */
	double	ld_x2;		/* x coordinate of ending point (normalized) */
	double	ld_y2;		/* y coordinate of ending point (normalized) */
	double	ld_col;		/* colour (normalized) */
};

/*
 * Structure holding data for one box primitive in the drawing area.
 */
struct	boxdt {
	double	bd_x1;		/* x coordinate of first corner (normalized) */
	double	bd_y1;		/* y coordinate of first corner (normalized) */
	double	bd_x2;		/* x coordinate of second corner (normalized) */
	double	bd_y2;		/* y coordinate of second corner (normalized) */
	double	bd_col;		/* colour (normalized) */
};

/*
 * Structure holding data for one fillbox primitive in the drawing area.
 */
struct	fboxdt {
	double	fd_x1;		/* x coordinate of first corner (normalized) */
	double	fd_y1;		/* y coordinate of first corner (normalized) */
	double	fd_x2;		/* x coordinate of second corner (normalized) */
	double	fd_y2;		/* y coordinate of second corner (normalized) */
	double	fd_col;		/* colour (normalized) */
};

/*
 * Structure holding data for one ellipse primitive in the drawing area.
 */
struct	ellipdt {
	double	ed_xc;		/* x coordinate of center (normalized) */
	double	ed_yc;		/* y coordinate of center (normalized) */
	double	ed_xs;		/* x radius (normalized) */
	double	ed_ys;		/* y radius (normalized) */
	double	ed_col;		/* colour (normalized) */
};

/*
 * Structure holding data for one paint primitive in the drawing area.
 */
struct	paintdt {
	double	pd_x;		/* x coordinate for starting point (normalized) */
	double	pd_y;		/* y coordinate for starting point (normalized) */
	double	pd_col;		/* colour (normalized) */
};

/*
 * Structure holding data for one string primitive in the drawing area.
 */
struct	strdt {
	double	sd_x;		/* x coordinate of lower left corner (normalized) */
	double	sd_y;		/* y coordinate of lower left corner (normalized) */
	double	sd_col;		/* colour (normalized) */
	double	sd_font;	/* font (normalized) */
	int	sd_index;	/* string index */
};

/*
 * Structure to hold data for one subpicture in the drawing area.
 */
struct	spidat {
	int	sp_pno;		/* subpicture number */
	int	sp_pid;		/* picture id. */
	double	sp_xo;		/* x coordinate of origin (normalized) */
	double	sp_yo;		/* y coordinate of origin (normalized) */
	double	sp_xs;		/* x size (normalized) */
	double	sp_ys;		/* y size (normalized) */
	double	sp_tilt;	/* tilt (normalized) */
};

/*
 * Structure used to hold data for one object in the drawing area.
 */
struct	object {
	int	ob_type;			/* object type */
	union {
		struct	dotdt	ob_dot;		/* data for a dot */
		struct	linedt	ob_line;	/* data for a line */
		struct	boxdt	ob_box;		/* data for a box */
		struct	fboxdt	ob_fbox;	/* data for a fillbox */
		struct	ellipdt	ob_ellp;	/* data for an ellipse */
		struct	paintdt	ob_pnt;		/* data for paint */
		struct	strdt	ob_str;		/* data for a string */
		struct	spidat	ob_pict;	/* data for a subpicture */
	} ob_data;
};
