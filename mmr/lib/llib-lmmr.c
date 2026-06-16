/* llib-lmmr */

/*
 * This file contains the LINT library for the MMR library.
 */

/* 1986-01-14, Peter Andersson, Dataindustrier DIAB AB */


/*LINTLIBRARY*/

int
m_init(n)
int	n;
{ return(0); }

char
*m_alloc(size, type, id)
long	size;
int	type;
int	id;
{ return((char *)0); }

m_free(type, id)
int	type;
int	id;
{ return; }

m_tfree(type)
int	type;
{ return; }

m_free1(pnt)
char	*pnt;
{ return; }

m_move(stype, sid, dtype, did)
int	stype;
int	sid;
int	dtype;
int	did;
{ return; }

m_move1(pnt, dtype, did)
char	*pnt;
int	dtype;
int	did;
{ return; }

char
*m_find(type, id)
int	type;
int	id;
{ return((char *)0); }

char
*m_fnext(pnt)
char	*pnt;
{ return((char *)0); }

char
*m_fall(type)
int	type;
{ return((char *)0); }

char
*m_fanext(pnt)
char	*pnt;
{ return((char *)0); }

m_stat(ap, fp)
long	*ap;
long	*fp;
{ return; }

m_compress()
{ return; }
