/* types.h */

/*
 * This file contains structure type declarations for the DPPL interpreter.
 */

/* 1986-04-04, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Structure used to hold data when computing a primitive.
 */
struct	modval {
	union {
		double	mv_dval;	/* value as floating point value */
		int	mv_ival;	/* value as integer value */
	} mv_val;
	pseudoc		mv_mod;		/* increment/decrement modifier */
};
