/* primitives.h */

/*
 * This file contains structure declarations used to hold primitives computed
 * by the Picture Interpreter.
 */

/* 1986-04-03, Peter Andersson, Dataindustrier DIAB AB */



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
	pix_d	sp_x2;		/* x coordinate of upper right corner */
	pix_d	sp_y2;		/* y coordinate */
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
