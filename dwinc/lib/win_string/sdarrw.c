/* sdarrw.c */

/*
 * Generate the escape sequences for an arrow pointing downwards.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sdarrw(s, down, up, center, w)
Register char	*s;		/* destination pointer */
Register int	down;		/* lower side of arrow */
int		up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w;		/* width of pointing part of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, center, up);
	s = sline(s, center, down);
	s = smove(s, center - w, down + w);
	s = sline(s, center, down);
	return(sline(s, center + w, down + w));
}	/* end of sdarrw() */
