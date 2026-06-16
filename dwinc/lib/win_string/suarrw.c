/* suarrw.c */

/*
 * Generate the escape sequences for an arrow pointing upwards.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
suarrw(s, down, up, center, w)
Register char	*s;		/* destination pointer */
int		down;		/* lower side of arrow */
Register int	up;		/* upper side of arrow */
Register int	center;		/* center of arrow (in the x direction) */
Register int	w;		/* width of pointing part of arrow */
{
	char	*smove();
	char	*sline();

	s = smove(s, center, down);
	s = sline(s, center, up);
	s = smove(s, center - w, up - w);
	s = sline(s, center, up);
	return(sline(s, center + w, up - w));
}	/* end of suarrw() */
