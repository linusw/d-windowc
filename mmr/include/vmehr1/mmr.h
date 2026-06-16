/* mmr.h */

/*
 * Defines and function declarations for the Memory Management Routines (MMR).
 */

/* 1986-04-08, Diab Data AB */



/*
 * Error codes returned by m_init().
 */
#define		M_ILPARA	(-1)		/* illegal parameter */
#define		M_NOMEM		(-2)		/* out of memory */

/*
 * Function declarations.
 */
char	*m_alloc();
char	*m_fall();
char	*m_fanext();
char	*m_find();
char	*m_fnext();
char	*u_sbrk();
