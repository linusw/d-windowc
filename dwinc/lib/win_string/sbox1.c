/* sbox1.c */

/*
 * Generate the escape sequences for a box (consisting of 4 lines).
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sbox1(s, x1, y1, x2, y2)
Register char	*s;		/* destination pointer */
Register int	x1;		/* x coordinate of first corner of box */
Register int	y1;		/* y coordinate of first corner of box */
int		x2;		/* x coordinate of second corner of box */
int		y2;		/* y coordinate of second corner of box */
{
	char	*smove();
	char	*sline();

	s = smove(s, x1, y1);
	s = sline(s, x1, y2);
	s = sline(s, x2, y2);
	s = sline(s, x2, y1);
	return(sline(s, x1, y1));
}	/* end of sbox1() */
