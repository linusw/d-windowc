/* wdidraw.h */

/*
 * This file contains constants and declarations to be used when using the WDI
 * functions which draws graphics in windows.
 */

/* 1986-04-11, Peter Andersson, Dataindustrier DIAB AB */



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

#ifdef __STDC__

/*
 * Function prototypes.
 */
int		v_arc(register int, register int, int, int, int, int, int);
int		v_bplanes(register col_t);
int		v_cdot(register int, register int, col_t);
int		v_cfill(int, int, int, int, register col_t);
int		v_circ(int, int, register int);
int		v_clear(int, int, int, int);
int		v_cline(int, int, int, int, register col_t);
int		v_clrall(/* void */);
int		v_dot(register int, register int);
int		v_earc(int, int, int, int, int, int, int, int, int);
int		v_ellip(int, int, register int, register int, int);
int		v_onep(/* void */);
int		v_offep(/* void */);
int		v_fcirc(int, int, int);
int		v_fill(int, int, int, int);
int		v_getdot(register int, register int, col_t *);
int		v_ghcross(int *, int *, int *, int *);
int		v_gmouse(int *, int *);
int		v_gscur(int *, int *);
int		v_gswrit(int, unsigned char *, int, int, int, int, int, int);
int		v_hcross(int, int, register int, register int);
int		v_invmsk(register col_t);
int		v_larc(register int, register int, int, int, int, register int *, register int *);
int		v_line(int, int, int, int);
int		v_mvscur(register pix_d, register pix_d);
int		v_offmp(/* void */);
int		v_onmp(/* void */);
int		v_paint(register int, register int, col_t, int);
int		v_pattern(register int, register int, register word *);
int		v_polyfill(register union fpolydt *, int);
int		v_polyg(int, pix_d *);
int		v_polyl(int, pix_d *);
int		v_pxwrt(int, int, int, col_t *);
int		v_rect(int, int, int, int);
int		v_sbcolr(register col_t);
int		v_onscbl(/* void */);
int		v_offscbl(/* void */);
int		v_scarea(register int, register int, int, int);
int		v_sccmp(register col_t);
int		v_scolmod(register int);
int		v_scolrs(register col_t, register col_t);
int		v_scpp(register int, register int);
int		v_scon(/* void */);
int		v_scoff(/* void */);
int		v_sfcolr(register col_t);
int		v_sgchange(register int);
int		v_sgincr(register pix_d, register pix_d);
int		v_smodes(register int, register int);
int		v_sopmod(register int);
int		v_sparea(register int, register int, int, int);
int		v_srot(register int);
int		v_swrit(unsigned char *, int);
int		v_symcol(register col_t, register col_t);
int		v_ulon(/* void */);
int		v_uloff(/* void */);
int		v_scroll(register int, register int, int);

#else  /* NOT __STDC__ */

/*
 * Function declarations.
 */
int		v_arc();
int		v_bplanes();
int		v_cdot();
int		v_cfill();
int		v_circ();
int		v_clear();
int		v_cline();
int		v_clrall();
int		v_dot();
int		v_earc();
int		v_ellip();
int		v_onep();
int		v_offep();
int		v_fcirc();
int		v_fill();
int		v_getdot();
int		v_ghcross();
int		v_gmouse();
int		v_gscur();
int		v_gswrit();
int		v_hcross();
int		v_invmsk();
int		v_larc();
int		v_line();
int		v_mvscur();
int		v_offmp();
int		v_onmp();
int		v_paint();
int		v_pattern();
int		v_polyfill();
int		v_polyg();
int		v_polyl();
int		v_pxwrt();
int		v_rect();
int		v_sbcolr();
int		v_onscbl();
int		v_offscbl();
int		v_scarea();
int		v_sccmp();
int		v_scolmod();
int		v_scolrs();
int		v_scpp();
int		v_scon();
int		v_scoff();
int		v_sfcolr();
int		v_sgchange();
int		v_sgincr();
int		v_smodes();
int		v_sopmod();
int		v_sparea();
int		v_srot();
int		v_swrit();
int		v_symcol();
int		v_ulon();
int		v_uloff();
int		v_scroll();

#endif /* __STDC__ */
