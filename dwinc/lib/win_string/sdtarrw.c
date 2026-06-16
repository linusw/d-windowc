/* sdtarrw.c */

/*
 * Generate the escape sequences for a thich arrow pointing downwards.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sdtarrw(s, down, up, center, w1, w2)
Register char	*s;		/* destination pointer */
Register int	down;		/* lower side of arrow */
int		up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w1;		/* smallest width of arrow */
Register int	w2;		/* largest width of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, center, down);
	s = sline(s, center - w2, down + w2);
	s = sline(s, center - w1, down + w2);
	s = sline(s, center - w1, up);
	s = sline(s, center + w1, up);
	s = sline(s, center + w1, down + w2);
	s = sline(s, center + w2, down + w2);
	return(sline(s, center, down));
}	/* end of sdtarrw() */
