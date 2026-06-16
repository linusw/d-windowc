/* mmr.h */

/*
 * Defines and prototypes for the Memory Management Routines (MMR).
 */

/* 1986-04-08, Diab Data AB */



/*
 * Error codes returned by m_init().
 */
#define		M_ILPARA	(-1)		/* illegal parameter */
#define		M_NOMEM		(-2)		/* out of memory */

#ifdef __STDC__

/*
 * Function prototypes.
 */
int	m_init(register int);
char	*m_alloc(register long, int, register int);
char	*m_fall(register int);
char	*m_fanext(register char *);
char	*m_find(register int, register int);
char	*m_fnext(register char *);
void	m_tfree(register int);
void	m_free(register int, register int);
void	m_free1(register char *);
void	m_move(int, register int, int, register int);
void	m_move1(register char *, register int, register int);
void	m_stat(register long *, register long *);
/* void	m_compress(void); */
char	*u_sbrk(long);

#else /* NOT __STDC__ */

/*
 * Function declarations.
 */
char	*m_alloc();
char	*m_fall();
char	*m_fanext();
char	*m_find();
char	*m_fnext();
char	*u_sbrk();

#endif /* __STDC__ */
