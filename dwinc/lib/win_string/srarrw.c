/* srarrw.c */

/*
 * Generate the escape sequences for an arrow pointing to the right.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
srarrw(s, left, right, center, w)
Register char	*s;		/* destination pointer */
int		left;		/* left side of arrow */
Register int	right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w;		/* width of pointing part of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, left, center);
	s = sline(s, right, center);
	s = smove(s, right - w, center - w);
	s = sline(s, right, center);
	return(sline(s, right - w, center + w));
}	/* end of srarrw() */
