/* sutarrw.c */

/*
 * Generate the escape sequences for a thich arrow pointing upwards.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sutarrw(s, down, up, center, w1, w2)
Register char	*s;		/* destination pointer */
int		down;		/* lower side of arrow */
Register int	up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, center, up);
	s = sline(s, center + w2, up - w2);
	s = sline(s, center + w1, up - w2);
	s = sline(s, center + w1, down);
	s = sline(s, center - w1, down);
	s = sline(s, center - w1, up - w2);
	s = sline(s, center - w2, up - w2);
	return(sline(s, center, up));
}	/* end of sutarrw() */
