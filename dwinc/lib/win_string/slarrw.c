/* slarrw.c */

/*
 * Generate the escape sequences for an arrow pointing to the left.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
slarrw(s, left, right, center, w)
Register char	*s;		/* destination pointer */
Register int	left;		/* left side of arrow */
int		right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w;		/* width of pointing part of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, right, center);
	s = sline(s, left, center);
	s = smove(s, left + w, center - w);
	s = sline(s, left, center);
	return(sline(s, left + w, center + w));
}	/* end of slarrw() */
