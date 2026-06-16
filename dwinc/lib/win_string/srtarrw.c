/* srtarrw.c */

/*
 * Generate the escape sequences for a thich arrow pointing right.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
srtarrw(s, left, right, center, w1, w2)
Register char	*s;		/* destination pointer */
int		left;		/* left side of arrow */
Register int	right;		/* right side of arrow */
Register int	center;		/* center of arrow (in the y direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, right, center);
	s = sline(s, right - w2, center - w2);
	s = sline(s, right - w2, center - w1);
	s = sline(s, left, center - w1);
	s = sline(s, left, center + w1);
	s = sline(s, right - w2, center + w1);
	s = sline(s, right - w2, center + w2);
	return(sline(s, right, center));
}	/* end of srtarrw() */
