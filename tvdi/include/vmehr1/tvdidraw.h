/* tvdidraw.h */

/*
 * This file contains constants and declarations to be used when using the
 * TVDI functions which draws graphics on the terminal.
 */

/* 1986-10-07, Diab Data AB */



/*
 * The size of the pattern RAM.
 */
#define		WD_XPSIZ	16	/* width */
#define		WD_YPSIZ	16	/* height */

/*
 * Different operation modes.
 */
#define		WD_OMIN		0	/* min legal operation mode */
#define		WD_ORPL		0	/* replace */
#define		WD_OOR		1	/* OR operation */
#define		WD_OAND		2	/* AND operation */
#define		WD_OEOR		3	/* EOR operation */
#define		WD_OCEQ		4	/* conditional replace, equal */
#define		WD_OCNE		5	/* conditional replace, not equal */
#define		WD_OCLT		6	/* conditional replace, less than */
#define		WD_OCGT		7	/* conditional replace, greater than */
#define		WD_OMAX		7	/* max legal operation mode */

/*
 * Different colour modes.
 */
#define		WD_CMIN		0	/* min legal colour mode */
#define		WD_C01		0	/* pattern RAM determines colour register */
#define		WD_C1		1	/* colour register 1 used when pattern RAM data = 1 */
#define		WD_C0		2	/* colour register 0 used when pattern RAM data = 0 */
#define		WD_CPR		3	/* pattern RAM contents used directly */
#define		WD_CMAX		3	/* max legal colour mode */

/*
 * The polygon filling function supposes the boundary points to be stored
 * in an array with members of this type.
 */
union	fpolydt {
	int	fp_cnt;		/* number of polygons or point count in one polygon */
	point	fp_pnt;		/* one point in a polygon */
};
