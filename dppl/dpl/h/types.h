/* types.h */

/*
 * This file contains structure type declarations for the DPPL linker.
 */

/* 1985-12-18, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Structure used as placeholders for picture arguments and local variables
 * when extracting the static and dynamic parts.
 * Also used in the arithmetic stack.
 */
struct	varst {
	double	v_val;		/* value */
	short	v_flag;		/* STATIC or DYNAMIC value flag */
};

/*
 * Structure used to resolve the jump offsets when generating the dynamic part
 * of the picture.
 */
struct	jmpdata {
	ipc		*j_dest;	/* original destination of the jump */
	ipc		*j_adest;	/* adjusted destination */
	int		j_ndest;	/* destination in the dynamic part */
	struct	jmpdata	*j_next;	/* pointer to next jump destination */
};

/*
 * One block used to hold the static part of the picture.
 */
struct	statblk {
	char		sb_data[SBLKSIZE];	/* array holding data */
	struct	statblk	*sb_next;		/* pointer to next block */
};

/*
 * One block used to hold the dynamic part of the picture.
 */
struct	dynblk {
	pseudoc		db_data[DBLKSIZE];	/* array holding code */
	struct	dynblk	*db_next;		/* pointer to next block */
};
