/* sltarrw.c */

/*
 * Generate the escape sequences for a thich arrow pointing left.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sltarrw(s, left, right, center, w1, w2)
Register char	*s;		/* destination pointer */
Register int	left;		/* left side of arrow */
int		right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, left, center);
	s = sline(s, left + w2, center + w2);
	s = sline(s, left + w2, center + w1);
	s = sline(s, right, center + w1);
	s = sline(s, right, center - w1);
	s = sline(s, left + w2, center - w1);
	s = sline(s, left + w2, center - w2);
	return(sline(s, left, center));
}	/* end of sltarrw() */
