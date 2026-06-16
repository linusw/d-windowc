/* types.h */

/*
 * This file contains type declarations for the memory management routines.
 */

/* 1985-09-11, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Word type.
 */
typedef	unsigned short	word;

/*
 * Memory block header used in the allocated and free memory blocks.
 */
struct	membst {
	struct	membst	*m_next;	/* pointer to next block in list */
	long		m_size;		/* size of the block (including header) */
	struct	membst	*m_ntype;	/* next memory block of the same type */
	short		m_type;		/* type (which linked list) */
	short		m_id;		/* identification */
};

typedef	struct	membst	memblk;
