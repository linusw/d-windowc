/* sbox2.c */

/*
 * Generate the escape sequences for a box (consiting of 4 lines).
 * This function makes some checks to make sure that the box lines does not
 * overlap each other. This is useful when drawing in EOR mode. If this
 * feature is not needed, use the sbox1() function instead.
 */

/* 1986-10-31, Peter Andersson, Dataindustrier DIAB AB */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sbox2(s, x1, y1, x2, y2)
Register char	*s;		/* destination pointer */
Register int	x1;		/* x coordinate of first corner */
Register int	y1;		/* y coordinate of first corner */
Register int	x2;		/* x coordinate of second corner */
Register int	y2;		/* y coordinate of second corner */
{
	Register int	tmp;	/* temporary used for swapping */
	char		*smove();
	char		*sline();

	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;
	}
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;
	}
	s = smove(s, x1, y1);
	s = sline(s, x1, y2);
	if (x2 > x1) {
		s = smove(s, x2, y1);
		s = sline(s, x2, y2);
		x1++;
		x2--;
		if (x1 <= x2) {
			s = smove(s, x1, y1);
			s = sline(s, x2, y1);
			if (y1 < y2) {
				s = smove(s, x1, y2);
				s = sline(s, x2, y2);
			}
		}
	}

	return(s);
}	/* end of sbox2() */
